#!/usr/bin/env python3

import argparse
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import config


os.environ["NEXOMIA_WORK"] = config.work_dir()


def stage(script, *args):
    r = subprocess.run([sys.executable, os.path.join(HERE, script)] + list(args),
                       capture_output=True, text=True, cwd=HERE)
    if r.returncode:
        sys.stderr.write(r.stderr[-4000:] or "stage %s failed\n" % script)
        raise SystemExit(1)
    return r.stdout.strip()


def run(lo, hi, unroll=0):
    tag = "%x" % lo
    w = config.work_file
    sset, live, segs, nodes = (w("S_%s.pkl" % tag), w("live_%s.pkl" % tag),
                               w("segs_%s.pkl" % tag), w("nodes_%s.pkl" % tag))
    out = w("listing_%s.txt" % tag)


    if os.path.exists(segs + ".slots"):
        os.remove(segs + ".slots")

    lo_s, hi_s = "%x" % lo, "%x" % hi
    print("== statescan");  print(stage("statescan.py", lo_s, hi_s, sset))
    print("== liveness");   print(stage("liveness.py", lo_s, hi_s, live))
    args = [lo_s, hi_s, sset, segs, live] + ([str(unroll)] if unroll else [])
    print("== explore");    print(stage("explore.py", *args))
    print("== compact");    print(stage("compact.py", segs, lo_s, nodes))
    print("== listing");    print(stage("listing.py", nodes, out))
    print("\nwrote %s" % out)
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("addr", nargs="?", help="function start, hex (e.g. 14003ab10)")
    ap.add_argument("end", nargs="?", help="function end, hex; default from .pdata")
    ap.add_argument("--unroll", type=int, default=0,
                    help="unroll a segment up to N times before joining; "
                         "helps when a loop's state is needed per iteration")
    ap.add_argument("--list", action="store_true",
                    help="list the largest functions and exit")
    args = ap.parse_args(argv)

    import peimage

    if args.list:
        sz = sorted(((e - s, s, e) for s, e in peimage.FUNCS), reverse=True)
        print("%d functions in .pdata, %s" % (len(peimage.FUNCS), peimage.PATH))
        for n, (size, s, e) in enumerate(sz[:40]):
            print("  %#x  %8d bytes" % (s, size))
        return 0

    if not args.addr:
        ap.error("give a function address, or --list")

    lo = int(args.addr, 16)
    if args.end:
        hi = int(args.end, 16)
    else:
        hi = peimage.func_end(lo)
        if hi is None:
            ap.error("no .pdata entry starts at %#x; pass an end address" % lo)
    print("%s\nfunction %#x-%#x (%d bytes)\nwork dir %s\n"
          % (peimage.PATH, lo, hi, hi - lo, config.work_dir()))
    run(lo, hi, args.unroll)
    return 0


if __name__ == "__main__":
    sys.exit(main())
