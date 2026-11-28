# Non-claims (GEB-ACE-001)

GeblomiSort is an adaptive hybrid 1-D sorter. The following are **not** claimed:

1. **Not a replacement for pdqsort / ska_sort on all inputs.**
   The charged bench shows wins, ties, and at least one loss (patterned vs ska on the authoring host). Soft losses vs pdq are reported, not hidden.

2. **Extra memory is O(1) on every route except one.** The early-exit (sorted and reverse), radix (`ska_sort`) and pdqsort routes use O(1) extra memory as implemented (their recursion stacks aside). The natural-run merge route uses one scratch buffer of min(left run, right run) elements per merge, which is up to **n/2 extra elements**, so it is **not** O(1). The largest buffer measured in the adaptive-bound gate was exactly n/2. An in-place merge such as SymMerge could restore O(1) extra memory, but it has not been built or tested here. None of this is a formal complexity theorem for every possible comparator specialization.

3. **Not photonic hardware.** The name family and any PhotonicSort companion are software branding / related research. This header is classical C++20.

4. **Not multi-dimensional.** 2-D through 11-D work is out of scope for this package.

5. **Not commercial-grade as a warranty.** That phrase is marketing tone; the locked evidence is Phase A correctness CI + Phase B charged table. Prefer measured on CI over slogan language.

6. **promote_ready = false** for any sentence of the form "beats pdq on every distribution."

7. **The adaptive-bound result is narrow.** [`docs/ADAPTIVE_BOUND.md`](./docs/ADAPTIVE_BOUND.md) reports that the merge route meets the adaptive instance bound B = log2(n!/prod r_i!) + n within 1.25x, in comparator calls, on k-run int64 input from one generator, on one machine. It is not a beat of any lower bound, not a speed claim (at k = 64 the merge route is slower than the old header and about even with pdqsort), and says nothing about random or radix input.

Lying about a cell (claiming win where the harness shows loss or no measurement) is an automatic failure of honesty.
