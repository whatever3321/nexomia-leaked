import bisect
import os
import re

import capstone
import capstone.x86 as X

from peimage import SECS, rb, text_ins

M64 = (1 << 64) - 1


def mask(n):
    return (1 << (8 * n)) - 1


def sx(v, n):
    b = 8 * n
    v &= (1 << b) - 1
    return v - (1 << b) if v >> (b - 1) else v


FULL = {}
for _r in ["rax", "rbx", "rcx", "rdx"]:
    _c = _r[1]
    FULL[_r] = (_r, 8, 0)
    FULL["e" + _c + "x"] = (_r, 4, 0)
    FULL[_c + "x"] = (_r, 2, 0)
    FULL[_c + "l"] = (_r, 1, 0)
    FULL[_c + "h"] = (_r, 1, 8)
for _r, _b in [("rsi", "si"), ("rdi", "di"), ("rbp", "bp"), ("rsp", "sp")]:
    FULL[_r] = (_r, 8, 0)
    FULL["e" + _b] = (_r, 4, 0)
    FULL[_b] = (_r, 2, 0)
    FULL[_b + "l"] = (_r, 1, 0)
for _n in range(8, 16):
    _r = "r%d" % _n
    FULL[_r] = (_r, 8, 0)
    FULL[_r + "d"] = (_r, 4, 0)
    FULL[_r + "w"] = (_r, 2, 0)
    FULL[_r + "b"] = (_r, 1, 0)

GPR = ["rax", "rbx", "rcx", "rdx", "rsi", "rdi", "rbp", "rsp"] + ["r%d" % n for n in range(8, 16)]
VOLATILE = ["rax", "rcx", "rdx", "r8", "r9", "r10", "r11"]


_ripre = re.compile(r"\[rip \+ 0x([0-9a-f]+)\]")
VOL = []
VOLS = []
_dlo, _dsz = SECS[".data"]
for _a, _s, _m, _o in text_ins():
    _mm = _ripre.search(_o)
    if not _mm:
        continue
    _t = _a + _s + int(_mm.group(1), 16)
    if _dlo <= _t < _dlo + _dsz:
        _ops = _o.split(", ")
        if _m == "lea":
            VOL.append(_t)
        elif "[rip" in _ops[0] and _m not in ("cmp", "test"):
            VOLS.append(_t)
VOL.sort()
VOLS.sort()

RDLO, RDSZ = SECS[".rdata"]


def is_const_mem(a, n):
    if RDLO <= a and a + n <= RDLO + RDSZ:
        return True
    if _dlo <= a and a + n <= _dlo + _dsz:
        k = bisect.bisect_right(VOL, a + n - 1)
        if k and VOL[k - 1] + 0x10 > a:
            return False
        k = bisect.bisect_right(VOLS, a + n - 1)
        if k and VOLS[k - 1] + 8 > a:
            return False
        return True
    return False


_cache = {}
_md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
_md.detail = True


def insn(va):
    i = _cache.get(va)
    if i is None:
        i = next(_md.disasm(rb(va, 16), va))
        _cache[va] = i
    return i


def isfp(v):
    return type(v) is tuple


SSET = set()
RANGE = False


def is_state(v):
    if RANGE:
        return 0x10000 <= v <= 0xffff0000
    return v in SSET


CALL_PRESERVE = {0x140258c20}
if os.environ.get("NEXOMIA_CALL_PRESERVE"):
    CALL_PRESERVE = {int(x, 16) for x in os.environ["NEXOMIA_CALL_PRESERVE"].split(",") if x.strip()}


class State:
    __slots__ = ("r", "m", "f", "k", "l")

    def __init__(s):
        s.r = {}
        s.m = {}
        s.f = None
        s.k = {}
        s.l = {}

    def copy(s):
        n = State()
        n.r = dict(s.r)
        n.m = dict(s.m)
        n.f = s.f
        n.k = dict(s.k)
        n.l = dict(s.l)
        return n


