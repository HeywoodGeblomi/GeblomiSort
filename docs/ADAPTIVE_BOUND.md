# Adaptive comparison bound: a prereg'd gate

I wanted to know one thing about GeblomiSort that I could say without hedging: when the input is a handful of already-ordered runs, does the sorter spend about as many comparisons as the information in that input requires? I wrote the test down before running it, ran it, and the first answer was no. This page tells that story in order: the claim, the failure, why it failed, the fix, and the second result.

## The claim

On int64 input made of k natural runs (each run ascending or descending), `geblomi::sort` with the default `std::less` ordering **meets** the adaptive instance bound

```
B = log2( n! / (r_1! * r_2! * ... * r_k!) ) + n
```

within a factor of 1.25, counting comparator calls. Here r_i are the run lengths. The log term is the information in how runs of those lengths can be interleaved, counted in comparisons: a comparison sort cannot do better than that when the values are interleaved at random. The extra n is the cost of reading the input once to find the runs.

This is **not** a beat of any lower bound. Sorting n general keys with comparisons needs about n log2 n of them, and nothing here changes that. The claim is the narrower, checkable one: on inputs with few runs, the sorter reaches the bound those inputs allow, up to a small constant factor.

## How it was tested

- Grid: n in {2^10, 2^14, 2^18, 2^22}, k in {1, 2, 3, 4, 8, 16, 64}. That is 28 cells with 30 seeds each.
- Input: iid uniform int64 values, run lengths from a Dirichlet(1,...,1) split (at least 4 long), each run ascending or descending by a fair coin.
- Metric: comparator calls through a counting comparator that the bench-only metered header routes like `std::less<>`. Radix digit reads are recorded separately. Every output is checked against `std::sort`.
- Per seed the ratio is calls / B. A cell's statistic is the median of that ratio over 30 seeds, with a 10,000-resample bootstrap 95% interval.
- **Criterion L** (the claim as written): median ratio at most 1.25 and the interval's upper end below 1.25.
- **Criterion M** (comparison-model qualified): L, and the cell also has zero radix digit reads. I added M because a cell that is sorted by radix passes L without comparing anything, and that would be a hollow pass.
- No rescue rule: the bars were written before the run and were not changed afterwards.

Everything is under [`bench/adaptive_bound/`](../bench/adaptive_bound/). The locked pre-registrations are in [`bench/adaptive_bound/prereg/`](../bench/adaptive_bound/prereg/).

## First result: the original route failed

The original header (commit `5e8b36f`), pre-registered as v1 and run on seeds 1001 to 1030:

- Criterion L: **10 of 28** cells passed. Criterion M: **4 of 28** passed.
- Only k = 1 (one run: sorted or reversed) met the bound.
- At n = 2^10, k = 2 to 8 took about 4 to 9 times B in comparisons.
- Re-running the same header on the fresh seeds 2001 to 2030 (the inputs used for the fix below) gave **11 of 28** under L and **4 of 28** under M, so the failure is not seed luck.
- My own prediction, written beforehand, said k = 2 would pass. It did not.

## Diagnosis

Two things, both visible in the source.

1. **The "Verge-style" patterned route never merged.** `verge_style_patterned` finds the runs, reverses the descending ones, and then calls pdqsort on the whole array. pdqsort is a fine general sorter, but it does not use the run structure, so on two runs it cost about as much as on random data (7 to 15 times B for pdqsort alone at k = 2).
2. **The route was picked from a sample.** For n above 4096 the probe looked at every (n/64)th pair, so the same kind of input went to the patterned route on some seeds and to the radix route on others. The radix route does not compare, so those cells looked fine on comparator calls and were not comparison-model results at all. That is why criterion M exists.

## The fix

The fix replaces the first stage of `geblomi::sort`. It is the only behaviour change, and the old pipeline is still there as the fallback.

