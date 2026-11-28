# GeblomiSort v2.8.0 (proposed)

**Natural-run merge route, and an honest account of how it got here.**

## What changed

- `geblomi::sort` now starts with a **full scan for natural runs**. One run means sorted (return) or reversed (reverse in place). At most 128 runs with an average length of at least 8 means the new **natural-run merge route**: powersort merge policy, galloping merge, stable. Everything else goes through the unchanged v2.7.0 pipeline.
- New `geblomi::sort_routed(begin, end, comp)` returns the route taken (`Route2`). `geblomi::sort` is unchanged for callers.
- New pre-registered gate under `bench/adaptive_bound/` with the locked prereg files, harness, results and a reproduce script. Write-up: `docs/ADAPTIVE_BOUND.md`.

## Result

- On k-run int64 input the merge route **meets** the adaptive instance bound B = log2(n!/prod r_i!) + n within 1.25x: 28 of 28 cells (criteria L and M), medians 1.05 to 1.13 x B, fresh seeds 2001 to 2030.
- The previous route failed the same gate: 10 of 28 under L and 4 of 28 under M on seeds 1001 to 1030. Cause: it reversed runs and handed everything to pdqsort, behind a sampled probe.
- This is not a beat of any lower bound.

## Honest limits

- **Extra memory.** The merge route uses up to n/2 extra elements. It is not O(1). `NON_CLAIMS.md` item 2 is reworded to say so. SymMerge is a possible in-place option and is untested.
- **Comparisons, not speed.** At k = 64 the merge route is slower than the old header (which often took radix) and about even with pdqsort; at k = 2 to 16 it is faster than both. Nothing is claimed about random or radix input.
- Locked charged-surface tables are unchanged here. The `patterned` cells moved on the authoring host and need CI O2/O3 evidence before any re-lock.
- The n=1024 routebench identity tripwire now ranks cost = comparator calls + radix digit reads (1:1) instead of comparator calls only. Its purpose is unchanged: it fails any policy that never loses on the 210-trial tape. With the old cost it would fail on the merge route (`geblomi_full` lowest in all 210); with the new cost it passes (`geblomi_full` lowest in 120 of 210, pdqsort in 86, `std::sort` in 4).
