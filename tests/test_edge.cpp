#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>
#include "avl/avl.h"
#include "bst/bst.h"
#include "check.h"

#ifdef NDEBUG
#error "Test phai bat assert"
#endif

// checkInvariant kiem ca can bang AVL nen BST phai kiem rieng.
void verify(const AVLTree& t, std::size_t n) {
    assert(t.size() == n);
    assert(checkInvariant(t.root(), n).ok);
}

void verify(const BST& t, std::size_t n) {
    assert(t.size() == n);
    const std::vector<int> v = t.inorder();
    assert(v.size() == n);
    for (std::size_t i = 1; i < v.size(); ++i) assert(v[i - 1] < v[i]);
}

template <class Tree>
void basic() {
    Tree t;
    verify(t, 0);
    assert(!t.search(1) && !t.erase(1));
    assert(t.insert(1));
    for (int i = 0; i < 100; ++i) assert(!t.insert(1));
    verify(t, 1);
}

template <class Tree>
void exhaustive() {
    for (int n = 1; n <= 8; ++n) {
        std::vector<int> p(n);
        std::iota(p.begin(), p.end(), 1);
        do {
            Tree t;
            std::size_t size = 0;
            for (int k : p) { assert(t.insert(k)); verify(t, ++size); }
            for (int k : p) { assert(t.erase(k)); verify(t, --size); }
        } while (std::next_permutation(p.begin(), p.end()));
    }
}

// Day giam dan, xoa khoa khong ton tai, xoa het roi chen lai
template <class Tree>
void reinsert() {
    Tree t;
    std::size_t size = 0;
    for (int k = 100; k >= 1; --k) { assert(t.insert(k)); verify(t, ++size); }
    assert(!t.erase(999));
    verify(t, size);
    for (int k = 1; k <= 100; ++k) { assert(t.erase(k)); verify(t, --size); }
    assert(t.insert(2) && t.insert(1));
    verify(t, 2);
    assert(t.search(1) && t.search(2) && !t.search(100));
}

int main() {
    basic<BST>();  basic<AVLTree>();
    exhaustive<BST>();  exhaustive<AVLTree>();
    reinsert<BST>();    reinsert<AVLTree>();
    std::cout << "test_edge: OK\n";
}