#pragma once
#include <cstddef>
#include <cstdint>
#include <random>
#include <utility>
#include <vector>

inline std::vector<int> genAscending(int n) {
    std::vector<int> v;
    v.reserve(n);
    for (int i = 1; i <= n; ++i) v.push_back(i);
    return v;
}

inline std::vector<int> genDescending(int n) {
    std::vector<int> v;
    v.reserve(n);
    for (int i = n; i >= 1; --i) v.push_back(i);
    return v;
}

inline std::vector<int> genZigZag(int n) {
    std::vector<int> v;
    v.reserve(n);
    for (int lo = 1, hi = n; lo <= hi; ++lo, --hi) {
        v.push_back(lo);
        if (lo != hi) v.push_back(hi);
    }
    return v;
}
inline std::vector<int> genRandom(int n, std::uint64_t seed) {
    std::vector<int> v = genAscending(n);
    std::mt19937_64 rng(seed);
    for (std::size_t i = v.size(); i > 1; --i) {
        std::size_t j = static_cast<std::size_t>(rng() % i);
        std::swap(v[i - 1], v[j]);
    }
    return v;
}