// Test đối chứng (oracle): cùng một dãy thao tác ngẫu nhiên chạy trên cây và trên
// std::set; mọi kết quả bool, search, size và inorder phải giống nhau.
// std::set là "đáp án đúng" vì nó độc lập với code của nhóm.
#ifdef NDEBUG
#error "test_oracle phai build KHONG co NDEBUG (assert bat)"
#endif
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <random>
#include <set>
#include <type_traits>
#include <utility>
#include <vector>

#ifndef ORACLE_LINK_EXTERNAL
#include "../src/bst/bst.cpp"
#include "../src/check.h"
#if __has_include("../src/avl/avl.cpp")
#include "../src/avl/avl.cpp"
#define HAVE_AVL_CPP 1
#endif
#endif

#include "../src/bst/bst.h"
#include "../src/check.h"
#if __has_include("../src/avl/avl.h")
#include "../src/avl/avl.h"
#define HAVE_AVL 1
#endif

#define REQUIRE(cond, tree, seed, step)                                         \
    do {                                                                        \
        if (!(cond)) {                                                          \
            std::cerr << "FAIL [" << (tree) << "] seed=" << (seed)              \
                      << " step=" << (step) << ": " #cond "\n";                 \
            std::abort();                                                       \
        }                                                                       \
    } while (0)


// BST có inorder(); AVLTree của Lộc không có, nên nếu thiếu thì tự duyệt inorder
// (dạng lặp) từ root(). Nhờ vậy test chạy được với cả hai cây.
template <class T, class = void> struct HasInorder : std::false_type {};
template <class T>
struct HasInorder<T, std::void_t<decltype(std::declval<const T&>().inorder())>> : std::true_type {};
template <class T>
std::vector<int> inorderOf(const T& t) {
    if constexpr (HasInorder<T>::value) {
        return t.inorder();
    } else {
        std::vector<int> out;
        auto cur = t.root();
        std::vector<decltype(cur)> st;
        while (cur != nullptr || !st.empty()) {
            while (cur != nullptr) { st.push_back(cur); cur = cur->left; }
            cur = st.back(); st.pop_back();
            out.push_back(cur->key);
            cur = cur->right;
        }
        return out;
    }
}

struct Stats {
    long insTrue = 0, insDup = 0, eraseHit = 0, eraseMiss = 0, searchHit = 0, searchMiss = 0;
};

// keyRange nhỏ -> nhiều khoá trùng và xoá hụt; fullCheckEvery: bao nhiêu thao tác
// thì so toàn bộ inorder + checkInvariant một lần.
template <class Tree>
Stats runOracle(const char* name, bool requireBalanced, std::uint64_t seed,
                int ops, int keyRange, int fullCheckEvery) {
    Tree t;
    std::set<int> oracle;
    std::mt19937_64 rng(seed);
    Stats st;

    auto fullCheck = [&](int step) {
        REQUIRE(t.size() == oracle.size(), name, seed, step);
        REQUIRE(inorderOf(t) == std::vector<int>(oracle.begin(), oracle.end()),
                name, seed, step);
        CheckResult r = checkInvariant(t.root(), t.size(), requireBalanced);
        if (!r) std::cerr << "invariant: " << r.msg << "\n";
        REQUIRE(r.ok, name, seed, step);
    };

    for (int i = 1; i <= ops; ++i) {
        int key = static_cast<int>(rng() % static_cast<std::uint64_t>(keyRange));
        int op = static_cast<int>(rng() % 10);       // 50% insert, 30% erase, 20% search
        if (op < 5) {
            bool expect = oracle.insert(key).second;
            REQUIRE(t.insert(key) == expect, name, seed, i);
            (expect ? st.insTrue : st.insDup)++;
        } else if (op < 8) {
            bool expect = oracle.erase(key) > 0;
            REQUIRE(t.erase(key) == expect, name, seed, i);
            (expect ? st.eraseHit : st.eraseMiss)++;
        } else {
            bool expect = oracle.count(key) > 0;
            REQUIRE(t.search(key) == expect, name, seed, i);
            (expect ? st.searchHit : st.searchMiss)++;
        }
        REQUIRE(t.size() == oracle.size(), name, seed, i);
        if (i % fullCheckEvery == 0) fullCheck(i);
    }
    fullCheck(ops);

    // Xoá hết rồi dùng lại: cây rỗng phải hợp lệ và chèn lại được.
    for (int k : std::vector<int>(oracle.begin(), oracle.end())) {
        REQUIRE(t.erase(k), name, seed, -1);
        oracle.erase(k);
    }
    fullCheck(-1);
    REQUIRE(t.insert(1) && t.search(1) && t.size() == 1, name, seed, -2);
    return st;
}

template <class Tree>
void runAll(const char* name, bool requireBalanced) {
    Stats total;
    for (std::uint64_t seed = 0; seed < 10; ++seed) {
        // khoảng khoá nhỏ: nhiều trùng/hụt, kiểm toàn bộ sau mỗi thao tác
        Stats a = runOracle<Tree>(name, requireBalanced, seed, 20000, 100, 1);
        // khoảng khoá lớn: cây to hơn, kiểm toàn bộ mỗi 50 thao tác
        Stats b = runOracle<Tree>(name, requireBalanced, seed + 100, 20000, 5000, 50);
        total.insTrue += a.insTrue + b.insTrue;   total.insDup += a.insDup + b.insDup;
        total.eraseHit += a.eraseHit + b.eraseHit; total.eraseMiss += a.eraseMiss + b.eraseMiss;
        total.searchHit += a.searchHit + b.searchHit; total.searchMiss += a.searchMiss + b.searchMiss;
    }
    std::cout << name << ": OK (10 seed x 2 khoang khoa x 20000 thao tac)\n"
              << "  insert moi/trung : " << total.insTrue << "/" << total.insDup << "\n"
              << "  erase trung/hut  : " << total.eraseHit << "/" << total.eraseMiss << "\n"
              << "  search thay/hut  : " << total.searchHit << "/" << total.searchMiss << "\n";
}

int main() {
    runAll<BST>("BST", false);   // BST thuong: khong yeu cau can bang
#ifdef HAVE_AVL
    runAll<AVLTree>("AVL", true);    // AVL: kiem them |hL - hR| <= 1 va height luu trong node
#else
    std::cout << "AVL: bo qua (chua co src/avl.h)\n";
#endif
    return 0;
}