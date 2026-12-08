import collections
import pickle
import statistics
import sys

from abstract import FULL, X, capstone, insn

from peimage import text_ins

VOLR = ["rax", "rcx", "rdx", "r8", "r9", "r10", "r11"]


def fullname(n):
    return FULL[n][0] if n in FULL else None


def usedef(i):
    m = i.mnemonic
    U = set()
    D = set()
    SU = set()
    SD = set()
    try:
        rr, ww = i.regs_access()
    except Exception:
        rr, ww = [], []
    for r in rr:
        f = fullname(i.reg_name(r))
        if f:
            U.add(f)
    for r in ww:
        nm = i.reg_name(r)
        f = fullname(nm)
        if f and FULL[nm][1] >= 4:
            D.add(f)
        elif f:

            U.add(f)
    if (m in ("xor", "sub") and len(i.operands) == 2
            and i.operands[0].type == X.X86_OP_REG and i.operands[1].type == X.X86_OP_REG
            and i.operands[0].reg == i.operands[1].reg):
        U.discard(fullname(i.reg_name(i.operands[0].reg)))
    if m.startswith("cmov") and i.operands[0].size == 4:
        U.add(fullname(i.reg_name(i.operands[0].reg)))
    for op in i.operands:
        if (op.type == X.X86_OP_MEM and op.mem.base
                and i.reg_name(op.mem.base) == "rbp" and not op.mem.index):
            if m == "lea":
                continue
            if (op.access & capstone.CS_AC_WRITE and op.size >= 4
                    and not (op.access & capstone.CS_AC_READ)):
                SD.add(op.mem.disp)
            else:
                SU.add(op.mem.disp)
    if m == "call":
        U |= {"rcx", "rdx", "r8", "r9"}
        D |= set(VOLR)
    if m == "ret":
        U.add("rax")
    return U, D, SU, SD


def liveness(lo, hi):
    ins = [x for x in text_ins() if lo <= x[0] < hi]
    leaders = {lo}
    for k, (a, s, m, o) in enumerate(ins):
        if m.startswith("j") or m in ("ret",):
            if k + 1 < len(ins):
                leaders.add(ins[k + 1][0])
            if o.startswith("0x"):
                leaders.add(int(o, 16))
    blocks = {}
    order = []
    cur = None
    for k, (a, s, m, o) in enumerate(ins):
        if a in leaders:
            cur = a
            blocks[cur] = []
            order.append(cur)
        if cur is None:
            continue
        blocks[cur].append(k)
    succ = {}
    for b, ks in blocks.items():
        a, s, m, o = ins[ks[-1]]
        ss = []
        if m == "jmp":
            if o.startswith("0x"):
                ss.append(int(o, 16))
        elif m.startswith("j"):
            ss.append(int(o, 16))
            ss.append(a + s)
        elif m in ("ret", "int3", "ud2"):
            pass
        else:
            ss.append(a + s)
        succ[b] = [x for x in ss if x in blocks]
    UD = {}
    for b, ks in blocks.items():
        gen = set()
        kill = set()
        sgen = set()
        skill = set()
        for k in ks:
            i = insn(ins[k][0])
            U, D, SU, SD = usedef(i)
            gen |= (U - kill)
            kill |= D
            sgen |= (SU - skill)
            skill |= SD
        UD[b] = (gen, kill, sgen, skill)
    pred = collections.defaultdict(list)
    for b, ss in succ.items():
        for s in ss:
            pred[s].append(b)
    LIN = {b: (set(), set()) for b in blocks}
    work = list(order)
    inq = set(work)
    while work:
        b = work.pop()
        inq.discard(b)
        o_r = set()
        o_s = set()
        for s in succ[b]:
            o_r |= LIN[s][0]
            o_s |= LIN[s][1]
        g, kl, sg, sk = UD[b]
        nr = g | (o_r - kl)
        ns = sg | (o_s - sk)
        if nr != LIN[b][0] or ns != LIN[b][1]:
            LIN[b] = (nr, ns)
            for p in pred[b]:
                if p not in inq:
                    inq.add(p)
                    work.append(p)
    return {b: (frozenset(r), frozenset(s)) for b, (r, s) in LIN.items()}


if __name__ == "__main__":
    lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
    L = liveness(lo, hi)
    with open(sys.argv[3], "wb") as fh:
        pickle.dump(L, fh)
    print("blocks %d, mean live regs %.1f, mean live slots %.1f" % (
        len(L),
        statistics.mean(len(r) for r, s in L.values()) if L else 0,
        statistics.mean(len(s) for r, s in L.values()) if L else 0))
