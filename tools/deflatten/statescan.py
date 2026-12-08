import collections
import pickle
import sys

import abstract
from abstract import Fork, State, X, insn, isfp, rd, step

from peimage import text_ins


def collect(lo, hi):
    ins = [x for x in text_ins() if lo <= x[0] < hi]
    leaders = set()
    for a, s, m, o in ins:
        if m.startswith("j") and o.startswith("0x"):
            leaders.add(int(o, 16))
    seen = collections.Counter()
    regs = collections.Counter()
    st = State()
    prev_branch = True
    for a, s, m, o in ins:
        if a in leaders or prev_branch:
            st = State()
        i = insn(a)
        prev_branch = m.startswith("j") or m in ("ret", "call")
        if m == "cmp" and i.operands[0].size == 4:
            for a_, b_ in ((0, 1), (1, 0)):
                v = rd(st, i, i.operands[b_])
                ov = rd(st, i, i.operands[a_])
                if (v is not None and not isfp(v) and ov is None
                        and 0x10000 <= v <= 0xffff0000):
                    seen[v] += 1
                    op = i.operands[a_]
                    regs[i.reg_name(op.reg) if op.type == X.X86_OP_REG else "mem"] += 1
        try:
            step(st, i)
        except Fork:
            st = State()
        except Exception:
            st = State()
    return seen, regs


if __name__ == "__main__":
    lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
    seen, regs = collect(lo, hi)
    print("state candidates %d, comparisons %d" % (len(seen), sum(seen.values())))
    print("compared against:", regs.most_common(16))
    with open(sys.argv[3], "wb") as fh:
        pickle.dump(set(seen), fh)
