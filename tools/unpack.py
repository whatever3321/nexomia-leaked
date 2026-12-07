#!/usr/bin/env python3
import argparse
import collections
import hashlib
import struct
import sys

KEYLEN = 256
DOS_STUB_TEXT = b"This program cannot be run in DOS mode"


def statistical_key(data, keylen=KEYLEN):
    key = bytearray(keylen)
    for i in range(keylen):
        column = data[i::keylen]
        if not column:
            raise ValueError("ciphertext is shorter than the key")
        key[i] = collections.Counter(column).most_common(1)[0][0]
    return bytes(key)


def key_from_injector(injector_bytes, cipher_head):
    for off in range(0, len(injector_bytes) - KEYLEN):
        if injector_bytes[off] ^ cipher_head[0] != 0x4D:
            continue
        if injector_bytes[off + 1] ^ cipher_head[1] != 0x5A:
            continue
        cand = injector_bytes[off:off + KEYLEN]
        head = bytes(cipher_head[i] ^ cand[i % KEYLEN]
                     for i in range(min(len(cipher_head), 0x200)))
        if DOS_STUB_TEXT in head:
            return cand, off
    return None, None


def period_score(data, period, sample=0x80000):
    window = data[:sample]
    hits = sum(1 for i in range(len(window) - period)
               if window[i] == window[i + period])
    return hits / max(1, len(window) - period)


def validate_pe(buf):
    if buf[:2] != b"MZ":
        raise ValueError("no MZ magic")
    if len(buf) < 0x40:
        raise ValueError("truncated")
    e_lfanew = struct.unpack_from("<I", buf, 0x3C)[0]
    if e_lfanew + 24 > len(buf) or buf[e_lfanew:e_lfanew + 4] != b"PE\0\0":
        raise ValueError("no PE signature at e_lfanew")

    machine, nsec = struct.unpack_from("<HH", buf, e_lfanew + 4)
    opt_size = struct.unpack_from("<H", buf, e_lfanew + 20)[0]
    characteristics = struct.unpack_from("<H", buf, e_lfanew + 22)[0]
    opt = e_lfanew + 24
    magic = struct.unpack_from("<H", buf, opt)[0]
    if magic not in (0x10B, 0x20B):
        raise ValueError("bad optional header magic %#x" % magic)

    entry = struct.unpack_from("<I", buf, opt + 16)[0]
    if magic == 0x20B:
        base = struct.unpack_from("<Q", buf, opt + 24)[0]
    else:
        base = struct.unpack_from("<I", buf, opt + 28)[0]

    sections = []
    sh = opt + opt_size
    for i in range(nsec):
        o = sh + i * 40
        name = buf[o:o + 8].rstrip(b"\0").decode("ascii", "replace")
        vsize, vaddr, rsize, raddr = struct.unpack_from("<IIII", buf, o + 8)
        sections.append((name, vaddr, vsize, raddr, rsize))

    return {
        "machine": machine,
        "is_dll": bool(characteristics & 0x2000),
        "entry": entry,
        "image_base": base,
        "sections": sections,
    }


def main(argv=None):
    ap = argparse.ArgumentParser(
        description="Decrypt the shipped Nexomia executor module.")
    ap.add_argument("module", help="encrypted Bin/Nexomia.dll")
    ap.add_argument("-o", "--output", help="write the decrypted DLL here")
    ap.add_argument("--injector", help="Bin/Injector.exe, to lift the key from it")
    ap.add_argument("--dump-key", help="write the 256-byte key here")
    ap.add_argument("--periodicity", action="store_true",
                    help="report byte-coincidence at period 256 against a baseline")
    ap.add_argument("--force", action="store_true",
                    help="write output even when PE validation fails")
    args = ap.parse_args(argv)

    with open(args.module, "rb") as fh:
        data = fh.read()
    if len(data) < KEYLEN * 4:
        print("error: file is too small to be the executor payload", file=sys.stderr)
        return 2

    print("module      : %s (%d bytes)" % (args.module, len(data)))
    print("sha256      : %s" % hashlib.sha256(data).hexdigest())

    if args.periodicity:
        print("coincidence : period 256 = %.4f, period 255 = %.4f, period 257 = %.4f"
              % (period_score(data, 256), period_score(data, 255),
                 period_score(data, 257)))

    key = None
    if args.injector:
        try:
            with open(args.injector, "rb") as fh:
                inj = fh.read()
        except OSError as exc:
            print("error: cannot read injector: %s" % exc, file=sys.stderr)
            return 2
        key, off = key_from_injector(inj, data[:0x200])
        if key is None:
            print("warning: no validating key window in the injector, "
                  "falling back to statistical recovery", file=sys.stderr)
        else:
            print("key source  : %s file offset %#x" % (args.injector, off))

    if key is None:
        key = statistical_key(data)
        print("key source  : statistical recovery from the ciphertext alone")

    print("key head    : %s" % key[:16].hex())

    if args.dump_key:
        with open(args.dump_key, "wb") as fh:
            fh.write(key)
        print("wrote key   : %s" % args.dump_key)

    plain = bytes(data[i] ^ key[i % KEYLEN] for i in range(len(data)))

    try:
        info = validate_pe(plain)
    except ValueError as exc:
        print("PE check    : failed (%s)" % exc, file=sys.stderr)
        if not args.force:
            print("refusing to write a bad decrypt; pass --force to override",
                  file=sys.stderr)
            return 1
    else:
        print("PE check    : ok, %s, machine %#x, image base %#x, entry %#x" % (
            "DLL" if info["is_dll"] else "EXE", info["machine"],
            info["image_base"], info["entry"]))
        for name, vaddr, vsize, raddr, rsize in info["sections"]:
            print("  %-10s va=%#09x vsize=%#08x raw=%#08x+%#08x"
                  % (name, vaddr, vsize, raddr, rsize))

    if args.output:
        with open(args.output, "wb") as fh:
            fh.write(plain)
        print("wrote       : %s" % args.output)
        print("sha256      : %s" % hashlib.sha256(plain).hexdigest())
    else:
        print("no -o given, nothing written")

    return 0


if __name__ == "__main__":
    sys.exit(main())