def getreg(st, name):
    if name not in FULL:
        return None
    full, n, sh = FULL[name]
    v = st.r.get(full)
    if v is None:
        return None
    if isfp(v):
        return v if n == 8 else None
    return (v >> sh) & mask(n)


def setreg(st, name, v):
    if name not in FULL:
        return
    full, n, sh = FULL[name]
    if v is None:
        st.r.pop(full, None)
        return
    if isfp(v):
        if n == 8:
            st.r[full] = v
        else:
            st.r.pop(full, None)
        return
    v &= mask(n)
    if n == 8:
        st.r[full] = v
    elif n == 4:
        st.r[full] = v
    else:
        old = st.r.get(full)
        if old is None or isfp(old):
            st.r.pop(full, None)
            return
        st.r[full] = (old & ~(mask(n) << sh) & M64) | (v << sh)


def memaddr(st, i, op):
    m = op.mem
    if m.segment != 0:
        return None
    base = i.reg_name(m.base) if m.base else None
    idx = i.reg_name(m.index) if m.index else None
    if base == "rip":
        return (i.address + i.size + m.disp) & M64
    bv = getreg(st, base) if base else 0
    iv = getreg(st, idx) if idx else 0
    if bv is None or iv is None:
        return None
    if isfp(iv):
        return None
    if isfp(bv):
        return ("fp", bv[1] + iv * m.scale + m.disp)
    return (bv + iv * m.scale + m.disp) & M64


def memread(st, a, n):
    if a is None:
        return None
    if isfp(a):
        off = a[1]
        if n == 8 and ("p", off) in st.m:
            return st.m[("p", off)]
        v = 0
        for k in range(n):
            b = st.m.get(off + k)
            if b is None:
                return None
            v |= b << (8 * k)
        return v
    if is_const_mem(a, n):
        return int.from_bytes(rb(a, n), "little")
    return None


def memwrite(st, a, n, v):
    if a is None or not isfp(a):
        return
    off = a[1]
    if st.k:
        for k in range(off - 7, off + n):
            st.k.pop(k, None)
    if (v is not None and not isfp(v) and n >= 4
            and is_state(v & 0xffffffff) and (n == 4 or v <= 0xffffffff)):
        st.k[off] = v & 0xffffffff
    for k in range(-7, n):
        st.m.pop(("p", off + k), None)
    if isfp(v):
        for k in range(n):
            st.m.pop(off + k, None)
        if n == 8:
            st.m[("p", off)] = v
        return
    for k in range(n):
        if v is None:
            st.m.pop(off + k, None)
        else:
            st.m[off + k] = (v >> (8 * k)) & 0xff


def rd(st, i, op):
    t = op.type
    if t == X.X86_OP_REG:
        return getreg(st, i.reg_name(op.reg))
    if t == X.X86_OP_IMM:
        return op.imm & mask(op.size) if op.size else op.imm & M64
    if t == X.X86_OP_MEM:
        return memread(st, memaddr(st, i, op), op.size)


def wr(st, i, op, v):
    t = op.type
    if t == X.X86_OP_REG:
        setreg(st, i.reg_name(op.reg), v)
    elif t == X.X86_OP_MEM:
        memwrite(st, memaddr(st, i, op), op.size, v)


def flags_of(f):
    if f is None:
        return None
    kind = f[0]
    if kind == "sub":
        _, a, b, n = f
        if isfp(a) and isfp(b):
            a, b = a[1] & mask(n), b[1] & mask(n)
        if a is None or b is None or isfp(a) or isfp(b):
            if a is not None and a == b:
                return dict(ZF=1, SF=0, CF=0, OF=0)
            return None
        r = (a - b) & mask(n)
        sa, sb, sr = sx(a, n), sx(b, n), sx(r, n)
        return dict(ZF=int(r == 0), SF=int(sr < 0),
                    CF=int((a & mask(n)) < (b & mask(n))), OF=int(sa - sb != sr))
    if kind == "add":
        _, a, b, n = f
        if a is None or b is None or isfp(a) or isfp(b):
            return None
        r = (a + b) & mask(n)
        return dict(ZF=int(r == 0), SF=int(sx(r, n) < 0),
                    CF=int(a + b > mask(n)), OF=int(sx(a, n) + sx(b, n) != sx(r, n)))
    if kind == "logic":
        _, r, n = f
        if r is None or isfp(r):
            return None
        return dict(ZF=int((r & mask(n)) == 0), SF=int(sx(r, n) < 0), CF=0, OF=0)
    if kind == "res":
        _, r, n = f
        if r is None or isfp(r):
            return None
        return dict(ZF=int((r & mask(n)) == 0), SF=int(sx(r, n) < 0), CF=None, OF=None)
    return None