1. **Full-scan run detection.** Every adjacent pair is compared once. Strictly descending runs and non-descending runs are found. Scanning stops as soon as more than 128 runs have been seen. No sampling.
2. **One run.** Already sorted: return. Strictly descending: reverse in place and return. Cost: n - 1 comparisons.
3. **Merge route.** If there are at most 128 runs and the average run is at least 8 long: reverse descending runs in place, then merge the runs with the **powersort** merge policy (Munro and Wild) using a **galloping merge** (timsort-style `merge_lo` and `merge_hi`, with exponential search to skip elements already in place).
4. **Everything else** (more than 128 runs, runs shorter than 8 on average, n below 64) goes through the unchanged v1 pipeline: the sampled probe, then pdqsort or ska_sort.

The merge is stable. A stability test on merge-route input, a 3,000-round fuzz against `std::sort` (duplicates, mixed runs, `std::less` and `std::greater`), and an AddressSanitizer and UBSan run all pass; see `tests/merge_route.cpp`.

## Second result: the fix meets the bound

Pre-registered as v2 and run once on fresh seeds 2001 to 2030, with nothing tuned during the run:

- Criterion L: **28 of 28** cells pass. Criterion M: **28 of 28** pass.
- Medians run from **1.05 to 1.13 times B**. The worst interval upper end is 1.19, against the 1.25 bar.
- Every k >= 2 cell took the merge route in all 30 seeds, with zero radix digit reads.
- Organ-pipe input, which was 8.5 to 17 times its bound before at three of the four sizes (the fourth went to radix), now sits at about 1.0 times.

| n | k | median calls | median B | v2 calls/B [95% CI] | old header calls/B (same inputs) | v2 route |
|--:|--:|--:|--:|--:|--:|:--|
| 2^10 | 1 | 1,023 | 1,024 | 0.999 [0.999, 0.999] | 1.248 | reverse:14, sorted:16 |
| 2^10 | 2 | 2,076 | 1,911 | 1.092 [1.043, 1.144] | 8.402 | merge (30 of 30) |
| 2^10 | 3 | 2,554 | 2,272 | 1.106 [1.086, 1.191] | 6.975 | merge (30 of 30) |
| 2^10 | 4 | 2,971 | 2,644 | 1.093 [1.069, 1.155] | 5.902 | merge (30 of 30) |
| 2^10 | 8 | 3,940 | 3,606 | 1.087 [1.076, 1.093] | 4.347 | merge (30 of 30) |
| 2^10 | 16 | 5,095 | 4,579 | 1.103 [1.099, 1.112] | 3.338 | merge (30 of 30) |
| 2^10 | 64 | 7,457 | 6,621 | 1.128 [1.125, 1.131] | 1.026 | merge (30 of 30) |
| 2^14 | 1 | 16,383 | 16,384 | 1.000 [1.000, 1.000] | 1.016 | reverse:19, sorted:11 |
| 2^14 | 2 | 32,945 | 28,815 | 1.126 [1.077, 1.184] | 1.018 | merge (30 of 30) |
| 2^14 | 3 | 40,400 | 36,978 | 1.094 [1.062, 1.131] | 0.470 | merge (30 of 30) |
| 2^14 | 4 | 47,027 | 41,962 | 1.085 [1.061, 1.112] | 0.337 | merge (30 of 30) |
| 2^14 | 8 | 60,552 | 55,462 | 1.090 [1.074, 1.103] | 0.222 | merge (30 of 30) |
| 2^14 | 16 | 78,542 | 73,343 | 1.063 [1.059, 1.072] | 0.153 | merge (30 of 30) |
| 2^14 | 64 | 110,939 | 104,730 | 1.058 [1.053, 1.060] | 0.103 | merge (30 of 30) |
| 2^18 | 1 | 262,143 | 262,144 | 1.000 [1.000, 1.000] | 1.001 | reverse:11, sorted:19 |
| 2^18 | 2 | 528,396 | 483,816 | 1.092 [1.035, 1.141] | 2.875 | merge (30 of 30) |
| 2^18 | 3 | 643,410 | 597,311 | 1.068 [1.037, 1.108] | 5.810 | merge (30 of 30) |
| 2^18 | 4 | 750,734 | 672,842 | 1.107 [1.081, 1.143] | 1.936 | merge (30 of 30) |
| 2^18 | 8 | 986,506 | 887,667 | 1.091 [1.067, 1.109] | 1.444 | merge (30 of 30) |
| 2^18 | 16 | 1,235,426 | 1,160,871 | 1.062 [1.055, 1.068] | 1.117 | merge (30 of 30) |
| 2^18 | 64 | 1,761,250 | 1,683,172 | 1.047 [1.042, 1.054] | 3.500 | merge (30 of 30) |
| 2^22 | 1 | 4,194,303 | 4,194,304 | 1.000 [1.000, 1.000] | 1.000 | reverse:13, sorted:17 |
| 2^22 | 2 | 8,440,577 | 7,628,144 | 1.091 [1.062, 1.162] | 0.600 | merge (30 of 30) |
| 2^22 | 3 | 10,196,830 | 9,237,838 | 1.093 [1.072, 1.108] | 0.644 | merge (30 of 30) |
| 2^22 | 4 | 12,456,614 | 11,410,951 | 1.076 [1.047, 1.105] | 0.366 | merge (30 of 30) |
| 2^22 | 8 | 15,934,193 | 14,800,599 | 1.065 [1.060, 1.105] | 0.237 | merge (30 of 30) |
| 2^22 | 16 | 19,739,119 | 18,475,054 | 1.069 [1.060, 1.076] | 0.164 | merge (30 of 30) |
| 2^22 | 64 | 28,147,648 | 26,900,009 | 1.047 [1.046, 1.049] | 0.100 | merge (30 of 30) |

