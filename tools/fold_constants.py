#!/usr/bin/env python3
import argparse
import json
import sys

import capstone
import pefile

MASK = (1 << 64) - 1
FOLDABLE = {
    "mov", "movabs", "add", "sub", "xor", "and", "or", "not", "neg",
    "shl", "shr", "sar", "imul", "lea", "inc", "dec",
}
FLOW_BREAKS = {"jmp", "ret", "call"}


def normalize(reg):
    wide = {
        "eax": "rax", "ebx": "rbx", "ecx": "rcx", "edx": "rdx",
        "esi": "rsi", "edi": "rdi", "ebp": "rbp", "esp": "rsp",
        "ax": "rax", "bx": "rbx", "cx": "rcx", "dx": "rdx",
        "al": "rax", "bl": "rbx", "cl": "rcx", "dl": "rdx",
    }
    if reg in wide:
        return wide[reg]
    if reg.startswith("r") and reg.endswith(("d", "w", "b")) and reg[1:-1].isdigit():
        return "r" + reg[1:-1]
    return reg


def apply_op(mnem, cur, rhs, width):
    if mnem in ("mov", "movabs", "lea"):
        return rhs
    if cur is None:
        return None
    if mnem == "add":
        return (cur + rhs) & MASK
    if mnem == "sub":
        return (cur - rhs) & MASK
    if mnem == "xor":
        return cur ^ rhs
    if mnem == "and":
        return cur & rhs
    if mnem == "or":
        return cur | rhs
    if mnem == "imul":
        return (cur * rhs) & MASK
    if mnem == "shl":
        return (cur << (rhs & 63)) & MASK
    if mnem == "shr":
        return (cur & MASK) >> (rhs & 63)
    if mnem == "sar":
        bits = width * 8
        signed = cur - (1 << bits) if cur >> (bits - 1) else cur
        return (signed >> (rhs & 63)) & MASK
    return None


def survey(code, base, minimum):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True

    regs = {}
    folded = []
    immediates = []
    total = 0

    for insn in md.disasm(code, base):
        total += 1
        mnem = insn.mnemonic
        ops = insn.operands

        if mnem in FLOW_BREAKS:
            regs.clear()
            continue
        if mnem not in FOLDABLE or not ops:
            for op in ops:
                if op.type == capstone.x86.X86_OP_REG and op.access & capstone.CS_AC_WRITE:
                    regs.pop(normalize(insn.reg_name(op.reg)), None)
            continue

        dst = ops[0]
        if dst.type != capstone.x86.X86_OP_REG:
            continue
        name = normalize(insn.reg_name(dst.reg))

        if mnem in ("not", "neg", "inc", "dec"):
            cur = regs.get(name)
            if cur is None:
                continue
            if mnem == "not":
                regs[name] = (~cur) & MASK
            elif mnem == "neg":
                regs[name] = (-cur) & MASK
            elif mnem == "inc":
                regs[name] = (cur + 1) & MASK
            else:
                regs[name] = (cur - 1) & MASK
            continue

        if len(ops) < 2:
            continue
        src = ops[1]

        if src.type == capstone.x86.X86_OP_IMM:
            rhs = src.imm & MASK
        elif src.type == capstone.x86.X86_OP_REG:
            rhs = regs.get(normalize(insn.reg_name(src.reg)))
        elif src.type == capstone.x86.X86_OP_MEM and mnem == "lea":
            mem = src.mem
            if mem.base == 0 and mem.index == 0:
                rhs = mem.disp & MASK
            else:
                rhs = None
        else:
            rhs = None

        if rhs is None:
            regs.pop(name, None)
            continue

        value = apply_op(mnem, regs.get(name), rhs, dst.size)
        if value is None:
            regs.pop(name, None)
            continue
        regs[name] = value

        if value < minimum:
            continue
        if mnem in ("mov", "movabs", "lea"):
            if src.type == capstone.x86.X86_OP_IMM:
                immediates.append((insn.address, value))
        else:
            folded.append((insn.address, value))

    return folded, immediates, total


def main(argv=None):
    ap = argparse.ArgumentParser(
        description="Survey immediates and fold register-resident MBA chains in a PE.")
    ap.add_argument("binary")
    ap.add_argument("-o", "--output", default="constants.json")
    ap.add_argument("--section", default=".text")
    ap.add_argument("--min-value", type=lambda s: int(s, 0), default=0x100,
                    help="ignore folded results below this (default 0x100)")
    args = ap.parse_args(argv)

    pe = pefile.PE(args.binary, fast_load=True)
    target = None
    for sec in pe.sections:
        if sec.Name.rstrip(b"\0").decode("ascii", "replace") == args.section:
            target = sec
            break
    if target is None:
        print("error: no section named %s" % args.section, file=sys.stderr)
        return 2

    base = pe.OPTIONAL_HEADER.ImageBase + target.VirtualAddress
    code = target.get_data()
    folded, immediates, total = survey(code, base, args.min_value)

    payload = {
        "section": args.section,
        "base": "%#x" % base,
        "instructions": total,
        "folded_chains": [["%#x" % a, v] for a, v in folded],
        "immediates": [["%#x" % a, v] for a, v in immediates],
    }
    with open(args.output, "w", encoding="utf-8") as fh:
        json.dump(payload, fh)

    print("section     : %s at %#x (%d bytes)" % (args.section, base, len(code)))
    print("instructions: %d" % total)
    print("immediates  : %d" % len(immediates))
    print("folded mba  : %d" % len(folded))
    print("wrote       : %s" % args.output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