def cond(cc, f):
    F = flags_of(f)
    if F is None:
        return None

    def g(k):
        return F.get(k)

    try:
        if cc in ("e", "z"):
            return g("ZF") == 1
        if cc in ("ne", "nz"):
            return g("ZF") == 0
        if cc == "s":
            return g("SF") == 1
        if cc == "ns":
            return g("SF") == 0
        if cc in ("l", "nge"):
            if g("OF") is None:
                return None
            return g("SF") != g("OF")
        if cc in ("ge", "nl"):
            if g("OF") is None:
                return None
            return g("SF") == g("OF")
        if cc in ("le", "ng"):
            if g("OF") is None:
                return None
            return g("ZF") == 1 or g("SF") != g("OF")
        if cc in ("g", "nle"):
            if g("OF") is None:
                return None
            return g("ZF") == 0 and g("SF") == g("OF")
        if cc in ("b", "c", "nae"):
            if g("CF") is None:
                return None
            return g("CF") == 1
        if cc in ("ae", "nb", "nc"):
            if g("CF") is None:
                return None
            return g("CF") == 0
        if cc in ("be", "na"):
            if g("CF") is None:
                return None
            return g("CF") == 1 or g("ZF") == 1
        if cc in ("a", "nbe"):
            if g("CF") is None:
                return None
            return g("CF") == 0 and g("ZF") == 0
    except Exception:
        return None
    return None


def rol(v, c, n):
    b = 8 * n
    c %= b
    v &= mask(n)
    return ((v << c) | (v >> (b - c))) & mask(n) if c else v


class Fork(Exception):
    pass


