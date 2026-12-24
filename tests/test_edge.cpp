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

// TODO: kiem size + invariant. Luu y: checkInvariant kiem ca can bang AVL,
// nen BST phai kiem rieng (inorder tang ngat, du n phan tu).
void verify(const AVLTree& t, std::size_t n) {
}

void verify(const BST& t, std::size_t n) {
}

// TODO: cay rong, 1 phan tu, toan khoa trung
template <class Tree>
void basic() {
}

// TODO: moi hoan vi n <= 8 (std::next_permutation), chen roi xoa, verify moi buoc
template <class Tree>
void exhaustive() {
}

// TODO: day giam dan, xoa khoa khong ton tai, xoa het roi chen lai
template <class Tree>
void reinsert() {
}

int main() {
    basic<BST>();  basic<AVLTree>();
    exhaustive<BST>();  exhaustive<AVLTree>();
    reinsert<BST>();    reinsert<AVLTree>();
    std::cout << "test_edge: OK\n";
}