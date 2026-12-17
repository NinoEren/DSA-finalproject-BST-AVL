#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "avl/avl.h"
#include "bst/bst.h"
#include "gen.h"
#include "utils.h"

static long long rotations(const BST&) { return 0; }
static long long rotations(const AVLTree& t) { return t.insertRotations().total(); }

template <class Tree>
void runOne(std::ostream& out, const std::string& treeName, const std::string& dist,
            int n, std::uint64_t seed, const std::vector<int>& keys) {
    Tree t;
    // TODO 1: đo thời gian insert toàn bộ keys -> buildMs
    // TODO 2: đo thời gian search toàn bộ keys -> searchMs
    // TODO 3: gọi treeStats(t.root())
    // TODO 4: ghi một dòng CSV vào out
}

int main() {
    std::ofstream out("results.csv");
    out << "tree,dist,n,seed,height,avg_depth,build_ms,search_ms,rotations\n";

    const int n = 1000;
    const std::uint64_t seed = 0;
    const auto random = genRandom(n, seed);
    const auto sorted = genAscending(n);

    runOne<BST>(out, "BST", "random", n, seed, random);
    runOne<AVLTree>(out, "AVL", "random", n, seed, random);
    runOne<BST>(out, "BST", "sorted", n, seed, sorted);
    runOne<AVLTree>(out, "AVL", "sorted", n, seed, sorted);
}
