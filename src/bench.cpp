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

#ifdef NDEBUG
static const char* const FLAGS = "-O2 -DNDEBUG";
#else
static const char* const FLAGS = "debug";
#endif

// Same measurement code for BST and AVLTree.
template <class Tree>
bool runOne(std::ostream& out, const std::string& treeName, const std::string& dist,
            int n, std::uint64_t seed, const std::vector<int>& keys,
            const std::string& commit) {
    std::cerr << treeName << ' ' << dist << " n=" << n << " seed=" << seed << '\n';
    Tree t;

    auto start = std::chrono::steady_clock::now();
    for (int k : keys) t.insert(k);
    double buildMs = msSince(start);

    // Keep the search results so -O2 cannot remove the loop.
    std::size_t found = 0;
    start = std::chrono::steady_clock::now();
    for (int k : keys) found += t.search(k);
    double searchMs = msSince(start);

    if (found != keys.size()) {
        std::cerr << "Error: " << treeName << '/' << dist << " found only " << found << " keys\n";
        return false;
    }

    // Outside the timed sections.
    TreeStats s = treeStats(t.root());
    out << treeName << ',' << dist << ',' << n << ',' << seed << ','
        << s.height << ',' << s.avgDepth() << ','
        << buildMs << ',' << searchMs << ',' << rotations(t) << ','
        << commit << ',' << FLAGS << '\n';
    out.flush();  // keep finished rows if the run is interrupted
    return true;
}

// Usage: bench [--quick] [--avl-first] [--commit <hash>]
int main(int argc, char** argv) {
    bool quick = false;
    bool avlFirst = false;
    std::string commit = "unknown";
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--quick") {
            quick = true;
        } else if (arg == "--avl-first") {
            avlFirst = true;
        } else if (arg == "--commit" && i + 1 < argc) {
            commit = argv[++i];
        } else {
            std::cerr << "Usage: bench [--quick] [--avl-first] [--commit <hash>]\n";
            return 1;
        }
    }

    const char* file = quick ? "results_quick.csv" : "results.csv";
    std::ofstream out(file);
    if (!out) {
        std::cerr << "Cannot open " << file << '\n';
        return 1;
    }
    out << "tree,dist,n,seed,height,avg_depth,build_ms,search_ms,rotations,commit,flags\n";

    const std::vector<int> sizes = quick ? std::vector<int>{1000}
                                         : std::vector<int>{1000, 10000, 100000};
    const std::uint64_t seedCount = quick ? 2 : 10;

    bool ok = true;

    // Run both trees on the same keys; avlFirst swaps the order.
    auto runPair = [&](const std::string& dist, int n, std::uint64_t seed,
                       const std::vector<int>& keys) {
        if (avlFirst) ok &= runOne<AVLTree>(out, "AVL", dist, n, seed, keys, commit);
        ok &= runOne<BST>(out, "BST", dist, n, seed, keys, commit);
        if (!avlFirst) ok &= runOne<AVLTree>(out, "AVL", dist, n, seed, keys, commit);
    };

    for (int n : sizes) {
        for (std::uint64_t seed = 0; seed < seedCount; ++seed) {
            runPair("random", n, seed, genRandom(n, seed));
        }
        // Sorted input has no randomness: one run (seed column = 0).
        // BST with n = 100000 is O(n^2) and takes a while.
        runPair("sorted", n, 0, genAscending(n));
    }
    return ok ? 0 : 1;
}