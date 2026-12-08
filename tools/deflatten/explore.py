import collections
import json
import os
import pickle
import re
import sys
import time

import capstone

import abstract
import config
from abstract import (FULL, M64, Fork, State, X, flags_of, getreg, insn, isfp,
                      join, mask, memaddr, memread, rd, step, wr, is_const_mem)

from peimage import IAT, rb, text_ins

LIVE = {}
LIVESLOT = None
STATESLOTS = set()
NEWSLOT = set()
NEWS = set()
UNROLL = 0
FLAGSET = {"cmp", "test", "add", "sub", "and", "or", "xor", "inc", "dec", "neg",
           "shl", "shr", "sar", "sal", "imul", "bt", "adc", "sbb"}
VISITED = set()


def skey(st, addr):

    ks = []
    lv = LIVE.get(addr)
    for r, v in st.r.items():
        if type(v) is int and v <= 0xffffffff and abstract.is_state(v):
            if lv is None or r in lv[0]:
                ks.append((r, v))
    rbp = st.r.get("rbp")
    ls = LIVESLOT.get(addr) if LIVESLOT is not None else None
    for o, v in st.k.items():
        if o in STATESLOTS:
            if ls is not None and o not in ls:
                continue
        elif lv is not None and isfp(rbp) and (o - rbp[1]) not in lv[1]:
            continue
        ks.append((o, v))
    return (addr, frozenset(ks))


def leaders_of(lo, hi):
    L = set()
    for a, s, m, o in text_ins():
        if lo <= a < hi and m.startswith("j") and o.startswith("0x"):
            L.add(int(o, 16))
    return L


_racc = {}


def reads_of(i):
    r = _racc.get(i.address)
    if r is None:
        try:
            rr, ww = i.regs_access()
            r = ([i.reg_name(x) for x in rr], [i.reg_name(x) for x in ww])
        except Exception:
            r = ([], [])
        _racc[i.address] = r
    return r


def fmtv(v):
    if v is None:
        return "?"
    if isfp(v):
        return "fp%+#x" % v[1]
    return hex(v)


def subst(st, i):
    parts = []
    for op in i.operands:
        if op.type == X.X86_OP_REG:
            parts.append(i.reg_name(op.reg))
        elif op.type == X.X86_OP_IMM:
            parts.append(hex(op.imm & (mask(op.size) if op.size else M64)))
        else:
            a = memaddr(st, i, op)
            sz = {1: "byte", 2: "word", 4: "dword", 8: "qword", 16: "xmmword"}.get(op.size, "")
            if a is None:
                inner = i.op_str.split("[", 1)[1].split("]")[0] if "[" in i.op_str else "?"
                parts.append("%s [%s]" % (sz, inner))
            elif isfp(a):
                parts.append("%s [fp%+#x]" % (sz, a[1]))
            else:
                nm = IAT.get(a) or PTRSLOT.get(a)
                parts.append("%s [%s]" % (sz, ("&" + nm) if nm else hex(a)))
    return parts


def fpstr(st, v):

    if isfp(v) and isfp(st.m.get(("p", v[1]))) and isfp(st.m.get(("p", v[1] + 8))):
        b0, b1 = st.m[("p", v[1])][1], st.m[("p", v[1] + 8)][1]
        if 0 < b1 - b0 <= 4096:
            bs = [st.m.get(b0 + k) for k in range(b1 - b0)]
            if all(x is not None for x in bs):
                return "range[%d]:%s" % (len(bs), bytes(bs).hex())
            return "range[%d]:?" % (b1 - b0)
    if isfp(v):
        off = v[1]
        bs = []
        for k in range(1024):
            b = st.m.get(off + k)
            if b is None:
                break
            bs.append(b)
            if b == 0 and k % 2 == 1 and len(bs) >= 2 and bs[-2] == 0:
                break
    elif type(v) is int and is_const_mem(v, 2):
        bs = list(rb(v, 512))
    else:
        return None
    raw = bytes(bs)
    if len(raw) >= 4 and raw[1] == 0 and raw[3] == 0:
        s = raw.decode("utf-16le", "replace").split(chr(0))[0]
        if len(s) >= 2 and all(32 <= ord(c) < 127 for c in s):
            return 'L"%s"' % s
    s = raw.split(bytes(1))[0]
    if len(s) >= 3 and all(32 <= c < 127 for c in s):
        return '"%s"' % s.decode()
    if isfp(v) and raw and len(raw) >= 4:
        return "bytes:" + raw[:64].hex()
    return None


