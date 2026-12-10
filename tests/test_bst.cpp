// Test BST (BST do Phước viết, Lộc kiểm chứng). Kết quả mong đợi tính tay.
#ifdef NDEBUG
#error "Test phải chạy với assert bật (không đặt NDEBUG)"
#endif

#include <cassert>
#include <cstdio>
#include <vector>
#include "bst/bst.h"
#include "gen.h"
#include "utils.h"

using Keys = std::vector<int>;

// Cây mẫu:        50
//              /      \
//            30        70
//           /  \      /  \
//         20    40  60    80
static void build(BST& t) {
    for (int k : {50, 30, 70, 20, 40, 60, 80}) {
        bool inserted = t.insert(k);   // gọi ngoài assert để không phụ thuộc NDEBUG
        assert(inserted);
    }
}

static void expectShape(const BST& t, std::size_t size, int height, unsigned long long total) {
    TreeStats s = treeStats(t.root());
    assert(t.size() == size && s.size == size);
    assert(s.height == height);
    assert(s.totalDepth == total);
}

static void testEmpty() {
    BST t;
    assert(!t.search(5));
    assert(!t.erase(5));
    assert(t.inorder().empty());
    expectShape(t, 0, 0, 0);
}

static void testInsertSearch() {
    BST t;
    build(t);
    assert((t.inorder() == Keys{20, 30, 40, 50, 60, 70, 80}));
    expectShape(t, 7, 3, 17);          // 1 + 2*2 + 4*3
    assert(t.search(40));
    assert(!t.search(45));
    assert(!t.insert(50));             // khoá trùng bị bỏ qua
    expectShape(t, 7, 3, 17);
}

static void testEraseLeaf() {
    BST t;
    build(t);
    assert(t.erase(20));
    assert((t.inorder() == Keys{30, 40, 50, 60, 70, 80}));
    expectShape(t, 6, 3, 14);
}

static void testEraseOneChild() {
    BST t;
    build(t);
    assert(t.erase(20));
    assert(t.erase(30));               // còn một con (40)
    assert((t.inorder() == Keys{40, 50, 60, 70, 80}));
    expectShape(t, 5, 3, 11);          // 1 + 2*2 + 2*3
}

static void testEraseTwoChildren() {
    BST t;
    build(t);
    assert(t.insert(65));              // con phải của 60
    assert(t.erase(50));               // gốc; successor = 60 (có con phải 65)
    assert(t.root()->key == 60);
    assert((t.inorder() == Keys{20, 30, 40, 60, 65, 70, 80}));
    expectShape(t, 7, 3, 17);
    assert(t.erase(70));               // successor 80 là con phải trực tiếp
    assert((t.inorder() == Keys{20, 30, 40, 60, 65, 80}));
    expectShape(t, 6, 3, 14);
}

static void testEraseMissingAndReuse() {
    BST t;
    build(t);
    assert(!t.erase(99));
    expectShape(t, 7, 3, 17);
    for (int k : {50, 30, 70, 20, 40, 60, 80}) {
        bool erased = t.erase(k);
        assert(erased);
    }
    expectShape(t, 0, 0, 0);
    build(t);                          // chèn lại sau khi xoá hết
    t.clear();
    expectShape(t, 0, 0, 0);
    assert(t.insert(1));
    expectShape(t, 1, 1, 1);
}

// Dữ liệu sắp xếp: cây thành chuỗi, kiểm tra không tràn stack.
static void testDegenerate() {
    const int n = 10000;
    BST t;
    for (int k : genAscending(n)) t.insert(k);
    expectShape(t, n, n, static_cast<unsigned long long>(n) * (n + 1) / 2);
    assert(t.inorder() == genAscending(n));
}

int main() {
    testEmpty();
    testInsertSearch();
    testEraseLeaf();
    testEraseOneChild();
    testEraseTwoChildren();
    testEraseMissingAndReuse();
    testDegenerate();
    std::puts("test_bst: OK");
    return 0;
}