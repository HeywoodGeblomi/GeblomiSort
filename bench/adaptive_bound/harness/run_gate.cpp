// v2 gate harness. Locked by PREREG_lowerbound_v2.md.
//   run_gate gate [S0 S1]   -> CSV on stdout (default seeds 2001..2030)
//   run_gate selftest       -> correctness/stability fuzz only, prints no cost data
//   run_gate devcost        -> development cost check on seeds 3001-3003 (disclosed in prereg)
// Build v2:  g++ -O2 -std=c++20 -o run_gate_v2 harness/run_gate.cpp
// Build v1:  g++ -O2 -std=c++20 -DLB_V1 -o run_gate_v1 harness/run_gate.cpp   (original header 5e8b36f, unchanged)
#ifdef LB_V1
#include "../../bench/metered/GeblomiSort.hpp"
#else
#define GEB_TRACK_BUF 1
#include "../bench/metered/GeblomiSort.hpp"
#endif
#include "gen.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>

namespace {
struct CountComp {
    std::uint64_t* n;
    bool operator()(std::int64_t a, std::int64_t b) const { ++*n; return a < b; }
};
#ifdef LB_V1
const char* route_name(geblomi::Route r) {
    switch (r) {
    case geblomi::Route::Small: return "small";
    case geblomi::Route::Sorted: return "sorted";
    case geblomi::Route::Reverse: return "reverse";
    case geblomi::Route::Patterned: return "patterned";
    case geblomi::Route::Random: return "random";
    }
    return "unknown";
}
#else
const char* route_name(geblomi::Route2 r) {
    switch (r) {
    case geblomi::Route2::Small: return "small";
    case geblomi::Route2::Sorted: return "sorted";
    case geblomi::Route2::Reverse: return "reverse";
    case geblomi::Route2::Merge: return "merge";
    case geblomi::Route2::Patterned: return "patterned";
    case geblomi::Route2::Random: return "random";
    }
    return "unknown";
}
#endif
struct Res { std::uint64_t cg, dg, cp, cs, buf; const char* route; };

Res run_one(const lb::Instance& I) {
    auto ref = I.a;
    std::sort(ref.begin(), ref.end());
    Res r{};
    {
        auto c = I.a;
        geb_meter::reset();
#ifdef LB_V1
        r.route = route_name(geblomi::probe(I.a.begin(), I.a.end()).route);
        geb_meter::reset();
        geblomi::sort(c.begin(), c.end(), geb_meter::CountLess{});
        r.buf = 0;
#else
        geblomi::g_merge_buf_peak = 0;
        r.route = route_name(geblomi::sort_routed(c.begin(), c.end(), geb_meter::CountLess{}));
        r.buf = geblomi::g_merge_buf_peak;
#endif
        r.cg = geb_meter::cmp; r.dg = geb_meter::digit;
        if (c != ref) { std::fprintf(stderr, "VERIFY FAIL geblomi\n"); std::exit(2); }
    }
    {
        auto c = I.a; std::uint64_t n = 0;
        pdqsort(c.begin(), c.end(), CountComp{&n});
        r.cp = n;
        if (c != ref) { std::fprintf(stderr, "VERIFY FAIL pdq\n"); std::exit(2); }
    }
    {
        auto c = I.a; std::uint64_t n = 0;
        std::sort(c.begin(), c.end(), CountComp{&n});
        r.cs = n;
        if (c != ref) { std::fprintf(stderr, "VERIFY FAIL std\n"); std::exit(2); }
    }
    return r;
}

void emit(const char* kind, const lb::Instance& I, std::uint64_t n, std::uint64_t k, std::uint64_t s, const Res& r) {
    std::printf("%s,%llu,%llu,%llu,%.3f,%.3f,%llu,%llu,%llu,%s,%llu,%llu,%llu\n", kind, (unsigned long long)n, (unsigned long long)k,
        (unsigned long long)s, I.B_decl, I.B_maxrun, (unsigned long long)I.n_maxruns, (unsigned long long)r.cg,
        (unsigned long long)r.dg, r.route, (unsigned long long)r.cp, (unsigned long long)r.cs, (unsigned long long)r.buf);
    std::fflush(stdout);
}

#ifndef LB_V1
struct Item { int key; int id; };
int selftest_fuzz() {
    int bad = 0;
    std::mt19937_64 rng(777);
    // 1. int64 fuzz: many sizes, run structures, heavy duplicates, descending/ascending mixes, std::less and std::greater
    for (int round = 0; round < 3000; ++round) {
        std::uint64_t n = rng() % 3000 + (round % 7 == 0 ? 0 : 60);
        std::uint64_t k = rng() % 40 + 1;
        std::uint64_t range = (round % 3 == 0) ? 5 : ((round % 3 == 1) ? 1000 : (1ull << 40));
        std::vector<std::int64_t> a(n);
        for (auto& x : a) x = (std::int64_t)(rng() % range);
        std::uint64_t pos = 0;
        for (std::uint64_t r = 0; r < k && pos < n; ++r) {
            std::uint64_t len = (r + 1 == k) ? n - pos : std::min<std::uint64_t>(n - pos, rng() % (2 * n / k + 2) + 1);
            if (rng() & 1) std::sort(a.begin() + pos, a.begin() + pos + len);
            else std::sort(a.begin() + pos, a.begin() + pos + len, std::greater<>());
            pos += len;
        }
        auto ref = a; std::sort(ref.begin(), ref.end());
        auto c = a; geblomi::sort(c.begin(), c.end());
        if (c != ref) { ++bad; std::fprintf(stderr, "int fuzz fail round %d n=%llu\n", round, (unsigned long long)n); }
        auto refg = a; std::sort(refg.begin(), refg.end(), std::greater<>());
        auto cg = a; geblomi::sort(cg.begin(), cg.end(), std::greater<>());
        if (cg != refg) { ++bad; std::fprintf(stderr, "greater fuzz fail round %d\n", round); }
    }
    // 2. stability on merge-route input: non-decreasing runs with many duplicate keys (struct comparator on key only)
    for (int round = 0; round < 400; ++round) {
        std::uint64_t n = 200 + rng() % 4000, k = 2 + rng() % 20;
        std::vector<Item> a(n);
        std::uint64_t pos = 0;
        for (std::uint64_t r = 0; r < k; ++r) {
            std::uint64_t len = (r + 1 == k) ? n - pos : std::min<std::uint64_t>(n - pos, n / k);
            std::vector<int> keys(len);
            for (auto& x : keys) x = (int)(rng() % 50);
            std::sort(keys.begin(), keys.end());
            for (std::uint64_t t = 0; t < len; ++t) a[pos + t] = Item{keys[t], (int)(pos + t)};
            pos += len;
        }
        auto cmp = [](const Item& x, const Item& y) { return x.key < y.key; };
        auto ref = a; std::stable_sort(ref.begin(), ref.end(), cmp);
        auto c = a; auto rt = geblomi::sort_routed(c.begin(), c.end(), cmp);
        bool same = true;
        for (std::uint64_t t = 0; t < n; ++t) if (c[t].key != ref[t].key || c[t].id != ref[t].id) { same = false; break; }
        if (rt == geblomi::Route2::Merge && !same) { ++bad; std::fprintf(stderr, "stability fail round %d\n", round); }
        if (rt != geblomi::Route2::Merge && rt != geblomi::Route2::Sorted) { /* routed elsewhere: stability not claimed */ }
    }
    return bad;
}
#endif
}  // namespace