In the old-header column, values below 1 are cells where the old header took the radix route and was not comparing at all (for example 2^14, k = 64 at 0.103). They are not good results, they are cells outside the comparison model. Individual skewed draws in the new column can be above 1.25 (development runs saw one near 1.4 at k = 2 and 3). The medians and intervals are what the bars score, and they pass.

## What this does not show

- **Memory.** The merge route is **not O(1) extra memory.** It uses a scratch buffer of min(left run, right run) elements for each merge. The largest buffer measured in the gate was exactly n/2 elements. An in-place merge such as SymMerge would bring the extra memory back to O(1), probably at the cost of more moves and some comparisons. That variant has not been built or tested.
- **Comparisons, not speed.** The claim counts comparator calls. Timing is a side note and it is mixed (single instance per cell, median of 7, ns per element, one pinned core):

| n | k | old header | merge route (new) | pdqsort |
|--:|--:|--:|--:|--:|
| 2^18 | 1 | 0.323 | 0.277 | 0.567 |
| 2^18 | 2 | 15.746 | 4.542 | 20.047 |
| 2^18 | 3 | 21.629 | 5.351 | 20.108 |
| 2^18 | 4 | 20.175 | 5.265 | 20.091 |
| 2^18 | 8 | 22.298 | 9.800 | 20.792 |
| 2^18 | 16 | 25.380 | 17.487 | 21.466 |
| 2^18 | 64 | 22.055 | 25.469 | 23.768 |
| 2^22 | 1 | 0.343 | 0.319 | 0.649 |
| 2^22 | 2 | 20.373 | 4.077 | 24.233 |
| 2^22 | 3 | 21.153 | 4.886 | 22.694 |
| 2^22 | 4 | 20.644 | 5.076 | 23.754 |
| 2^22 | 8 | 26.268 | 11.821 | 24.828 |
| 2^22 | 16 | 19.710 | 14.652 | 23.659 |
| 2^22 | 64 | 19.605 | 24.015 | 24.007 |

  The merge route is much faster than the old header for k = 2 to 4, and faster than both the old header and pdqsort at k = 8 and 16 for these sizes. At **k = 64 it is slower**: about 24 to 25 ns per element at n = 2^18 and 2^22 against 19.6 to 22.1 for the old header (which often used radix there), and about even with pdqsort. The same pattern shows at n = 2^10 (15.6 against 7.1). Meeting the comparison bound does not make it the fastest choice at k = 64. These are single-instance timings, so treat the small gaps as noise.
- **Nothing about random or radix input.** Random int64 input still goes to ska_sort. Comparator calls on that route are not scored against n log n, and the controls in the results folder are reported only.
- **One input family.** iid uniform int64 values and Dirichlet run lengths. Other key types, other value distributions, and runs that are not interleaved at random are untested.
- **One machine.** An 8-vCPU Xeon KVM guest, g++ 14.2, `-O2`.

