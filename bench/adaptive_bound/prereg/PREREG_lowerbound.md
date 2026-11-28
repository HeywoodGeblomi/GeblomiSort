# PREREG_lowerbound: GeblomiSort meets the adaptive comparison bound on k-run input

Author: Heywood Geblomi (approved by Heywood, messages pt1010u, pt1011u). Scratch repo, not published.
Locked before the OpenTimestamps stamp and before any gate run. Its sha256 is printed and stamped
before any run on gate seeds 1001-1030. No rescue: bars below are not changed after seeing the gate.

## Claim (approved wording)

On k-run int64 input, `geblomi::sort` on the plain `std::less` route MEETS the adaptive
information-theoretic comparison bound

    B = log2( n! / prod_i (r_i!) ) + n

where r_i are the run lengths. This is NOT a claim to beat a lower bound.
Not claimed: any bound for pdqsort or std::sort (they are metered for reference only),
any claim for random, radix or word-RAM inputs, any timing claim.

## Null

For at least one (n, k) cell, the median comparator calls exceed 1.25 * B.

## Subject under test

GeblomiSort commit 5e8b36f02aa1e290f31c092397744bb5dca0e5c5 (HeywoodGeblomi/GeblomiSort main, v2.7.0 lineage),
product header `public/geblomi-sort/GeblomiSort.hpp`, untouched copy. Metered copy produced by the
unchanged `bench/meter_header.py`. Call: `geblomi::sort(begin, end, geb_meter::CountLess{})`, which the metered
header routes like `std::less<>`. Metric M = comparator calls (`geb_meter::cmp`: comparator calls plus ska_sort's
std::sort fallback). Radix digit reads (`geb_meter::digit`) and the probe route are recorded per trial.
Reference: libstdc++ std::sort and the header's amalgamated pdqsort, each with a counting comparator.
Every sorted output is verified equal to std::sort's output; a mismatch aborts the run.

## Input class X_k (generator in harness/gen.hpp)

- n in {2^10, 2^14, 2^18, 2^22}; k in {1, 2, 3, 4, 8, 16, 64}; 28 cells.
- Values: iid uniform in [0, 2^62), int64.
- Run lengths: Dirichlet(1,...,1) split of n into k runs, each at least 4 long
  (4 + largest-remainder rounding of n-4k shares), then the declared runs are cut from the sequence in order.
- Each run is sorted ascending or descending by an independent fair coin (mixed directions).
- B uses the DECLARED run lengths r_i (exact via lgamma). The same formula on the maximal strictly monotone runs
  of the generated data is recorded as B_maxrun and reported only as a secondary column.

## Seeds

Gate seeds: 1001 through 1030 inclusive (30 per cell). Per-instance RNG = mt19937_64 seeded from
splitmix(n, k, seed, kind). Development/self-test seeds 900-902 were used only to check compile, sorted-output
correctness and generator invariants (the self-test prints no cost data). Gate seeds were not used for anything else.

## Statistic and pass bars (no rescue)

Per seed s: rho_s = calls_s / B_s. Cell statistic = median over the 30 seeds of rho_s.
95% CI = percentile bootstrap of that median, 10000 resamples of the 30 seeds, numpy default_rng(20261128).

- **Criterion L (literal, as approved):** a cell passes iff median rho <= 1.25 AND the CI upper bound < 1.25.
  The claim as approved HOLDS iff all 28 cells pass L.
- **Criterion M (comparison-model qualified, added here before any run):** a radix route reads digits instead of
  comparing, so passing on comparator calls alone can be vacuous. A cell is IN-MODEL iff the median digit reads over
  its 30 seeds is 0. A cell passes M iff it passes L AND is in-model. The qualified claim "meets the adaptive
  *comparison* bound" HOLDS iff all 28 cells pass M.
- Both verdicts, and every cell, are reported whatever they show. The headline sentence states both.

## Prediction (written before the run, can be wrong)

P-M: under M, k = 1 and k = 2 pass at all four n; k >= 3 does not pass at any n (CAP=2 documented: 3+ long runs stay
on pdqsort or the radix route). P-L: under L the k >= 3 cells are uncertain because a random-looking probe routes to
ska radix with few comparator calls. A clean null at k >= 3 is a valid result and points to the forward fix
(raise CAP or add a proper run-merge route).

## Controls (reported only, not scored)

random, sorted, reverse, organ-pipe at the same four n and seeds 1001-1030, with calls, digit reads, route and the ratio to
the control's own declared-run B (random uses k=1 formula only for reference). Random and radix are NOT scored against
n log n.

## Secondary timing (not part of any pass bar)

Product (unmetered) header, seed 1001 instance per cell, ns per element, median of 7 repetitions per sorter (input
copied outside the timer, output checked sorted), pinned with `taskset -c 2`. Host, g++ and flags recorded in
results/environment.txt. Flags: `g++ -O2 -std=c++20`.

## Sha256 of every code file

```
d4f810dca37df282ab6c39375c2a9255c9836580452b55928496aee64c1a21ed  public/geblomi-sort/GeblomiSort.hpp
da2113d670c4937cd23646e501781fe3408c5de2f54c197e57011f8fb1dbc7fc  bench/meter.hpp
05c1ae2b9a61a11d659af45209e7569d1026a13dc1b4f7ca57f88e16ed5c429b  bench/meter_header.py
c2bf640c1169e665fe6fc9e1f471a73fc2d09d28bd5c24a9d2faf12f8751fa74  bench/metered/GeblomiSort.hpp
09d92ddd14d4c74accfc8c0325671c167f7b48c53d7aaf7820db36b163492f76  harness/gen.hpp
405548a9b28b9ea5de4216c8b565b7f2959fd97d4f0c56a38565e66af457518f  harness/run_gate.cpp
bea4f1feb2213480f1ca424c352daadc08a54086a060ddb19e2eab557ca8d046  harness/time_gate.cpp
71e4de683af76fd91e6e2a22071a2142012e31e32153d401dafb381724f4b5ef  harness/analyze.py
cefad7d6105aeab2469bb6ec52d997010d3ab66477a0f8bc2dd2f09906b5f9e2  Makefile
```

Run order: `make`, `./run_gate selftest` (already done), `./run_gate gate > results/gate.csv` (single run),
`python3 harness/analyze.py results/gate.csv > results/summary.md`, then `taskset -c 2 ./time_gate > results/timing.csv`.
