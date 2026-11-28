# PREREG_lowerbound_v2: does the natural-run-merge fix make GeblomiSort meet the adaptive comparison bound?

Author: Heywood Geblomi (approved by Heywood, message pt1012u "Path 1"). Scratch repo, not published.
Locked before the OpenTimestamps stamp and before any gate run. Its sha256 is printed and stamped before any run on
gate seeds 2001-2030. No rescue: the bars below are not changed after seeing the gate.

## What v1 showed (context, already recorded)

v1 prereg sha256 79600355f2cc7278920e8d5676ae3cdc6827d602ef3c2d2398af1453c013f9b9, seeds 1001-1030, commit 6dd32f4.
The original header (5e8b36f) met B only for k=1 (4 of 28 cells under criterion M, 10 of 28 under the literal criterion L).
Cause: the "Verge-style patterned" route reverses descending runs and then calls pdqsort on the whole array, and the
route is picked from an every-(n/64)th-element sample, so it flips between seeds.

## The fix under test (working header v2/public/geblomi-sort/GeblomiSort.hpp)

The original header `public/geblomi-sort/GeblomiSort.hpp` is untouched. v2 adds, and only adds, a first stage to
`geblomi::sort` (new entry `sort_routed`, same behaviour otherwise):

1. FULL-SCAN natural-run detection over every adjacent pair (strictly descending runs, non-descending runs),
   stopping as soon as more than 128 runs are seen (kMergeMaxRuns = 128). No sampling.
2. One run covering everything: already sorted (return) or strictly descending (reverse in place, return). n-1 comparisons.
3. Merge route: if there are at most 128 runs AND n >= 8 * runs (average run length at least 8): reverse descending runs in place,
   then merge runs with the **powersort** merge policy (Munro-Wild node power) using a **galloping merge**
   (timsort-style merge_lo / merge_hi, trim by exponential search, kMinGallop = 7, not adaptive).
4. Otherwise (more than 128 runs, or runs too short, or n < 64): the unchanged v1 pipeline (the old sampled probe, then
   early-exit / Verge-style / pdqsort / ska_sort).

Tradeoff stated plainly: the merge route uses one scratch buffer of min(|A|,|B|) elements per merge, at most n/2 elements.
That is NOT O(1) extra memory. NON_CLAIMS.md of GeblomiSort says O(1) refers to the hybrid path as implemented; the merge route
would break that sentence. An in-place merge (SymMerge) would keep O(1) memory at the cost of more moves and probably more
comparisons; it is not tested here. Peak buffer (elements) is recorded per trial as buf_peak.

Constants kMergeMaxRuns = 128, kMergeMinAvgRun = 8, kMinGallop = 7 were chosen before any run, from design reasoning, and
are fixed. Development used seeds 900-902 (correctness self-test, no cost printed) and seeds 3001-3003 with n up to 2^18
(a cost sanity check I looked at; it showed no routing or correctness problem and nothing was changed after it).
Correctness: an ASan/UBSan self-test, a 3000-round int64 fuzz (duplicates, mixed runs, less and greater) and a stability
test on merge-route input passed before this prereg. Gate seeds were not used for any of this.

## Claim (same as v1)

On k-run int64 input, geblomi::sort on the plain std::less route MEETS the adaptive information-theoretic comparison bound

    B = log2( n! / prod_i (r_i!) ) + n,   r_i = declared run lengths.

Not a claim to beat a lower bound. Not claimed: any bound for pdqsort / std::sort (metered for reference only), anything for
random / radix / word-RAM input, any timing claim, any O(1)-memory claim.

## Null

For at least one (n, k) cell, the median comparator calls exceed 1.25 * B (or the cell is not on the comparison route).

## Input class, grid, seeds (unchanged generator harness/gen.hpp, same sha256 as v1)

n in {2^10, 2^14, 2^18, 2^22}; k in {1, 2, 3, 4, 8, 16, 64}; 28 cells; int64 values iid uniform in [0, 2^62);
Dirichlet(1,...,1) run lengths with minimum 4; mixed ascending/descending runs by fair coin per run.
**Fresh gate seeds: 2001 through 2030 inclusive** (30 per cell), distinct from v1's 1001-1030.

