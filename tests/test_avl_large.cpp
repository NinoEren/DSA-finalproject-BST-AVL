// Bất biến AVL ở n = 100.000, kiểm định kỳ mỗi 1.000 thao tác và ở cuối mỗi pha.
#ifdef NDEBUG
#error "test_avl_large phai build KHONG co NDEBUG"
#endif
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <vector>
#include "../src/avl/avl.h"
#include "../src/check.h"

int main() {
    const int n = 100000;
    AVLTree t;
    std::set<int> oracle;
    std::vector<int> keys(n);
    std::iota(keys.begin(), keys.end(), 1);
    std::mt19937_64 rng(0);
    long ops = 0, checks = 0;
    auto check = [&] {
        CheckResult r = checkInvariant(t.root(), oracle.size(), true);
        if (!r) std::cerr << r.msg << '\n';
        assert(r.ok && t.size() == oracle.size());
        ++checks;
    };
    for (int pass = 0; pass < 2; ++pass) {  // pha 0: chen; pha 1: xoa het
        for (std::size_t i = keys.size(); i > 1; --i) std::swap(keys[i - 1], keys[rng() % i]);
        for (int k : keys) {
            bool got = pass == 0 ? t.insert(k) : t.erase(k);
            bool want = pass == 0 ? oracle.insert(k).second : oracle.erase(k) > 0;
            assert(got == want);
            if (++ops % 1000 == 0) check();
        }
        check();
    }
    std::cout << "test_avl_large: OK, n = " << n << ", " << ops << " thao tac, "
              << checks << " lan kiem bat bien\n";
}