def render(st, i):

    m = i.mnemonic
    parts = subst(st, i)
    ann = []
    for k, op in enumerate(i.operands):
        if op.type == X.X86_OP_REG and (
                k > 0 or m in ("cmp", "test", "push")
                or (op.access & capstone.CS_AC_READ
                    and m not in ("mov", "movzx", "movsx", "movsxd", "lea", "movabs"))):
            v = getreg(st, i.reg_name(op.reg))
            if v is not None:
                parts[k] = (fmtv(v) if k > 0 or m in ("cmp", "test", "push")
                            else parts[k] + "{" + fmtv(v) + "}")
    if m == "call":
        args = []
        for r in ("rcx", "rdx", "r8", "r9"):
            v = st.r.get(r)
            sv = fpstr(st, v) if v is not None else None
            args.append(fmtv(v) + ("=" + sv if sv else ""))
        sp_ = st.r.get("rsp")
        if isfp(sp_):
            for k_ in range(4, 8):
                vv_ = memread(st, ("fp", sp_[1] + 8 * k_), 8)
                if vv_ is None:
                    vv_ = memread(st, ("fp", sp_[1] + 8 * k_), 4)
                if vv_ is None:
                    break
                sv_ = fpstr(st, vv_)
                args.append(fmtv(vv_) + ("=" + sv_ if sv_ else ""))
        tgt = i.operands[0]
        if tgt.type == X.X86_OP_IMM:
            name = fname(tgt.imm)
        else:
            name = parts[0]
            if tgt.type == X.X86_OP_REG:
                v = getreg(st, i.reg_name(tgt.reg))
                if type(v) is int:
                    name = fname(v)
                elif FULL.get(i.reg_name(tgt.reg), ("",))[0] in st.l:
                    name = st.l[FULL[i.reg_name(tgt.reg)][0]]
            elif tgt.type == X.X86_OP_MEM:
                a = memaddr(st, i, tgt)
                if type(a) is int:
                    if a in IAT:
                        name = IAT[a]
                    elif a in PTRSLOT:
                        name = PTRSLOT[a]
                    else:
                        name = "[%#x]" % a
        return "call %s(%s)" % (name, ", ".join(args))
    return "%s %s" % (m, ", ".join(parts))


_ripre = re.compile(r"\[rip \+ 0x([0-9a-f]+)\]")
THUNK = {}
for _a, _s, _m, _o in text_ins():
    if _m != "jmp" or "rip" not in _o:
        continue
    _mm = _ripre.search(_o)
    if not _mm:
        continue
    _t = _a + _s + int(_mm.group(1), 16)
    if _t in IAT:
        THUNK[_a] = IAT[_t]


PTRSLOT = {}
_tp = config.work_file("emu_table.jsonl")
if os.path.exists(_tp):
    for _l in open(_tp):
        try:
            _j = json.loads(_l)
            PTRSLOT[int(_j["slot"], 16)] = _j["api"]
        except Exception:
            pass


def fname(a):
    if a in THUNK:
        return THUNK[a]
    if a in IAT:
        return IAT[a]
    return "sub_%x" % a


class Seg:
    __slots__ = ("key", "addr", "code", "term", "rs", "ws")

    def __init__(s, key):
        s.key = key
        s.addr = key[0]
        s.code = []
        s.term = None
        s.rs = set()
        s.ws = set()


def slot_liveness(segs):

    def succs(t):
        if t is None:
            return []
        if t[0] == "goto":
            return [t[1]]
        if t[0] in ("br", "sel"):
            return [t[4], t[5]]
        return []

    pred = collections.defaultdict(list)
    for k, s in segs.items():
        for x in succs(s.term):
            pred[x].append(k)
    LI = {k: set(s.rs) for k, s in segs.items()}
    work = list(segs)
    while work:
        k = work.pop()
        s = segs[k]
        out = set()
        for x in succs(s.term):
            if x in LI:
                out |= LI[x]
            else:
                out |= STATESLOTS
        new = s.rs | (out - s.ws)
        if new != LI[k]:
            LI[k] = new
            work.extend(pred[k])
    res = collections.defaultdict(set)
    for k, v in LI.items():
        res[k[0]] |= v
    return dict(res)