def step(st, i):
    m = i.mnemonic
    ops = i.operands
    nxt = i.address + i.size

    def A():
        return rd(st, i, ops[0])

    def B():
        return rd(st, i, ops[1])

    n = ops[0].size if ops else 8
    if m in ("mov", "movabs"):
        wr(st, i, ops[0], B())
        return ("next", nxt)
    if m == "movzx":
        wr(st, i, ops[0], B())
        return ("next", nxt)
    if m in ("movsx", "movsxd"):
        v = B()
        if v is not None and not isfp(v):
            v = sx(v, ops[1].size) & mask(n)
        else:
            v = None
        wr(st, i, ops[0], v)
        return ("next", nxt)
    if m == "lea":
        a = memaddr(st, i, ops[1])
        if a is not None and not isfp(a) and n < 8:
            a &= mask(n)
        if isfp(a) and n < 8:
            a = None
        wr(st, i, ops[0], a)
        return ("next", nxt)
    if m in ("add", "sub"):
        a, b = A(), B()
        same = (ops[0].type == X.X86_OP_REG and ops[1].type == X.X86_OP_REG
                and ops[0].reg == ops[1].reg)
        if m == "sub" and same:
            wr(st, i, ops[0], 0)
            st.f = ("sub", 0, 0, n)
            return ("next", nxt)
        if isfp(a) and b is not None and not isfp(b):
            r = ("fp", a[1] + sx(b, n) * (1 if m == "add" else -1))
            st.f = None
        elif a is None or b is None or isfp(a) or isfp(b):
            r = None
            st.f = None
        else:
            r = (a + b if m == "add" else a - b) & mask(n)
            st.f = ("add" if m == "add" else "sub", a, b, n)
        wr(st, i, ops[0], r)
        return ("next", nxt)
    if m in ("and", "or", "xor"):
        a, b = A(), B()
        same = (ops[0].type == X.X86_OP_REG and ops[1].type == X.X86_OP_REG
                and ops[0].reg == ops[1].reg)
        if m == "xor" and same:
            r = 0
        elif m == "and" and (a == 0 or b == 0) and not isfp(a) and not isfp(b):
            r = 0
        elif m == "or" and ((a is not None and not isfp(a) and a & mask(n) == mask(n))
                            or (b is not None and not isfp(b) and b & mask(n) == mask(n))):
            r = mask(n)
        elif a is None or b is None or isfp(a) or isfp(b):
            r = None
        else:
            r = {"and": a & b, "or": a | b, "xor": a ^ b}[m] & mask(n)
        st.f = ("logic", r, n)
        wr(st, i, ops[0], r)
        return ("next", nxt)
    if m == "cmp":
        st.f = ("sub", A(), B(), n)
        return ("next", nxt)
    if m == "test":
        a, b = A(), B()
        if a is None or b is None or isfp(a) or isfp(b):
            r = 0 if (a == 0 or b == 0) else None
        else:
            r = a & b
        st.f = ("logic", r, n)
        return ("next", nxt)
    if m == "imul":
        if len(ops) == 1:
            for r_ in ("rax", "rdx"):
                st.r.pop(r_, None)
            st.f = None
            return ("next", nxt)
        if len(ops) == 2:
            a, b = A(), B()
        else:
            a, b = B(), rd(st, i, ops[2])
        r = None if (a is None or b is None or isfp(a) or isfp(b)) else (a * b) & mask(n)
        if a == 0 or b == 0:
            r = 0
        st.f = None
        wr(st, i, ops[0], r)
        return ("next", nxt)
    if m in ("shl", "shr", "sar", "rol", "ror", "sal"):
        a = A()
        c = B() if len(ops) > 1 else 1
        if a is None or c is None or isfp(a) or isfp(c):
            r = None
        else:
            c &= 0x3f if n == 8 else 0x1f
            if m in ("shl", "sal"):
                r = (a << c) & mask(n)
            elif m == "shr":
                r = (a & mask(n)) >> c
            elif m == "sar":
                r = (sx(a, n) >> c) & mask(n)
            elif m == "rol":
                r = rol(a, c, n)
            else:
                r = rol(a, 8 * n - (c % (8 * n)), n)
        st.f = ("res", r, n) if m in ("shl", "shr", "sar", "sal") and r is not None and c else None
        wr(st, i, ops[0], r)
        return ("next", nxt)
    if m in ("shrd", "shld"):

        a, b = A(), B()
        c = rd(st, i, ops[2])
        if None in (a, b, c) or isfp(a) or isfp(b):
            r = None
        else:
            c &= 0x3f if n == 8 else 0x1f
            bits = 8 * n
            if c == 0:
                r = a
            elif m == "shrd":
                r = ((a >> c) | (b << (bits - c))) & mask(n)
            else:
                r = ((a << c) | ((b & mask(n)) >> (bits - c))) & mask(n)
        st.f = None
        wr(st, i, ops[0], r)
        return ("next", nxt)
    if m in ("not", "neg", "inc", "dec", "bswap"):
        a = A()
        if a is None or isfp(a):
            r = None
        elif m == "not":
            r = (~a) & mask(n)
        elif m == "neg":
            r = (-a) & mask(n)
        elif m == "inc":
            r = (a + 1) & mask(n)
        elif m == "dec":
            r = (a - 1) & mask(n)
        else:
            r = int.from_bytes((a & mask(n)).to_bytes(n, "little"), "big")
        if m == "neg":
            st.f = ("sub", 0, a, n) if r is not None else None
        elif m in ("inc", "dec"):
            st.f = ("res", r, n) if r is not None else None
        wr(st, i, ops[0], r)
        return ("next", nxt)
    if m.startswith("cmov"):
        c = cond(m[4:], st.f)
        if c is None:
            a, b = A(), B()
            if a is not None and a == b:
                return ("next", nxt)
            raise Fork(("cmov", m[4:]))
        if c:
            wr(st, i, ops[0], B())
        elif n == 4:
            wr(st, i, ops[0], A())
        return ("next", nxt)
    if m.startswith("set"):
        c = cond(m[3:], st.f)
        if c is None:
            raise Fork(("set", m[3:]))
        wr(st, i, ops[0], int(c))
        return ("next", nxt)
    if m == "jmp":
        if ops[0].type == X.X86_OP_IMM:
            return ("jmp", ops[0].imm)
        return ("ijmp", None)
    if m.startswith("j") and m not in ("jmp",):
        cc = m[1:]
        if cc in ("rcxz", "ecxz"):
            raise Fork(("jcc", cc))
        c = cond(cc, st.f)
        if c is None:
            raise Fork(("jcc", cc))
        return ("jmp", ops[0].imm) if c else ("next", nxt)
    if m == "call":
        tgt = ops[0].imm if ops[0].type == X.X86_OP_IMM else None
        if tgt in CALL_PRESERVE:
            return ("next", nxt)
        for r_ in VOLATILE:
            st.r.pop(r_, None)
        st.f = None
        return ("call", nxt)
    if m == "ret":
        return ("ret", None)
    if m == "push":
        sp = st.r.get("rsp")
        v = A()
        if isfp(sp):
            st.r["rsp"] = ("fp", sp[1] - 8)
            memwrite(st, st.r["rsp"], 8, v)
        else:
            st.r.pop("rsp", None)
        return ("next", nxt)
    if m == "pop":
        sp = st.r.get("rsp")
        if isfp(sp):
            v = memread(st, sp, 8)
            st.r["rsp"] = ("fp", sp[1] + 8)
        else:
            v = None
            st.r.pop("rsp", None)
        wr(st, i, ops[0], v)
        return ("next", nxt)
    if m == "xchg":
        a, b = A(), B()
        wr(st, i, ops[0], b)
        wr(st, i, ops[1], a)
        return ("next", nxt)
    if m in ("nop", "int3", "cdqe", "cqo", "cdq", "cwde"):
        if m == "cdqe":
            v = getreg(st, "eax")
            setreg(st, "rax", None if v is None else sx(v, 4) & M64)
        elif m in ("cqo", "cdq"):
            st.r.pop("rdx", None)
        if m == "int3":
            return ("ret", None)
        return ("next", nxt)
    if m in ("ud2", "hlt"):
        return ("ret", None)


    try:
        _, w = i.regs_access()
        for r_ in w:
            nm = i.reg_name(r_)
            if nm in FULL:
                setreg(st, nm, None)
            if nm in ("rflags", "eflags"):
                st.f = None
    except Exception:
        st.f = None
    for op in ops:
        if op.type == X.X86_OP_MEM and op.access & capstone.CS_AC_WRITE:
            memwrite(st, memaddr(st, i, op), op.size, None)
    if m in ("rep stosb", "rep stosq", "rep stosd", "rep movsb", "rep movsq",
             "rep movsd", "stosb", "stosq", "movsb", "movsq"):
        for r_ in ("rcx", "rdi", "rsi"):
            st.r.pop(r_, None)
    return ("next", nxt)


def join(a, b):

    changed = False
    n = State()
    for r, v in a.r.items():
        if b.r.get(r, None) == v and v is not None:
            n.r[r] = v
        else:
            changed = True
    for o, v in a.m.items():
        if b.m.get(o, None) == v:
            n.m[o] = v
        else:
            changed = True
    for o, v in a.k.items():
        if b.k.get(o) == v:
            n.k[o] = v
        else:
            changed = True
    for o, v in a.l.items():
        if b.l.get(o) == v:
            n.l[o] = v
    if a.f == b.f:
        n.f = a.f
    else:
        n.f = None
        if a.f is not None:
            changed = True
    return n, changed
