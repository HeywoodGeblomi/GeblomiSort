# GeblomiSort

This repository is a C++20 header-only adaptive hybrid 1-D sorter: it looks for natural runs, then routes the rest of the input through a short probe and, depending on the probe, a run-merge, pdqsort, or ska_sort path.

### Quickstart

```bash
# Include path: -I public/geblomi-sort  (drop-in header: public/geblomi-sort/GeblomiSort.hpp)
g++ -O2 -std=c++20 -I public/geblomi-sort tests/correctness.cpp -o correctness && ./correctness
g++ -O2 -std=c++20 -I public/geblomi-sort tests/fast_path.cpp -o fast_path && ./fast_path
g++ -O2 -std=c++20 -I public/geblomi-sort tests/bench.cpp -o charged_bench && ./charged_bench
python3 bench/meter_header.py
```

### Reproducible check

| Check | Command | Expected | Recorded (date, host, commit) |
| --- | --- | --- | --- |
|  |  |  |  |
|  |  |  |  |
|  |  |  |  |

CI on the current branch is `.github/workflows/ace.yml`. Fill this table from a local replay of the correctness, fast-path, and charged-bench commands rather than from earlier write-ups.

### Non-claims

The scope language already in this README, kept as is (see [`NON_CLAIMS.md`](./NON_CLAIMS.md) for the full list):

> - Not a replacement for pdq/ska on all inputs.
> - Not “beats pdq everywhere.”
> - Not photonic hardware.
> - `promote_ready=false` for any universal-win sentence.
> - A++ not claimed.

---

C++20 header-only adaptive hybrid 1-D sort.

**Include:** `#include "GeblomiSort.hpp"` with `-I public/geblomi-sort`