def explore(entry, lo, hi, maxsteps=30_000_000, log=None):
    L = leaders_of(lo, hi)
    st0 = State()
    st0.r["rsp"] = ("fp", 0)
    segs = {}
    entry_st = {}
    inst_count = {}
    work = [(entry, st0, None, 0)]
    inst_fc = {}
    nsteps = 0
    stats = collections.Counter()
    t0 = time.time()
    while work:
        addr, st, forced, fc = work.pop()
        k = skey(st, addr)
        if forced is not None:
            k = (k[0], k[1], forced)
        if UNROLL:
            if k in entry_st:
                if inst_fc.get(k) == fc and inst_count.get(k, 0) < UNROLL:
                    inst_count[k] = inst_count.get(k, 0) + 1
                    k = k + (inst_count[k],)
                    stats["unroll"] += 1
                else:
                    nst, ch = join(entry_st[k], st)
                    if not ch:
                        continue
                    st = nst
                    stats["rejoin"] += 1
                    entry_st[k] = st.copy()
                    inst_fc[k] = None
                    k = k + ("J",)
            else:
                entry_st[k] = st.copy()
                inst_fc[k] = fc
        elif k in entry_st:
            nst, ch = join(entry_st[k], st)
            if not ch:
                continue
            st = nst
            stats["rejoin"] += 1
        if not UNROLL:
            entry_st[k] = st.copy()
        seg = Seg(k)
        segs[k] = seg
        cur = addr
        lastflag = None
        first = True
        while True:
            if not (lo <= cur < hi):
                seg.term = ("out", cur)
                stats["out"] += 1
                break
            if not first and cur in L:
                k2 = skey(st, cur)
                seg.term = ("goto", k2)
                work.append((cur, st, None, fc))
                break
            first = False
            i = insn(cur)
            VISITED.add(cur)
            nsteps += 1
            if nsteps > maxsteps:
                seg.term = ("limit",)
                work = []
                break
            m = i.mnemonic
            rr, ww = reads_of(i)
            pre_txt = render(st, i)


            if m == "cmp" and i.operands[0].size == 4:
                va, vb = rd(st, i, i.operands[0]), rd(st, i, i.operands[1])
                for k_, (x_, y_) in enumerate(((va, vb), (vb, va))):
                    op_ = i.operands[k_]
                    if type(y_) is int and y_ in abstract.SSET and op_.type == X.X86_OP_MEM:
                        aa_ = memaddr(st, i, op_)
                        if isfp(aa_) and aa_[1] not in STATESLOTS:
                            STATESLOTS.add(aa_[1])
                            NEWSLOT.add(aa_[1])
                    if (type(x_) is int and type(y_) is int and y_ in abstract.SSET
                            and x_ not in abstract.SSET and 0x10000 <= x_ <= 0xffff0000):
                        NEWS.add(x_)

            for op_ in i.operands:
                if op_.type == X.X86_OP_MEM:
                    aa_ = memaddr(st, i, op_)
                    if isfp(aa_) and aa_[1] in STATESLOTS:
                        if op_.access & capstone.CS_AC_READ or m == "cmp":
                            if aa_[1] not in seg.ws:
                                seg.rs.add(aa_[1])
                        elif op_.access & capstone.CS_AC_WRITE and op_.size >= 4:
                            seg.ws.add(aa_[1])


            lbl_new = None
            if (m == "mov" and len(i.operands) == 2
                    and i.operands[0].type == X.X86_OP_REG and i.operands[0].size == 8):
                o1 = i.operands[1]
                if o1.type == X.X86_OP_MEM:
                    aa = memaddr(st, i, o1)
                    if type(aa) is int and (aa in PTRSLOT or aa in IAT):
                        lbl_new = PTRSLOT.get(aa) or IAT.get(aa)
                    elif type(aa) is int and 0x140310000 <= aa < 0x140314000:
                        lbl_new = "g_%x" % aa
                elif o1.type == X.X86_OP_REG:
                    lbl_new = st.l.get(FULL.get(i.reg_name(o1.reg), ("",))[0])
            for w in ww:
                if w in FULL:
                    st.l.pop(FULL[w][0], None)
            if lbl_new:
                st.l[FULL[i.reg_name(i.operands[0].reg)][0]] = lbl_new

            try:
                res = step(st, i)
            except Fork as f:
                kind, cc = f.args[0]
                nxt = i.address + i.size
                if kind == "jcc":
                    st_t = st.copy()
                    tgt = i.operands[0].imm
                    kt, kf = skey(st_t, tgt), skey(st, nxt)
                    seg.term = ("br", cur, cc, lastflag, kt, kf)
                    work.append((nxt, st, None, fc + 1))
                    work.append((tgt, st_t, None, fc + 1))
                    stats["br"] += 1
                    break
                if kind == "cmov":
                    st_t = st.copy()
                    wr(st_t, i, i.operands[0], rd(st_t, i, i.operands[1]))
                    if i.operands[0].size == 4:
                        wr(st, i, i.operands[0], rd(st, i, i.operands[0]))
                    kt, kf = skey(st_t, nxt), skey(st, nxt)
                    if kt[1] == kf[1]:


                        wr(st, i, i.operands[0], None)
                        seg.code.append((cur, pre_txt))
                        stats["cmov_data"] += 1
                        cur = nxt
                        continue
                    kt = (nxt, kt[1], ("sel", cur, 1))
                    kf = (nxt, kf[1], ("sel", cur, 0))
                    seg.term = ("sel", cur, cc, lastflag, kt, kf)
                    work.append((nxt, st, ("sel", cur, 0), fc + 1))
                    work.append((nxt, st_t, ("sel", cur, 1), fc + 1))
                    stats["sel"] += 1
                    break
                if kind == "set":
                    wr(st, i, i.operands[0], None)
                    seg.code.append(
                        (cur, pre_txt + "   ; cond<-" + (lastflag[1] if lastflag else "?")))
                    stats["set"] += 1
                    cur = nxt
                    continue
            if m in FLAGSET:
                lastflag = (cur, pre_txt)
            kind, nx = res
            if kind == "next" or kind == "call":


                if m == "call":
                    seg.code.append((cur, pre_txt))
                elif (m in ("cmp", "test") or m.startswith("j")
                      or m.startswith("cmov") and flags_of(st.f) is not None):
                    pass
                elif m in ("nop",):
                    pass
                else:
                    keep = False
                    for op in i.operands:
                        if op.type == X.X86_OP_MEM and (op.access & capstone.CS_AC_WRITE):
                            a = memaddr(st, i, op)
                            keep = True
                            if isfp(a) and a[1] in st.k:
                                keep = False
                    if not keep:
                        for w in ww:
                            if w in FULL and getreg(st, w) is None:
                                keep = True
                    if keep:
                        seg.code.append((cur, pre_txt))
                cur = nx
                continue
            if kind == "jmp":
                cur = nx
                continue
            if kind == "ret":
                seg.code.append((cur, pre_txt))
                seg.term = ("ret",)
                stats["ret"] += 1
                break
            if kind == "ijmp":
                seg.code.append((cur, pre_txt))
                seg.term = ("ijmp",)
                stats["ijmp"] += 1
                break
        if len(segs) % 20000 == 0 and log:
            print(len(segs), nsteps, len(work), time.time() - t0, file=log, flush=True)
    return segs, nsteps, stats


