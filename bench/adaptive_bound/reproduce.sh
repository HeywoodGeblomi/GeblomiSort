#!/usr/bin/env bash
# Rebuild the scratch layout the prereg'd harness expects, then run it.
#   bench/adaptive_bound/reproduce.sh selftest    correctness fuzz only
#   bench/adaptive_bound/reproduce.sh gate        v2 gate (seeds 2001-2030), writes out/v2_gate.csv  (about 5 minutes)
#   bench/adaptive_bound/reproduce.sh v1gate      original header 5e8b36f on seeds 1001-1030 (about 6 minutes)
# Needs: g++ with C++20, git, python3 with numpy (for analysis only).
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
T="${LB_WORK:-$(mktemp -d)}"
OUT="${LB_OUT:-$HERE/out}"
mkdir -p "$T/public/geblomi-sort" "$T/bench" "$T/v2/public/geblomi-sort" "$T/v2/bench" "$T/v2/harness" "$OUT"
# v1 side: the ORIGINAL header from git history (5e8b36f), untouched.
git -C "$ROOT" show 5e8b36f02aa1e290f31c092397744bb5dca0e5c5:public/geblomi-sort/GeblomiSort.hpp > "$T/public/geblomi-sort/GeblomiSort.hpp"
git -C "$ROOT" show 5e8b36f02aa1e290f31c092397744bb5dca0e5c5:bench/meter.hpp > "$T/bench/meter.hpp"
git -C "$ROOT" show 5e8b36f02aa1e290f31c092397744bb5dca0e5c5:bench/meter_header.py > "$T/bench/meter_header.py"
# v2 side: the header in this tree.
cp "$ROOT/public/geblomi-sort/GeblomiSort.hpp" "$T/v2/public/geblomi-sort/GeblomiSort.hpp"
cp "$ROOT/bench/meter.hpp" "$ROOT/bench/meter_header.py" "$T/v2/bench/"
cp "$HERE"/harness/* "$T/v2/harness/"
cp "$HERE/prereg/code_v2/Makefile" "$T/v2/Makefile"
(cd "$T" && python3 bench/meter_header.py >/dev/null)
(cd "$T/v2" && python3 bench/meter_header.py >/dev/null && make -s run_gate_v2 run_gate_v1)
case "${1:-selftest}" in
  selftest) "$T/v2/run_gate_v2" selftest ;;
  gate)     "$T/v2/run_gate_v2" gate > "$OUT/v2_gate.csv"; echo "wrote $OUT/v2_gate.csv"
            python3 "$HERE/harness/analyze.py" "$OUT/v2_gate.csv" > "$OUT/summary_v2.md"; grep -E '^(L|M) ' "$OUT/summary_v2.md" ;;
  v1gate)   "$T/v2/run_gate_v1" gate 1001 1030 > "$OUT/v1_gate.csv"; echo "wrote $OUT/v1_gate.csv" ;;
  *) echo "usage: $0 selftest|gate|v1gate"; exit 2 ;;
esac
