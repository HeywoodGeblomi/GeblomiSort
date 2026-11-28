#!/usr/bin/env python3
"""Locked analysis. Usage: analyze.py results/gate.csv > results/summary.md"""
import sys, csv, collections
import numpy as np
BOOT, BOOT_SEED, BAR = 10000, 20261128, 1.25
rows = list(csv.DictReader(open(sys.argv[1])))
cells = collections.OrderedDict()
for r in rows:
    cells.setdefault((r['kind'], int(r['n']), int(r['k'])), []).append(r)
rng = np.random.default_rng(BOOT_SEED)
out = []
def stats(rs, bcol='B_decl'):
    calls = np.array([float(r['calls_geb']) for r in rs]); B = np.array([float(r[bcol]) for r in rs])
    dig = np.array([float(r['digits_geb']) for r in rs])
    rho = calls / B
    idx = rng.integers(0, len(rho), size=(BOOT, len(rho)))
    boots = np.median(rho[idx], axis=1)
    lo, hi = np.percentile(boots, [2.5, 97.5])
    routes = collections.Counter(r['route'] for r in rs)
    return dict(med_calls=np.median(calls), med_B=np.median(B), med_rho=np.median(rho), lo=lo, hi=hi,
                med_dig=np.median(dig), routes=routes, pdq=np.median([float(r['calls_pdq'])/b for r,b in zip(rs,B)]),
                std=np.median([float(r['calls_std'])/b for r,b in zip(rs,B)]))
hdr = "| n | k | median calls | median B | median calls/B | 95% CI | L (literal) | median digit reads | in-model | M (qualified) | routes (of 30) | pdq calls/B | std calls/B |\n|--:|--:|--:|--:|--:|:--:|:--:|--:|:--:|:--:|:--|--:|--:|"
out.append("## Gate cells (k-run, scored)\n"); out.append(hdr)
allL, allM = [], []
for (kind, n, k), rs in cells.items():
    if kind != 'krun': continue
    assert len(rs) == 30
    s = stats(rs)
    L = s['med_rho'] <= BAR and s['hi'] < BAR
    inm = s['med_dig'] == 0
    M = L and inm
    allL.append((n, k, L)); allM.append((n, k, M))
    rt = ", ".join(f"{a}:{b}" for a, b in sorted(s['routes'].items()))
    out.append(f"| 2^{n.bit_length()-1} | {k} | {s['med_calls']:.0f} | {s['med_B']:.0f} | {s['med_rho']:.3f} | [{s['lo']:.3f}, {s['hi']:.3f}] | {'PASS' if L else 'FAIL'} | {s['med_dig']:.0f} | {'yes' if inm else 'NO (radix)'} | {'PASS' if M else 'FAIL'} | {rt} | {s['pdq']:.2f} | {s['std']:.2f} |")
out.append(f"\nL (literal, as approved): {sum(x[2] for x in allL)}/28 cells pass -> claim {'HOLDS' if all(x[2] for x in allL) else 'DOES NOT HOLD'}")
out.append(f"M (comparison-model qualified): {sum(x[2] for x in allM)}/28 cells pass -> claim {'HOLDS' if all(x[2] for x in allM) else 'DOES NOT HOLD'}")
for kk in (1, 2, 3, 4, 8, 16, 64):
    out.append(f"- k={kk}: L pass {sum(1 for x in allL if x[1]==kk and x[2])}/4, M pass {sum(1 for x in allM if x[1]==kk and x[2])}/4")
out.append("\n## Controls (reported only, not scored; ratio uses declared B of the control's own run structure)\n")
out.append("| kind | n | median calls | median B | median calls/B | median digit reads | routes | pdq calls/B | std calls/B |\n|:--|--:|--:|--:|--:|--:|:--|--:|--:|")
for (kind, n, k), rs in cells.items():
    if kind == 'krun': continue
    s = stats(rs); rt = ", ".join(f"{a}:{b}" for a, b in sorted(s['routes'].items()))
    out.append(f"| {kind} | 2^{n.bit_length()-1} | {s['med_calls']:.0f} | {s['med_B']:.0f} | {s['med_rho']:.3f} | {s['med_dig']:.0f} | {rt} | {s['pdq']:.2f} | {s['std']:.2f} |")
out.append("\n## Secondary: ratio using B from maximal monotone runs of the generated data (not scored)\n")
out.append("| n | k | median maximal runs | median calls/B_maxrun |\n|--:|--:|--:|--:|")
for (kind, n, k), rs in cells.items():
    if kind != 'krun': continue
    s = stats(rs, 'B_maxrun')
    out.append(f"| 2^{n.bit_length()-1} | {k} | {np.median([float(r['n_maxruns']) for r in rs]):.0f} | {s['med_rho']:.3f} |")
print("\n".join(out))
