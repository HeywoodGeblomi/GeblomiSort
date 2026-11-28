// Secondary timing, locked by PREREG_lowerbound_v2.md.
// v2:  g++ -O2 -std=c++20 -o time_v2 harness/time_gate.cpp        (working header)
// v1:  g++ -O2 -std=c++20 -DLB_V1 -o time_v1 harness/time_gate.cpp  (original 5e8b36f header)
#ifdef LB_V1
#include "../../public/geblomi-sort/GeblomiSort.hpp"
#else
#include "../public/geblomi-sort/GeblomiSort.hpp"
#endif
#include "gen.hpp"
#include <chrono>
#include <cstdio>
namespace {
template <class F> double med7(const std::vector<std::int64_t>& src, F f) {
    std::vector<double> t;
    for (int rep = 0; rep < 7; ++rep) {
        auto c = src;
        auto t0 = std::chrono::steady_clock::now();
        f(c);
        auto t1 = std::chrono::steady_clock::now();
        if (!std::is_sorted(c.begin(), c.end())) { std::fprintf(stderr, "UNSORTED\n"); std::exit(2); }
        t.push_back(std::chrono::duration<double, std::nano>(t1 - t0).count() / (double)src.size());
    }
    std::sort(t.begin(), t.end());
    return t[3];
}
void row(const char* kind, std::uint64_t n, std::uint64_t k, const lb::Instance& I) {
    double g = med7(I.a, [](auto& c) { geblomi::sort(c.begin(), c.end()); });
    double p = med7(I.a, [](auto& c) { pdqsort(c.begin(), c.end()); });
    double s = med7(I.a, [](auto& c) { std::sort(c.begin(), c.end()); });
    std::printf("%s,%llu,%llu,%.3f,%.3f,%.3f\n", kind, (unsigned long long)n, (unsigned long long)k, g, p, s);
    std::fflush(stdout);
}
}
int main() {
    std::printf("kind,n,k,ns_per_elem_geb,ns_per_elem_pdq,ns_per_elem_std\n");
    for (auto n : {1u << 10, 1u << 14, 1u << 18, 1u << 22}) {
        for (auto k : {1, 2, 3, 4, 8, 16, 64}) row("krun", n, k, lb::make("krun", n, k, 2001));
        for (auto c : {"random", "sorted", "reverse", "organpipe"}) row(c, n, 0, lb::make(c, n, 0, 2001));
    }
}
