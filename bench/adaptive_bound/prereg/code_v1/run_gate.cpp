// Gate harness. Locked by PREREG_lowerbound.md. Usage: run_gate gate > results/gate.csv
//        run_gate selftest   (correctness/structure checks only; prints no cost data)
#include "../bench/metered/GeblomiSort.hpp"
#include "gen.hpp"
#include <cstdio>
#include <cstring>
#include <iostream>

namespace {
struct CountComp {
    std::uint64_t* n;
    bool operator()(std::int64_t a, std::int64_t b) const { ++*n; return a < b; }
};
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
struct Res { std::uint64_t cg, dg, cp, cs; const char* route; };

Res run_one(const lb::Instance& I) {
    auto ref = I.a;
    std::sort(ref.begin(), ref.end());
    Res r{};
    {   // route (probe cost is metered, so reset afterwards)
        r.route = route_name(geblomi::probe(I.a.begin(), I.a.end()).route);
    }
    {
        auto c = I.a;
        geb_meter::reset();
        geblomi::sort(c.begin(), c.end(), geb_meter::CountLess{});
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
}  // namespace

int main(int argc, char** argv) {
    const std::vector<std::uint64_t> NS = {1u << 10, 1u << 14, 1u << 18, 1u << 22};
    const std::vector<std::uint64_t> KS = {1, 2, 3, 4, 8, 16, 64};
    const char* CTRL[] = {"random", "sorted", "reverse", "organpipe"};
    if (argc > 1 && !std::strcmp(argv[1], "selftest")) {
        int bad = 0;
        for (auto n : {1u << 10, 1u << 14}) for (auto k : KS) for (std::uint64_t s = 900; s <= 902; ++s) {
            auto I = lb::make("krun", n, k, s);
            std::uint64_t sum = 0; for (auto r : I.runs) { sum += r; if (r < 4) ++bad; }
            if (sum != n || I.runs.size() != k) ++bad;
            std::uint64_t pos = 0;
            for (auto r : I.runs) {   // each declared run is strictly monotone
                bool asc = true, desc = true;
                for (std::uint64_t i = pos + 1; i < pos + r; ++i) { if (!(I.a[i] > I.a[i-1])) asc = false; if (!(I.a[i] < I.a[i-1])) desc = false; }
                if (!asc && !desc) ++bad;
                pos += r;
            }
            if (k == 1 && std::fabs(I.B_decl - (double)n) > 1e-6) ++bad;
            (void)run_one(I);  // aborts on verification failure; costs not printed
        }
        { // B formula: two equal runs -> log2 C(n, n/2) + n
            auto b = lb::bound_from_runs(1024, {512, 512});
            double want = lb::log2fact(1024) - 2 * lb::log2fact(512) + 1024;
            if (std::fabs(b - want) > 1e-6) ++bad;
        }
        for (auto c : CTRL) (void)run_one(lb::make(c, 1u << 10, 1, 900));
        std::printf("selftest %s (bad=%d)\n", bad ? "FAIL" : "PASS", bad);
        return bad ? 1 : 0;
    }
    std::printf("kind,n,k,seed,B_decl,B_maxrun,n_maxruns,calls_geb,digits_geb,route,calls_pdq,calls_std\n");
    for (auto n : NS) {
        for (auto k : KS) for (std::uint64_t s = 1001; s <= 1030; ++s) {
            auto I = lb::make("krun", n, k, s);
            auto r = run_one(I);
            std::printf("krun,%llu,%llu,%llu,%.3f,%.3f,%llu,%llu,%llu,%s,%llu,%llu\n", (unsigned long long)n, (unsigned long long)k,
                (unsigned long long)s, I.B_decl, I.B_maxrun, (unsigned long long)I.n_maxruns, (unsigned long long)r.cg,
                (unsigned long long)r.dg, r.route, (unsigned long long)r.cp, (unsigned long long)r.cs);
            std::fflush(stdout);
        }
        for (auto c : CTRL) for (std::uint64_t s = 1001; s <= 1030; ++s) {
            auto I = lb::make(c, n, 0, s);
            auto r = run_one(I);
            std::printf("%s,%llu,0,%llu,%.3f,%.3f,%llu,%llu,%llu,%s,%llu,%llu\n", c, (unsigned long long)n, (unsigned long long)s,
                I.B_decl, I.B_maxrun, (unsigned long long)I.n_maxruns, (unsigned long long)r.cg, (unsigned long long)r.dg, r.route,
                (unsigned long long)r.cp, (unsigned long long)r.cs);
            std::fflush(stdout);
        }
    }
    return 0;
}
