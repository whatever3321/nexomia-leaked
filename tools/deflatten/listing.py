import pickle
import sys


def succs(t):
    if t[0] == "goto":
        return [t[1]]
    if t[0] in ("br", "sel"):
        return [t[4], t[5]]
    return []


def main(nodes_path, out_path):
    with open(nodes_path, "rb") as fh:
        entry, nodes = pickle.load(fh)

    order = []
    seen = set()
    st = [entry]
    while st:
        k = st.pop()
        if k in seen:
            continue
        seen.add(k)
        order.append(k)
        for s in reversed(succs(nodes[k][1])):
            if s not in seen:
                st.append(s)

    nid = {k: "L%d_%x" % (n, k[0]) for n, k in enumerate(order)}
    tot = 0
    with open(out_path, "w") as out:
        for k in order:
            code, t = nodes[k]
            out.write("\n%s:\n" % nid[k])
            for a, txt in code:
                out.write("  %x  %s\n" % (a, txt))
                tot += 1
            if t[0] == "goto":
                out.write("  goto %s\n" % nid.get(t[1], "?"))
            elif t[0] in ("br", "sel"):
                lf = t[3][1] if t[3] else "?"
                out.write("  %s @%x if %s [%s] then %s else %s\n"
                          % (t[0], t[1], t[2], lf, nid.get(t[4], "?"), nid.get(t[5], "?")))
            else:
                out.write("  %s\n" % (t,))
    print("nodes %d, residual instructions %d" % (len(order), tot))
    return len(order), tot


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