if __name__ == "__main__":
    lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
    sset_path, segs_path, live_path = sys.argv[3], sys.argv[4], sys.argv[5]
    abstract.SSET = pickle.load(open(sset_path, "rb"))
    LIVE.update(pickle.load(open(live_path, "rb")))
    if len(sys.argv) > 6:
        UNROLL = int(sys.argv[6])
    prev_ls = None
    segs = {}
    for it in range(80):
        NEWS.clear()
        NEWSLOT.clear()
        VISITED.clear()
        t = time.time()
        segs, n, stats = explore(lo, lo, hi)
        print("iter", it, "segs", len(segs), "steps", n, dict(stats),
              "time %.1f" % (time.time() - t),
              "news", len(NEWS), len(NEWSLOT), flush=True)
        if NEWS or NEWSLOT:
            abstract.SSET |= NEWS
            continue
        if not STATESLOTS:
            break
        ls = slot_liveness(segs)
        if ls == prev_ls:
            break
        prev_ls = ls
        LIVESLOT = ls
    with open(sset_path, "wb") as fh:
        pickle.dump(abstract.SSET, fh)
    with open(segs_path, "wb") as fh:
        pickle.dump({k: (v.code, v.term) for k, v in segs.items()}, fh)
    with open(segs_path + ".vis", "wb") as fh:
        pickle.dump(VISITED, fh)
    with open(segs_path + ".slots", "wb") as fh:
        pickle.dump(STATESLOTS, fh)
    print("final segs", len(segs))
