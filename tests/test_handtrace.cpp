#include <iostream>
#include <string>
#include <vector>
#include "avl/avl.h"
#include "check.h"
#include "print.h"

#ifdef NDEBUG
#error "Test phai bat assert"
#endif

bool run(const std::string& name, const std::vector<int>& keys,
         const std::vector<int>& erases = {}) {
    AVLTree t;
    std::size_t size = 0;
    std::cout << "== " << name << '\n';
    for (int k : keys) {
        if (t.insert(k)) ++size;
        // TODO: in "insert k: " + printTree(t.root())
        // TODO: goi checkInvariant(t.root(), size), sai thi in msg va return false
    }
    // TODO: lam tuong tu cho erases (nho giam size)
    return true;
}

int main() {
    bool ok = run("A1", {10, 20, 30});
    // TODO: A3: chen 30, 10, 20
    // TODO: A5: chen 10, 20, 30, 40, 50, 25
    // TODO: A8: chen 20, 10, 30, 5, 15 roi xoa 30
    return ok ? 0 : 1;
}