#pragma once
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
