#!/usr/bin/env python3
"""Locked head-to-head. Usage: compare.py old.csv new.csv > out.md
Pairs rows on (kind,n,k,seed). Descriptive only; not scored."""
import sys, csv, collections
import numpy as np
def load(p):
    d = {}
    for r in csv.DictReader(open(p)):
        d[(r['kind'], int(r['n']), int(r['k']), int(r['seed']))] = r
    return d
old, new = load(sys.argv[1]), load(sys.argv[2])
keys = [k for k in new if k in old]
cells = collections.OrderedDict()
for k in keys: cells.setdefault(k[:3], []).append(k)
print("| kind | n | k | seeds | old median calls/B | new median calls/B | old route (of N) | new route (of N) | new median buf/n | new max buf/n |")
print("|:--|--:|--:|--:|--:|--:|:--|:--|--:|--:|")
for c, ks in cells.items():
    ro = np.array([float(old[k]['calls_geb']) / float(old[k]['B_decl']) for k in ks])
    rn = np.array([float(new[k]['calls_geb']) / float(new[k]['B_decl']) for k in ks])
    fo = collections.Counter(old[k]['route'] for k in ks); fn = collections.Counter(new[k]['route'] for k in ks)
    bf = np.array([float(new[k]['buf_peak']) / c[1] for k in ks])
    f = lambda x: ", ".join(f"{a}:{b}" for a, b in sorted(x.items()))
    print(f"| {c[0]} | 2^{c[1].bit_length()-1} | {c[2]} | {len(ks)} | {np.median(ro):.3f} | {np.median(rn):.3f} | {f(fo)} | {f(fn)} | {np.median(bf):.3f} | {bf.max():.3f} |")