## Things this change moves

- The N=1e6 charged-bench cells for `patterned` changed on the authoring host (one `-O2` run, 3 trials, not the CI O2/O3 agreement the locked table requires). int: `patterned` vs pdq went from tie to win and vs ska from loss to win. int64: `patterned` moved from ties to wins against both. I have **not** edited the locked tables in `docs/FIELD_LEVEL_CLAIM.md` or the README. Re-locking those cells is a separate step that needs the CI evidence.
- **The n=1024 routebench identity tripwire's cost changed, its purpose did not.** The tripwire still fails any policy that never loses on the 210-trial tape. What changed is the cost it ranks by: comparator calls **plus radix digit reads, weighted 1:1** (pdqsort and `std::sort` read no digits). The 1:1 weight is the simplest defensible choice and was fixed before the table was re-run. The reason for the change is concrete: with the merge route and the old comparator-only cost, `geblomi_full` had the fewest comparator calls in all 210 trials and the tripwire failed, and that ranking left radix digit reads out entirely, so radix trials looked free. With digit reads counted the tripwire **passes**: `geblomi_full` has the lowest cost in 120 of 210 trials (random, sorted, reverse and organ-pipe, 30 each), pdqsort in 86 (two-value, biased-walk, and most of noisy-ramp), and `std::sort` in 4. The old header (`5e8b36f`) also passes under the new cost (`geblomi_full` lowest in 90 of 210). As a sensitivity check, run after the fact and not used to pick the weight: the tripwire fails only if digit reads are weighted 0, and passes at weights 0.5, 1, 2 and 4. A pass here says no policy is free of loss on this tape. It does not say GeblomiSort wins in general.
- The numbers in the README table titled "Bench (descriptive, n=1024, 210 trials)" and in `bench/SMOKE.md` and `bench/GOLDEN.sha256` were measured on `5e8b36f`, with `win_rate` ranking comparator calls only, and are left as they were. They do not describe the merge route or the new cost. The optional GOLDEN hash check in CI will print a mismatch (it never fails the job).

## Pre-registrations and timestamps

| | sha256 of the locked file | seeds | what it locked |
|--|--|--|--|
| v1 | `79600355f2cc7278920e8d5676ae3cdc6827d602ef3c2d2398af1453c013f9b9` | 1001 to 1030 | the claim, bars and grid, tested on the original header |
| v2 | `ec50ed8f3fb4b6f2ba68067e963471dffb292eaf0872e06c78060d8802dc54d4` | 2001 to 2030 | the same claim and bars, tested on the merge route |

Both files list the sha256 of every code file used, and the pre-registered code is kept byte for byte in `bench/adaptive_bound/prereg/`. Git commit times were recorded before each gate run (v1 at 10:37 and v2 at 11:43, US Eastern, 28 November 2026), and each file was also stamped with OpenTimestamps. The two proofs are stored as `PREREG_lowerbound.md.ots.base64` and `PREREG_lowerbound_v2.md.ots.base64` (the tool that pushed this change cannot carry binary files); `base64 -d X.ots.base64 > X.ots` restores the original `.ots`. Both stamps are **pending Bitcoin confirmation** at the time of writing. A pending stamp is not yet proof. Once the calendar commits it into a Bitcoin block, anyone can run `ots upgrade` on the `.ots` file and then `ots verify`, and that is the stronger timestamp.

One honest note: the header in this repository differs from the header that was gated (`prereg/code_v2/GeblomiSort.gated-v2.hpp`) only in comments (the memory wording and a pointer to this page). I re-ran the v2 gate on this repository's header and the result file is byte for byte identical.

## Reproduce

```bash
bash bench/adaptive_bound/reproduce.sh selftest   # correctness fuzz, seconds
bash bench/adaptive_bound/reproduce.sh gate       # the v2 gate, about 5 minutes
bash bench/adaptive_bound/reproduce.sh v1gate     # the original header on the v1 seeds
```

The script rebuilds the folder layout the pre-registered harness expects, takes the original header from git history (`5e8b36f`), and writes CSV and a summary under `bench/adaptive_bound/out/`.
