#include <chrono>
#include <cstddef>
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

static double msSince(std::chrono::steady_clock::time_point start) {
    auto stop = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(stop - start).count();
}

// Dùng chung cho BST và AVLTree để hai cây được đo theo cùng một cách.
template <class Tree>
void runOne(std::ostream& out, const std::string& treeName, const std::string& dist,
            int n, std::uint64_t seed, const std::vector<int>& keys) {
    Tree t;

    auto start = std::chrono::steady_clock::now();
    for (int k : keys) t.insert(k);
    double buildMs = msSince(start);

    // Giữ lại kết quả search để -O2 không lược bỏ vòng lặp.
    std::size_t found = 0;
    start = std::chrono::steady_clock::now();
    for (int k : keys) found += t.search(k);
    double searchMs = msSince(start);

    if (found != keys.size()) {
        std::cerr << "Loi: " << treeName << "/" << dist << " chi tim thay " << found << " khoa\n";
        return;
    }

    // Đặt ngoài đoạn đo để không tính vào thời gian.
    TreeStats s = treeStats(t.root());
    out << treeName << ',' << dist << ',' << n << ',' << seed << ','
        << s.height << ',' << s.avgDepth() << ','
        << buildMs << ',' << searchMs << ',' << rotations(t) << '\n';
}

int main() {
    std::ofstream out("results.csv");
    if (!out) {
        std::cerr << "Khong mo duoc results.csv\n";
        return 1;
    }
    out << "tree,dist,n,seed,height,avg_depth,build_ms,search_ms,rotations\n";

    const int n = 1000;
    // Seed cố định: lần chạy nào cũng ra cùng dữ liệu.
    const std::uint64_t seed = 0;
    const auto random = genRandom(n, seed);
    const auto sorted = genAscending(n);

    runOne<BST>(out, "BST", "random", n, seed, random);
    runOne<AVLTree>(out, "AVL", "random", n, seed, random);
    runOne<BST>(out, "BST", "sorted", n, seed, sorted);
    runOne<AVLTree>(out, "AVL", "sorted", n, seed, sorted);
}