**Routes on:** a full scan for natural runs (sorted, reverse, or a natural-run merge when there are few runs), then a short probe and Verge-style / pdqsort / ska_sort for everything else. See [Adaptive comparison bound](#adaptive-comparison-bound-a-preregd-gate).

**Does not claim:** not photonic, no χ, not “beats pdq everywhere.”

[![ace](https://github.com/HeywoodGeblomi/GeblomiSort/actions/workflows/ace.yml/badge.svg)](https://github.com/HeywoodGeblomi/GeblomiSort/actions/workflows/ace.yml)

**Product file:** [`public/geblomi-sort/GeblomiSort.hpp`](./public/geblomi-sort/GeblomiSort.hpp) — one-file drop-in.

This repository is the header, tests, and CI.

## Reproduce

```bash
# Correctness (oracle = std::sort; includes N=1e6)
g++ -O2 -std=c++20 -I public/geblomi-sort tests/correctness.cpp -o correctness && ./correctness

# Sorted/reverse fast path (full adjacent scan) and raw-pointer dispatch
g++ -O2 -std=c++20 -I public/geblomi-sort tests/fast_path.cpp -o fast_path && ./fast_path
g++ -O2 -std=c++20 -I public/geblomi-sort tests/pointer_sort.cpp -o pointer_sort && ./pointer_sort

# Charged bench int / int64, N=1e6, 3 trials
g++ -O2 -std=c++20 -I public/geblomi-sort tests/bench.cpp -o charged_bench && ./charged_bench
g++ -O2 -std=c++20 -I public/geblomi-sort tests/bench_i64.cpp -o bench_i64 && ./bench_i64

# Descriptive 210-trial tape (n=1024). From repo root (see bench/README.md)
python3 bench/meter_header.py
g++ -O2 -std=c++20 -o bench/count_routes bench/count_routes.cpp
./bench/count_routes > bench/oracle.csv
python3 bench/routebench.py --oracle bench/oracle.csv
```

CI: `.github/workflows/ace.yml` (correctness, sorted/reverse fast path, pointer dispatch with a timeout, n=1024 routebench, charged int/int64 × O2/O3).

## Adaptive comparison bound: a prereg'd gate

On int64 input made of k natural runs, the natural-run merge route **meets** the adaptive instance bound B = log2(n!/prod r_i!) + n within 1.25x, counted in comparator calls. It is not a beat of any lower bound. The first version of this route failed the same test (10 of 28 cells on the original seeds), the cause was found in the source, and the fix passed 28 of 28 on fresh seeds. The merge route uses up to n/2 extra elements, so the extra-memory claim is now route-specific (see [`NON_CLAIMS.md`](./NON_CLAIMS.md)). Full story, tables, caveats and pre-registration hashes: [`docs/ADAPTIVE_BOUND.md`](./docs/ADAPTIVE_BOUND.md).

## Bench (descriptive, n=1024, 210 trials)

*This table and the cells under "Locked charged surface" were measured on header `5e8b36f`, before the natural-run merge route. They are left as measured and do not describe the merge route. The table's `win_rate` ranked comparator calls only; `bench/routebench.py` and `bench/count_routes.cpp` now rank comparator calls plus digit reads, 1:1 (see `bench/README.md`).*

`geblomi_full` counts the plain `std::less<>` call (`geblomi::sort(begin, end)`). `geblomi_fallback` is a custom comparator on the same inputs: random scalars then take pdqsort, and a reversed input is re-sorted after `std::reverse`. The previous geblomi row was that fallback (mean_cmps 9258.30).

```
route               mean_cmps    mean_digits    mean_ns    win_rate
pdq_full              7735.44           0.00      11823      0.1429
std_sort_full        12146.99           0.00      15692      0.0000
geblomi_full          4348.68        5283.83      19576      0.8571
geblomi_fallback      9258.30           0.00      12167         n/a
```

Comparisons on the radix route are not the comparison model (digit reads are the cost there, and the log2 n! bound applies only to comparison routes).

Descriptive only. Same machine class as bench/ smoke. Not the N=1e6 charged surface. promote_ready=false for any “beats pdq” sentence. mean_ns is this runner, not portable, and includes the bench meter. mean_digits averages all 210 trials; 120 of them (random, two-value, noisy_ramp, biased_walk) take ska_sort and the other 90 read no digits. win_rate = fraction of trials with strictly fewest comparator calls among pdq_full, std_sort_full, and geblomi_full (ties: pdq, then std, then geblomi — see bench/README.md). It does not rank digit reads. Those 120 radix trials are where geblomi_full records the fewest comparator calls; the other geblomi_full wins are the 30 sorted and 30 reverse trials, and pdq_full wins the 30 organ-pipe trials.

## Locked charged surface

N=1e6 locked cells — different suite than the table above.

See [`docs/FIELD_LEVEL_CLAIM.md`](./docs/FIELD_LEVEL_CLAIM.md). Verdict: win = ≥1.20× faster.
Only cells that agree across the required hosts/opts are listed.

### int (B+)

| dist | vs pdq | vs ska |
|------|--------|--------|
| random | win | tie |
| sorted | win | win |
| reverse | win | win |
| patterned | tie | **loss** |
| sawtooth | tie | *(UNSTABLE — dropped)* |

### int64 (A−)

O2 and O3 on CI must agree. Thin surface — two stable dists.

| dist | vs pdq | vs ska |
|------|--------|--------|
| sorted | win | win |
| reverse | win | win |
| random / patterned / sawtooth | *(UNSTABLE — dropped)* | *(partially unstable — see claim)* |

soft@1.20 losses vs pdq on locked cells: **0**.
Flip history lives in the claim appendix — not retuned. Grade **A−** (second type + two opt-levels; not A++).

## Sorted and reverse cost

Confirming sorted or reversed input walks every adjacent pair, then returns or reverses. The old check, for n > 4096, sampled every (n/64)th pair. On this host that sample reported sorted **0.003–0.010 ns/element** and reverse **0.29–0.46 ns/element**. Those figures are withdrawn.

Remeasured after the full scan. int64, `g++ (Ubuntu 13.3.0) -O2 -std=c++20`, median of 7 runs, nanoseconds per element. The input copy sits outside the timer. Host: KVM guest, Intel Xeon family 6 model 207, 4 vCPU, 320 MiB L3.

| n | pattern | GeblomiSort | pdqsort | std::sort |
|------|---------|-------------|---------|-----------|
| 1,024 | sorted | 0.54 | 0.59 | 3.78 |
| 1,024 | reverse | 0.72 | 1.35 | 2.91 |
| 100,000 | sorted | 0.61 | 0.50 | 6.55 |
| 100,000 | reverse | 0.54 | 1.12 | 4.65 |
| 10,000,000 | sorted | 1.08 | 0.67 | 11.58 |
| 10,000,000 | reverse | 1.32 | 1.24 | 6.92 |

The locked N=1e6 sorted and reverse cells above stay wins on this host (int64, -O2, same median-of-7 protocol: sorted 0.32 ns/element vs pdqsort 0.64 and ska_sort 16.6; reverse 0.83 vs pdqsort 1.23 and ska_sort 17.6). At 100,000 and 10,000,000, sorted is slower than pdqsort. Reverse stays ahead of pdqsort at 1,024 and 100,000, and is close at 10,000,000. Both patterns stay ahead of `std::sort` at every size above.

Random int64 (`rand63`, uniform in `[0, 2^63)`, n = 10,000,000) measured 20.14 ns/element before the scan change and 18.75 after, beside pdqsort at 25.40. The full scan runs only after a monotone head, so random inputs do not take it.

## Usage

```cpp
#include "GeblomiSort.hpp"

std::vector<int> v = /* ... */;
geblomi::sort(v.begin(), v.end());
geblomi::sort(v.begin(), v.end(), std::greater<>{});
geblomi::sort(v);
```

```bash
g++ -O3 -std=c++20 -I public/geblomi-sort examples/demo.cpp -o demo && ./demo
```

Requirements: C++20, random-access iterators.

## Honesty

See [`NON_CLAIMS.md`](./NON_CLAIMS.md).

- Not a replacement for pdq/ska on all inputs.
- Not “beats pdq everywhere.”
- Not photonic hardware.
- `promote_ready=false` for any universal-win sentence.
- A++ not claimed.

## Where this sits: duplicate detection and lower bounds

Checking whether a list has any repeats ("element distinctness") has a standard baseline: **sort, then compare neighbors**. A sorter like this one is the engine inside that baseline.

In November 2026 OpenAI posted a preprint, [The matrix multiplication exponent is nine fourths](https://github.com/openai/math/tree/main/preprints/The-matrix-multiplication-exponent-is-nine-fourths-November-24-2026) ([PDF](https://raw.githubusercontent.com/openai/math/main/preprints/The-matrix-multiplication-exponent-is-nine-fourths-November-24-2026/paper.pdf)). Its proof starts from this exact baseline. It builds a sort-then-compare-neighbors network for distinctness (Section 2.2), then argues that a faster matrix multiplication would compress such networks below a proven lower bound for testing many lists at once.

What that does and does not say about this project:

- The bound lives in an algebraic and tensor-network model: arithmetic circuits over a field, and networks of small bit tables. It is not a bound on a CPU running integer or string keys.
- So it **neither confirms nor rules out** any bit-level sorter speed. Radix-style and adaptive routes are outside what it measures. GeblomiSort routes on a probe, then early-exit, Verge-style, pdqsort or ska_sort (see "Routes on" above), and its claims stay the measured cells in the tables above.
- The lower bound it uses for distinctness is small (a power of log n above linear). It does not say sorting must cost n log n in this setting.
- The preprint is **not peer reviewed**. Its Lean check covers the division-free exponent statement, not every step. One outside audit of the Lean statement was run by AI agents, not people. Treat the result as a strong claim, not settled fact.
- Nothing here changes the claims or non-claims of this repo. Measured results stay measured results.

Author: Heywood Geblomi

## License

Licensed under the **MIT License** (see [LICENSE](LICENSE)).

Copyright (c) 2026 Heywood Geblomi.

Third-party components (pdqsort, ska_sort) retain their original licenses — see [NOTICE](NOTICE).

## Credits

- pdqsort — Orson Peters
- ska_sort — Malte Skarupke
- Geblomi probe / routing / Verge-style — project team