int main(int argc, char** argv) {
    const std::vector<std::uint64_t> NS = {1u << 10, 1u << 14, 1u << 18, 1u << 22};
    const std::vector<std::uint64_t> KS = {1, 2, 3, 4, 8, 16, 64};
    const char* CTRL[] = {"random", "sorted", "reverse", "organpipe"};
    if (argc > 1 && !std::strcmp(argv[1], "selftest")) {
        int bad = 0;
        for (auto n : {1u << 10, 1u << 14}) for (auto k : KS) for (std::uint64_t s = 900; s <= 902; ++s) {
            auto I = lb::make("krun", n, k, s);
            (void)run_one(I);  // aborts on verification failure; costs not printed
        }
        for (auto c : CTRL) (void)run_one(lb::make(c, 1u << 10, 1, 900));
#ifndef LB_V1
        bad += selftest_fuzz();
#endif
        std::printf("selftest %s (bad=%d)\n", bad ? "FAIL" : "PASS", bad);
        return bad ? 1 : 0;
    }
    if (argc > 1 && !std::strcmp(argv[1], "devcost")) {
        std::printf("kind,n,k,seed,B_decl,B_maxrun,n_maxruns,calls_geb,digits_geb,route,calls_pdq,calls_std,buf_peak\n");
        for (auto n : {1u << 10, 1u << 14, 1u << 18}) for (auto k : KS) for (std::uint64_t s = 3001; s <= 3003; ++s) {
            auto I = lb::make("krun", n, k, s); emit("krun", I, n, k, s, run_one(I));
        }
        return 0;
    }
    std::uint64_t S0 = 2001, S1 = 2030;
    if (argc > 3) { S0 = std::strtoull(argv[2], nullptr, 10); S1 = std::strtoull(argv[3], nullptr, 10); }
    std::printf("kind,n,k,seed,B_decl,B_maxrun,n_maxruns,calls_geb,digits_geb,route,calls_pdq,calls_std,buf_peak\n");
    for (auto n : NS) {
        for (auto k : KS) for (std::uint64_t s = S0; s <= S1; ++s) {
            auto I = lb::make("krun", n, k, s); emit("krun", I, n, k, s, run_one(I));
        }
        for (auto c : CTRL) for (std::uint64_t s = S0; s <= S1; ++s) {
            auto I = lb::make(c, n, 0, s); emit(c, I, n, 0, s, run_one(I));
        }
    }
    return 0;
}
