// k-run input generator + adaptive bound B. Locked by PREREG_lowerbound.md.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <random>
#include <string>
#include <vector>

namespace lb {

inline std::uint64_t splitmix(std::uint64_t x) {
    x += 0x9E3779B97F4A7C15ull;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ull;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBull;
    return x ^ (x >> 31);
}

struct Instance {
    std::vector<std::int64_t> a;
    std::vector<std::uint64_t> runs;  // declared run lengths (sum = n)
    double B_decl = 0;                // log2(n!/prod r_i!) + n
    double B_maxrun = 0;              // same formula on maximal strictly-monotone runs of the data
    std::uint64_t n_maxruns = 0;
};

inline double log2fact(std::uint64_t m) { return (double)(std::lgamma((long double)m + 1.0L) / std::log(2.0L)); }

inline double bound_from_runs(std::uint64_t n, const std::vector<std::uint64_t>& r) {
    long double s = std::lgamma((long double)n + 1.0L);
    for (auto x : r) s -= std::lgamma((long double)x + 1.0L);
    return (double)(s / std::log(2.0L)) + (double)n;
}

// Dirichlet(1,...,1) split of n into k runs, each at least MINRUN long.
inline std::vector<std::uint64_t> dirichlet_runs(std::uint64_t n, std::uint64_t k, std::mt19937_64& rng) {
    constexpr std::uint64_t MINRUN = 4;
    std::vector<double> e(k);
    std::uniform_real_distribution<double> u(0.0, 1.0);
    double tot = 0;
    for (auto& x : e) { x = -std::log(1.0 - u(rng)); tot += x; }
    const std::uint64_t free_ = n - MINRUN * k;
    std::vector<std::uint64_t> r(k);
    std::vector<std::pair<double, std::uint64_t>> frac(k);
    std::uint64_t used = 0;
    for (std::uint64_t i = 0; i < k; ++i) {
        double share = e[i] / tot * (double)free_;
        r[i] = (std::uint64_t)std::floor(share);
        frac[i] = {share - (double)r[i], i};
        used += r[i];
    }
    std::sort(frac.begin(), frac.end(), [](auto& x, auto& y) { return x.first > y.first || (x.first == y.first && x.second < y.second); });
    for (std::uint64_t j = 0; j < free_ - used; ++j) ++r[frac[j].second];
    for (auto& x : r) x += MINRUN;
    return r;
}

inline std::uint64_t cell_seed(std::uint64_t n, std::uint64_t k, std::uint64_t s, std::uint64_t salt) {
    return splitmix(splitmix(n * 0x100000001B3ull ^ salt) ^ splitmix(k * 1315423911ull + s * 2654435761ull));
}

inline void finish(Instance& I) {
    const auto& a = I.a;
    const std::uint64_t n = a.size();
    std::vector<std::uint64_t> mr;
    std::uint64_t i = 0;
    while (i < n) {
        if (i + 1 == n) { mr.push_back(1); break; }
        const bool up = a[i + 1] > a[i];
        std::uint64_t j = i + 1;
        while (j + 1 < n && ((a[j + 1] > a[j]) == up) && a[j + 1] != a[j]) ++j;
        mr.push_back(j - i + 1);
        i = j + 1;
    }
    I.n_maxruns = mr.size();
    I.B_maxrun = bound_from_runs(n, mr);
}

// kind: "krun" (k runs, random directions), "random", "sorted", "reverse", "organpipe"
inline Instance make(const std::string& kind, std::uint64_t n, std::uint64_t k, std::uint64_t seed) {
    std::mt19937_64 rng(cell_seed(n, k, seed, std::hash<std::string>{}(kind) & 0xFFFF));
    Instance I;
    I.a.resize(n);
    for (auto& x : I.a) x = (std::int64_t)(rng() >> 2);  // uniform in [0, 2^62)
    if (kind == "random") {
        I.runs = {n};  // not a k-run class; B reported only for reference (k=1 formula)
    } else if (kind == "sorted") {
        std::sort(I.a.begin(), I.a.end());
        I.runs = {n};
    } else if (kind == "reverse") {
        std::sort(I.a.begin(), I.a.end(), std::greater<>());
        I.runs = {n};
    } else if (kind == "organpipe") {
        std::sort(I.a.begin(), I.a.begin() + n / 2);
        std::sort(I.a.begin() + n / 2, I.a.end(), std::greater<>());
        I.runs = {n / 2, n - n / 2};
    } else {  // krun
        I.runs = dirichlet_runs(n, k, rng);
        std::uint64_t pos = 0;
        for (auto r : I.runs) {
            const bool asc = (rng() & 1) != 0;
            if (asc) std::sort(I.a.begin() + pos, I.a.begin() + pos + r);
            else std::sort(I.a.begin() + pos, I.a.begin() + pos + r, std::greater<>());
            pos += r;
        }
    }
    I.B_decl = bound_from_runs(n, I.runs);
    finish(I);
    return I;
}

}  // namespace lb
