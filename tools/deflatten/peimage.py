import os
import pickle
import struct

import capstone
import pefile

import config

PATH = config.image_path()

pe = pefile.PE(PATH, fast_load=True)
pe.parse_data_directories(directories=[
    pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"],
    pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_EXCEPTION"],
])

IB = pe.OPTIONAL_HEADER.ImageBase

_raw = open(PATH, "rb").read()
_img = bytearray(pe.OPTIONAL_HEADER.SizeOfImage)
_img[:pe.OPTIONAL_HEADER.SizeOfHeaders] = _raw[:pe.OPTIONAL_HEADER.SizeOfHeaders]

SECS = {}
for _s in pe.sections:
    _d = _raw[_s.PointerToRawData:_s.PointerToRawData + _s.SizeOfRawData]
    _img[_s.VirtualAddress:_s.VirtualAddress + len(_d)] = _d
    SECS[_s.Name.rstrip(b"\0").decode()] = (IB + _s.VirtualAddress, _s.Misc_VirtualSize)

img = bytes(_img)
del _img


def rb(va, n):
    return img[va - IB:va - IB + n]


def q(va):
    return struct.unpack("<Q", rb(va, 8))[0]


def d(va):
    return struct.unpack("<I", rb(va, 4))[0]


IAT = {}
for _dd in pe.DIRECTORY_ENTRY_IMPORT:
    for _imp in _dd.imports:
        IAT[_imp.address] = (_imp.name or b"ord").decode()

FUNCS = []
for _e in pe.DIRECTORY_ENTRY_EXCEPTION:
    FUNCS.append((IB + _e.struct.BeginAddress, IB + _e.struct.EndAddress))
FUNCS.sort()

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True


def dis(va, n):
    return list(md.disasm(rb(va, n), va))


def func_end(lo):

    for s, e in FUNCS:
        if s == lo:
            return e
    return None


def linear(start, end):

    out = []
    va = start
    while va < end:
        advanced = False
        for i in md.disasm(rb(va, end - va), va):
            out.append(i)
            va = i.address + i.size
            advanced = True
        if not advanced or va < end:
            va += 1
    return out


_CACHE_NAME = "text_ins.pkl"
_text_ins = None


def text_ins():

    global _text_ins
    if _text_ins is not None:
        return _text_ins
    path = config.work_file(_CACHE_NAME)
    if os.path.exists(path):
        with open(path, "rb") as fh:
            _text_ins = pickle.load(fh)
        return _text_ins
    lo, size = SECS[".text"]
    ins = linear(lo, lo + size)
    _text_ins = [(i.address, i.size, i.mnemonic, i.op_str) for i in ins]
    with open(path, "wb") as fh:
        pickle.dump(_text_ins, fh)
    return _text_ins
