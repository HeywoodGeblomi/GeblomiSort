#!/usr/bin/env python3
"""GeblomiSort/bench: descriptive table for three frozen routes."""

from __future__ import annotations

import argparse
import csv
import hashlib
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from policies.a_only import POLICIES
from tripwire.identity import check as identity_check

STABLE = [
    "generator",
    "seed",
    *[f"a{i}" for i in range(32)],
    "c_pdq",
    "c_std",
    "c_geb",
    "d_geb",
    "c_geb_fb",
    "geb_route",
    "r_star",
]


def load_oracle(path):
    with open(path, newline="") as f:
        return list(csv.DictReader(f))


def stable_hash(rows):
    h = hashlib.sha256()
    for r in rows:
        h.update((",".join(r[k] for k in STABLE) + "\n").encode())
    return h.hexdigest()


def mean(xs):
    return sum(xs) / len(xs) if xs else float("nan")


def describe(rows):
    n = len(rows)
    print("route,mean_cmps,mean_digits,mean_cost,mean_ns,win_rate")
    for key, ccol, dcol, ncol in (
        ("pdq_full", "c_pdq", None, "ns_pdq"),
        ("std_sort_full", "c_std", None, "ns_std"),
        ("geblomi_full", "c_geb", "d_geb", "ns_geb"),
    ):
        cmps = [int(r[ccol]) for r in rows]
        digits = [int(r[dcol]) for r in rows] if dcol else [0] * n
        ns = [int(r[ncol]) for r in rows if ncol in r and r[ncol] != ""]
        wins = sum(1 for r in rows if r["r_star"] == key)
        # mean_cost = comparator calls + digit reads, 1:1 (the cost r_star ranks by)
        cost = [c + d for c, d in zip(cmps, digits)]
        print(f"{key},{mean(cmps):.2f},{mean(digits):.2f},{mean(cost):.2f},{mean(ns):.0f},{wins / n:.4f}")
    fb = [int(r["c_geb_fb"]) for r in rows]
    fb_ns = [int(r["ns_geb_fb"]) for r in rows if r.get("ns_geb_fb")]
    print(f"geblomi_fallback,{mean(fb):.2f},0.00,{mean(fb):.2f},{mean(fb_ns):.0f},n/a")
    print(
        "note,comparisons on the radix route are not the comparison model "
        "(digit reads are the cost there, and the log2 n! bound applies only "
        "to comparison routes)"
    )
    print("by_generator,generator,trials,mean_c_geb,mean_d_geb,mean_c_geb_fb,geb_route")
    gens = []
    for r in rows:
        if r["generator"] not in gens:
            gens.append(r["generator"])
    for gen in gens:
        sub = [r for r in rows if r["generator"] == gen]
        routes = sorted({r["geb_route"] for r in sub})
        route = routes[0] if len(routes) == 1 else "mixed"
        print(
            f"by_generator,{gen},{len(sub)},"
            f"{mean([int(r['c_geb']) for r in sub]):.2f},"
            f"{mean([int(r['d_geb']) for r in sub]):.2f},"
            f"{mean([int(r['c_geb_fb']) for r in sub]):.2f},"
            f"{route}"
        )


def policy_losses(rows):
    losses = {}
    for name, fn in POLICIES.items():
        miss = 0
        for r in rows:
            a = [int(r[f"a{i}"]) for i in range(32)]
            if fn(a) != r["r_star"]:
                miss += 1
        losses[name] = miss / len(rows)
    return losses


def ensure_oracle(path: Path) -> None:
    if path.exists():
        return
    binary = Path("bench/count_routes")
    if not binary.exists():
        print("REFUSE: missing oracle and bench/count_routes; compile from repo root")
        raise SystemExit(2)
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w") as f:
        subprocess.check_call([str(binary)], stdout=f)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--oracle", default="bench/oracle.csv")
    p.add_argument("--expect-hash", default="")
    args = p.parse_args()
    oracle = Path(args.oracle)
    ensure_oracle(oracle)
    rows = load_oracle(oracle)
    if len(rows) != 210:
        print(f"REFUSE: expected 210 scored trials, got {len(rows)}")
        return 2
    digest = stable_hash(rows)
    print(f"stable_sha256,{digest}")
    if args.expect_hash and digest != args.expect_hash:
        print("REFUSE: stable hash mismatch")
        return 3
    describe(rows)
    tw = identity_check(policy_losses(rows))
    print("identity_tripwire," + ("PASS" if tw["pass"] else "FAIL"))
    if tw["identity_hits"]:
        print("identity_hits," + " ".join(tw["identity_hits"]))
        print("identity loss==0 fails; no necessity claim")
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
