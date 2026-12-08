import collections
import pickle
import sys


def load(fn):
    with open(fn, "rb") as fh:
        return pickle.load(fh)


def succs(term):
    t = term[0] if term else None
    if t == "goto":
        return [term[1]]
    if t in ("br", "sel"):
        return [term[4], term[5]]
    return []


def reach(segs, entry):
    seen = {entry}
    st = [entry]
    while st:
        k = st.pop()
        if k not in segs:
            continue
        for s in succs(segs[k][1]):
            if s not in seen:
                seen.add(s)
                st.append(s)
    return seen


def compact(segs, entry):
    memo = {}

    def res(k):

        if k in memo:
            return memo[k]
        path = []
        cur = k
        seen = set()
        while (cur in segs and not segs[cur][0] and segs[cur][1][0] == "goto"
               and cur not in seen and cur != entry):
            seen.add(cur)
            path.append(cur)
            cur = segs[cur][1][1]
        for p in path:
            memo[p] = cur
        memo[k] = cur
        return cur

    nodes = {}
    st = [entry]
    seen = {entry}
    while st:
        k = st.pop()
        if k not in segs:
            nodes[k] = ([], ("missing",))
            continue
        code, term = segs[k]
        t = term[0]
        if t == "goto":
            nt = ("goto", res(term[1]))
        elif t in ("br", "sel"):
            nt = (t, term[1], term[2], term[3], res(term[4]), res(term[5]))
        else:
            nt = term
        nodes[k] = (code, nt)
        for s in succs(nt):
            if s not in seen:
                seen.add(s)
                st.append(s)
    return nodes


if __name__ == "__main__":
    segs = load(sys.argv[1])
    want = int(sys.argv[2], 16)
    cands = [k for k in segs if k[0] == want and not k[1]]
    if not cands:
        print("error: no entry segment at %#x" % want, file=sys.stderr)
        raise SystemExit(1)
    entry = cands[0]
    R = reach(segs, entry)
    print("segs %d, reachable %d" % (len(segs), len(R)))
    nodes = compact(segs, entry)
    nb = len(nodes)
    ne = sum(len(set(succs(t))) for c, t in nodes.values())
    print("compact nodes %d, edges %d" % (nb, ne))
    print(collections.Counter(t[0] for c, t in nodes.values()))
    real = [k for k, (c, t) in nodes.items() if c or t[0] in ("br", "ret", "ijmp", "out")]
    print("blocks with content %d, distinct addresses %d"
          % (len(real), len(set(k[0] for k in real))))
    outs = [hex(t[1]) for c, t in nodes.values() if t[0] == "out"][:30]
    print("leaves function at:", outs)
    with open(sys.argv[3], "wb") as fh:
        pickle.dump((entry, nodes), fh)
