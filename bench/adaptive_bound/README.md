# bench/adaptive_bound

Pre-registered gate for the claim in [`docs/ADAPTIVE_BOUND.md`](../../docs/ADAPTIVE_BOUND.md).

| Path | What |
|------|------|
| `prereg/PREREG_lowerbound.md` (+ `.sha256`, `.ots.base64`) | v1 lock: claim, bars, grid, seeds 1001 to 1030, code hashes |
| `prereg/PREREG_lowerbound_v2.md` (+ `.sha256`, `.ots.base64`) | v2 lock: same claim and bars on the merge route, seeds 2001 to 2030 |
| `prereg/code_v1/`, `prereg/code_v2/` | the pre-registered code files and the gated v2 header, byte for byte (hashes are listed in the prereg files) |
| `harness/` | generator, gate harness, timing, analysis, head-to-head (same bytes as the v2 prereg lists) |
| `results/` | gate CSVs, summaries, head-to-head tables, timing, environment |
| `reproduce.sh` | rebuilds the layout the harness expects and runs `selftest`, `gate` or `v1gate` (run it with `bash`) |

The `.ots.base64` files are OpenTimestamps proofs stored as base64 text (the push tool could not carry binary files). They were pending Bitcoin confirmation when added. To restore, upgrade and check one: `base64 -d prereg/PREREG_lowerbound_v2.md.ots.base64 > prereg/PREREG_lowerbound_v2.md.ots`, then `ots upgrade prereg/PREREG_lowerbound_v2.md.ots` and `ots verify prereg/PREREG_lowerbound_v2.md.ots` (with the prereg `.md` next to it).

Metric reminder: comparator calls (plus the radix route's `std::sort` fallback) through a counting comparator, with radix digit reads recorded separately. Controls (random, sorted, reverse, organ-pipe) are reported only and never scored against n log n.
