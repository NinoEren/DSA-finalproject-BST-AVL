// In cây AVL sau từng bước cho các ví dụ A1, A3, A5, A8.
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>
#include "avl/avl.h"
#include "check.h"
#include "print.h"

#ifdef NDEBUG
#error "Test phai bat assert"
#endif

// In cây hiện tại rồi kiểm tra bất biến.
static bool show(const AVLTree& t, std::size_t size, const std::string& step) {
    std::cout << step << ": " << printTree(t.root()) << '\n';
    const CheckResult r = checkInvariant(t.root(), size);
    if (!r) std::cerr << "Loi o " << step << ": " << r.msg << '\n';
    return r.ok;
}

static bool run(const std::string& name, const std::vector<int>& keys,
                const std::vector<int>& erases = {}) {
    AVLTree t;
    std::size_t size = 0;
    std::cout << "== " << name << " ==\n";
    for (int k : keys) {
        if (t.insert(k)) ++size;
        if (!show(t, size, "insert " + std::to_string(k))) return false;
    }
    for (int k : erases) {
        if (t.erase(k)) --size;
        if (!show(t, size, "erase " + std::to_string(k))) return false;
    }
    return true;
}

int main() {
    bool ok = true;
    ok &= run("A1", {10, 20, 30});
    ok &= run("A3", {30, 10, 20});
    ok &= run("A5", {10, 20, 30, 40, 50, 25});
    ok &= run("A8", {20, 10, 30, 5, 15}, {30});
    return ok ? 0 : 1;
}