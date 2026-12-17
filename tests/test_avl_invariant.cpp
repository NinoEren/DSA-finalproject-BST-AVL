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
#include <type_traits>
#include <utility>
#include <vector>

#include "../src/avl/avl.h"     // class AVL: insert, erase, size, root()
#include "../src/check.h"

// ---- ĐỔI CHO KHỚP avl.h NẾU CẦN -------------------------------------------------
// Cần một hàm trả TỔNG số lần xoay đã thực hiện từ lúc tạo cây (cộng dồn).
// Mặc định: AVL có phương thức rotations(). Nếu bộ đếm của Lộc tên khác (hoặc tách
// LL/RR/LR/RL), sửa rotCount() thành tổng của chúng.
template <class T, class = void> struct HasRot : std::false_type {};
template <class T>
struct HasRot<T, std::void_t<decltype(std::declval<const T&>().rotations())>> : std::true_type {};
template <class T> long rotCount(const T& t) {
    if constexpr (HasRot<T>::value) return static_cast<long>(t.rotations());
    else return 0;
}
// ---------------------------------------------------------------------------------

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
    AVL t; std::set<int> oracle; Result res; std::uint64_t seed;
    explicit Runner(std::uint64_t s) : seed(s) {}
    void step(bool isInsert, int key) {
        long before = rotCount(t);
        bool got = isInsert ? t.insert(key) : t.erase(key);
        long rot = rotCount(t) - before;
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

    if constexpr (HasRot<AVL>::value) {
        // Insert chỉ cần 1 lần xoay đơn hoặc kép: <= 2 nếu mỗi xoay đơn tính 1.
        REQUIRE(overallInsert <= 2, 0, -1);
        // Tiêu chí nghiệm thu: ít nhất một lần erase phải xoay > 1 lần.
        REQUIRE(overallErase > 1, 0, -1);
    } else {
        std::cout << "CANH BAO: AVL chua co bo dem xoay (rotations()); "
                     "sua rotCount() cho khop avl.h de do tieu chi 'max xoay/erase > 1'.\n";
    }
    return 0;
}