## Statistic and pass bars (same as v1, no rescue)

Per seed: rho_s = calls_s / B_s. Cell statistic = median over the 30 seeds of rho_s. 95% CI = percentile bootstrap of the median,
10000 resamples, numpy default_rng(20261128).

- **L (literal):** median rho <= 1.25 AND CI upper bound < 1.25.
- **M (comparison-model qualified):** L AND median digit reads over the 30 seeds = 0.
- Both verdicts and every cell are reported whatever they show. The qualified claim "meets the adaptive comparison bound"
  HOLDS iff all 28 cells pass M.

## Prediction (written before the run, can be wrong)

P1: k = 1 passes at all n (it did in v1: n-1 plus no probe cost now). P2: k >= 2 routes to merge in every seed (full scan, no
sampling) with 0 digit reads. P3: medians land near 1.0 to 1.2 of B, so most k >= 2 cells pass M; the risk cells are skewed
Dirichlet draws at k = 2 and 3 (development saw individual seeds up to about 1.4), and the CI upper bound < 1.25 may fail where
the spread is wide. I expect at least 24 of 28 cells to pass M. If fewer, the diagnosis goes in the report.

## Controls (reported only, not scored)

random, sorted, reverse, organ-pipe at the same n and seeds, with calls, digit reads, route and ratio to the control's own declared B.
Random and radix are NOT scored against n log n.

## Head-to-head and timing (descriptive, not scored)

After the gate: (a) the v1 header run on seeds 2001-2030 with the same harness (paired inputs); (b) the v2 header run on
seeds 1001-1030 (the same inputs as the v1 gate); (c) timing, product (unmetered) headers v1 and v2, seed 2001 instance per
cell, ns per element, median of 7, `taskset -c 2`, `g++ -O2 -std=c++20`, pdqsort and std::sort alongside; environment
recorded in results/environment.txt.

## Sha256 of every code file

```
d4f810dca37df282ab6c39375c2a9255c9836580452b55928496aee64c1a21ed  public/geblomi-sort/GeblomiSort.hpp
da2113d670c4937cd23646e501781fe3408c5de2f54c197e57011f8fb1dbc7fc  bench/meter.hpp
05c1ae2b9a61a11d659af45209e7569d1026a13dc1b4f7ca57f88e16ed5c429b  bench/meter_header.py
c2bf640c1169e665fe6fc9e1f471a73fc2d09d28bd5c24a9d2faf12f8751fa74  bench/metered/GeblomiSort.hpp
eecec2367a28df1d409c723ab4cc21d1cb6ed0f8565cf138001e5dd04e617298  public/geblomi-sort/GeblomiSort.hpp
b2714299f16d2df527a454a04b0fdd642158c0e6fe766563ee1f1ac3039051fe  bench/metered/GeblomiSort.hpp
09d92ddd14d4c74accfc8c0325671c167f7b48c53d7aaf7820db36b163492f76  harness/gen.hpp
98078d2dbbd45aa03d3410d1bbd9651863851b31bcdf828d38b7abbdc52822b3  harness/run_gate.cpp
14f0bc14eb4232dde0d4e2674654cadcabc470455d57889bc1ba76264d3d4c2e  harness/time_gate.cpp
71e4de683af76fd91e6e2a22071a2142012e31e32153d401dafb381724f4b5ef  harness/analyze.py
4574da3d31def65fb5507fa7952454631fa3a6bf7ff382f72c0f25fdb56ea0f2  harness/compare.py
113f11222bd8c871a3abae3c421890e22d570f6c9b312b40867ff6cb68cb5360  Makefile
```

Run order: `make` (done), `./run_gate_v2 selftest` (done), `./run_gate_v2 gate > results/v2_gate_2001-2030.csv` (single run),
`python3 harness/analyze.py results/v2_gate_2001-2030.csv > results/summary_v2.md`, then the descriptive runs above.
