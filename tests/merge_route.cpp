// Natural-run merge route: correctness, stability, routing and scratch-memory checks.
// g++ -O2 -std=c++20 -I public/geblomi-sort tests/merge_route.cpp -o merge_route && ./merge_route
#define GEB_TRACK_BUF 1
#include "GeblomiSort.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <random>
#include <vector>

namespace {
int failures = 0;
void check(bool ok, const char* what, long long a = 0) {
    if (!ok) { std::fprintf(stderr, "FAIL %s %lld\n", what, a); ++failures; }
}

// k runs, each ascending or descending by a coin; values drawn from [0, range).
std::vector<std::int64_t> make_runs(std::mt19937_64& rng, std::uint64_t n, std::uint64_t k, std::uint64_t range) {
    std::vector<std::int64_t> a(n);
    for (auto& x : a) x = static_cast<std::int64_t>(rng() % range);
    std::uint64_t pos = 0;
    for (std::uint64_t r = 0; r < k && pos < n; ++r) {
        const std::uint64_t len = (r + 1 == k) ? n - pos : std::min<std::uint64_t>(n - pos, rng() % (2 * n / k + 2) + 1);
        if (rng() & 1) std::sort(a.begin() + pos, a.begin() + pos + len);
        else std::sort(a.begin() + pos, a.begin() + pos + len, std::greater<>());
        pos += len;
    }
    return a;
}

struct Item { int key; int id; };
}  // namespace

int main() {
    std::mt19937_64 rng(777);

    // 1. Fuzz against std::sort, less and greater, with heavy duplicates.
    for (int round = 0; round < 3000; ++round) {
        const std::uint64_t n = rng() % 3000 + (round % 7 == 0 ? 0 : 60);
        const std::uint64_t k = rng() % 40 + 1;
        const std::uint64_t range = (round % 3 == 0) ? 5 : ((round % 3 == 1) ? 1000 : (1ull << 40));
        const auto a = make_runs(rng, n, k, range);
        auto ref = a; std::sort(ref.begin(), ref.end());
        auto c = a; geblomi::sort(c.begin(), c.end());
        check(c == ref, "less fuzz round", round);
        auto refg = a; std::sort(refg.begin(), refg.end(), std::greater<>());
        auto cg = a; geblomi::sort(cg.begin(), cg.end(), std::greater<>());
        check(cg == refg, "greater fuzz round", round);
    }

    // 2. Stability on merge-route input (non-decreasing runs, many equal keys).
    int merged = 0;
    for (int round = 0; round < 400; ++round) {
        const std::uint64_t n = 200 + rng() % 4000, k = 2 + rng() % 20;
        std::vector<Item> a(n);
        std::uint64_t pos = 0;
        for (std::uint64_t r = 0; r < k; ++r) {
            const std::uint64_t len = (r + 1 == k) ? n - pos : std::min<std::uint64_t>(n - pos, n / k);
            std::vector<int> keys(len);
            for (auto& x : keys) x = static_cast<int>(rng() % 50);
            std::sort(keys.begin(), keys.end());
            for (std::uint64_t t = 0; t < len; ++t) a[pos + t] = Item{keys[t], static_cast<int>(pos + t)};
            pos += len;
        }
        auto cmp = [](const Item& x, const Item& y) { return x.key < y.key; };
        auto ref = a; std::stable_sort(ref.begin(), ref.end(), cmp);
        auto c = a;
        const auto rt = geblomi::sort_routed(c.begin(), c.end(), cmp);
        if (rt == geblomi::Route2::Merge) {
            ++merged;
            bool same = true;
            for (std::uint64_t t = 0; t < n; ++t) if (c[t].key != ref[t].key || c[t].id != ref[t].id) { same = false; break; }
            check(same, "stability round", round);
        }
    }
    check(merged > 300, "most stability cases took the merge route", merged);

    // 3. Routing on k-run int64 input: full scan, so the route is stable across seeds.
    for (std::uint64_t n : {1u << 10, 1u << 14, 1u << 18}) {
        for (std::uint64_t k : {2u, 3u, 8u, 64u}) {
            for (std::uint64_t seed = 1; seed <= 5; ++seed) {
                std::mt19937_64 r(seed * 1000003u + n + k);
                std::vector<std::int64_t> a(n);
                for (auto& x : a) x = static_cast<std::int64_t>(r() >> 2);
                std::uint64_t pos = 0;
                for (std::uint64_t i = 0; i < k; ++i) {
                    const std::uint64_t len = (i + 1 == k) ? n - pos : n / k;
                    if (r() & 1) std::sort(a.begin() + pos, a.begin() + pos + len);
                    else std::sort(a.begin() + pos, a.begin() + pos + len, std::greater<>());
                    pos += len;
                }
                auto c = a;
                geblomi::g_merge_buf_peak = 0;
                const auto rt = geblomi::sort_routed(c.begin(), c.end());
                check(std::is_sorted(c.begin(), c.end()), "sorted k-run", static_cast<long long>(k));
                check(rt == geblomi::Route2::Merge, "k-run routes to merge", static_cast<long long>(k));
                check(geblomi::g_merge_buf_peak <= n / 2, "scratch buffer at most n/2", static_cast<long long>(n));
            }
        }
    }

    // 4. Single run, tiny inputs, all equal.
    for (std::uint64_t n : {0u, 1u, 2u, 3u, 63u, 64u, 65u, 1000u}) {
        std::vector<std::int64_t> up(n), down(n), eq(n, 7);
        for (std::uint64_t i = 0; i < n; ++i) { up[i] = static_cast<std::int64_t>(i); down[i] = static_cast<std::int64_t>(n - i); }
        geblomi::sort(up.begin(), up.end()); geblomi::sort(down.begin(), down.end()); geblomi::sort(eq.begin(), eq.end());
        check(std::is_sorted(up.begin(), up.end()) && std::is_sorted(down.begin(), down.end()) && std::is_sorted(eq.begin(), eq.end()),
              "tiny and single-run cases", static_cast<long long>(n));
    }

    std::printf("merge_route %s\n", failures ? "FAIL" : "OK");
    return failures ? 1 : 0;
}
