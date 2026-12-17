// Test bất biến AVL: >= 10^4 thao tác ngẫu nhiên xen kẽ insert/erase,
// assert(checkInvariant) sau MỖI thao tác, ghi số lần xoay lớn nhất trong một lần erase.
#ifdef NDEBUG
#error "test_avl_invariant phai build KHONG co NDEBUG (assert bat)"
#endif
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <utility>
#include <vector>

#include "../src/avl/avl.h"     // class AVLTree: insert, erase, size, root()
#include "../src/check.h"

// Bộ đếm xoay của AVLTree: insertRotations() / eraseRotations() cộng dồn từ lúc tạo
// cây, mỗi cái có total() = LL + RR + LR + RL. Quy ước của Lộc: LR/RL tính 1 ca.
inline long rotCount(const AVLTree& t, bool isInsert) {
    return static_cast<long>(isInsert ? t.insertRotations().total()
                                      : t.eraseRotations().total());
}

#define REQUIRE(cond, seed, step)                                               \
    do {                                                                        \
        if (!(cond)) {                                                          \
            std::cerr << "FAIL seed=" << (seed) << " step=" << (step)           \
                      << ": " #cond "\n";                                       \
            std::abort();                                                       \
        }                                                                       \
    } while (0)

struct Result { long maxEraseRot = 0, maxInsertRot = 0; long ops = 0; };

// Thực hiện một thao tác, đối chiếu với std::set, kiểm bất biến, ghi số xoay.
struct Runner {
    AVLTree t; std::set<int> oracle; Result res; std::uint64_t seed;
    explicit Runner(std::uint64_t s) : seed(s) {}
    void step(bool isInsert, int key) {
        long before = rotCount(t, isInsert);
        bool got = isInsert ? t.insert(key) : t.erase(key);
        long rot = rotCount(t, isInsert) - before;
        bool expect = isInsert ? oracle.insert(key).second : (oracle.erase(key) > 0);
        ++res.ops;
        REQUIRE(got == expect, seed, res.ops);
        if (isInsert) res.maxInsertRot = std::max(res.maxInsertRot, rot);
        else res.maxEraseRot = std::max(res.maxEraseRot, rot);
        CheckResult r = checkInvariant(t.root(), t.size(), true);   // sau MỖI thao tác
        if (!r) std::cerr << "invariant: " << r.msg << "\n";
        REQUIRE(r.ok, seed, res.ops);
        REQUIRE(t.size() == oracle.size(), seed, res.ops);
    }
};

// Phần A: ngẫu nhiên xen kẽ, khoảng khoá nhỏ -> nhiều trùng và xoá hụt.
Result randomMixed(std::uint64_t seed, int ops, int keyRange) {
    Runner R(seed); std::mt19937_64 rng(seed);
    for (int i = 0; i < ops; ++i)
        R.step(rng() % 100 < 55, static_cast<int>(rng() % static_cast<std::uint64_t>(keyRange)));
    return R.res;
}

// Phần B: dựng cây từ dãy tăng/giảm rồi xoá theo thứ tự ngẫu nhiên.
// Cây dựng từ dãy có thứ tự rất đầy, nên xoá dễ gây xoay ở nhiều tổ tiên.
Result buildThenEraseAll(std::uint64_t seed, int n, bool ascending) {
    Runner R(seed); std::mt19937_64 rng(seed);
    std::vector<int> keys(n); std::iota(keys.begin(), keys.end(), 1);
    if (!ascending) std::reverse(keys.begin(), keys.end());
    for (int k : keys) R.step(true, k);
    // xáo bằng Fisher-Yates tự viết (cùng seed -> cùng thứ tự trên mọi máy)
    for (std::size_t i = keys.size(); i > 1; --i)
        std::swap(keys[i - 1], keys[rng() % i]);
    for (int k : keys) R.step(false, k);
    REQUIRE(R.t.size() == 0, seed, -1);
    return R.res;
}

int main() {
    long overallErase = 0, overallInsert = 0, totalOps = 0;
    for (std::uint64_t seed = 0; seed < 10; ++seed) {
        Result a = randomMixed(seed, 20000, 64);
        Result b = randomMixed(seed + 100, 20000, 1000);
        Result c = buildThenEraseAll(seed + 200, 1000, seed % 2 == 0);
        long e = std::max({a.maxEraseRot, b.maxEraseRot, c.maxEraseRot});
        long ins = std::max({a.maxInsertRot, b.maxInsertRot, c.maxInsertRot});
        overallErase = std::max(overallErase, e);
        overallInsert = std::max(overallInsert, ins);
        totalOps += a.ops + b.ops + c.ops;
        std::cout << "seed " << seed << ": OK, max xoay/erase = " << e
                  << ", max xoay/insert = " << ins << "\n";
    }
    std::cout << "TONG: " << totalOps << " thao tac, invariant dung sau moi thao tac\n"
              << "max xoay trong mot lan erase = " << overallErase << "\n"
              << "max xoay trong mot lan insert = " << overallInsert << "\n";

    // Insert chỉ cần tối đa 1 ca xoay (đơn hoặc kép; LR/RL tính 1 ca).
    REQUIRE(overallInsert <= 1, 0, -1);
    // Tiêu chí nghiệm thu: ít nhất một lần erase phải xoay > 1 ca.
    REQUIRE(overallErase > 1, 0, -1);
    return 0;
}