// Test treeStats trên cây dựng tay. Kết quả mong đợi TÍNH TAY, không lấy từ output.
#ifdef NDEBUG
#error "Test phải chạy với assert bật (không đặt NDEBUG)"
#endif

#include <cassert>
#include <cstdio>
#include <vector>
#include "utils.h"

struct N {
    int key;
    N* left = nullptr;
    N* right = nullptr;
    explicit N(int k) : key(k) {}
};

// Giải phóng lặp để chính test không tràn stack.
static void freeTree(N* root) {
    std::vector<N*> st;
    if (root) st.push_back(root);
    while (!st.empty()) {
        N* n = st.back(); st.pop_back();
        if (n->left) st.push_back(n->left);
        if (n->right) st.push_back(n->right);
        delete n;
    }
}

static void expect(const TreeStats& s, std::size_t size, int height, unsigned long long total) {
    assert(s.size == size);
    assert(s.height == height);
    assert(s.totalDepth == total);
}

int main() {
    // 1. Cây rỗng: (0, 0, 0)
    expect(treeStats<N>(nullptr), 0, 0, 0);

    // 2. Một nút: size 1, height 1, totalDepth 1
    N* one = new N(1);
    expect(treeStats(one), 1, 1, 1);
    freeTree(one);

    // 3. Chuỗi 3 nút (lệch phải): height 3, totalDepth = 1+2+3 = 6
    N* chain = new N(1);
    chain->right = new N(2);
    chain->right->right = new N(3);
    expect(treeStats(chain), 3, 3, 6);
    freeTree(chain);

    // 4. Cây đầy đủ 7 nút: height 3, totalDepth = 1*1 + 2*2 + 4*3 = 17
    N* full = new N(4);
    full->left = new N(2);   full->right = new N(6);
    full->left->left = new N(1);   full->left->right = new N(3);
    full->right->left = new N(5);  full->right->right = new N(7);
    expect(treeStats(full), 7, 3, 17);
    assert(treeStats(full).avgDepth() > 2.428 && treeStats(full).avgDepth() < 2.429); // 17/7
    freeTree(full);

    // 5. Cây lệch trái-phải xen kẽ 4 nút: 1 -> R 2 -> L 3 -> R 4
    //    độ sâu 1,2,3,4: height 4, totalDepth 10
    N* zz = new N(1);
    zz->right = new N(2);
    zz->right->left = new N(3);
    zz->right->left->right = new N(4);
    expect(treeStats(zz), 4, 4, 10);
    freeTree(zz);

    // 6. Chuỗi 100.000 nút (dạng BST sắp xếp): height n, totalDepth n(n+1)/2.
    //    Dựng và giải phóng đều lặp -> không tràn stack.
    const std::size_t n = 100000;
    N* root = new N(1);
    N* cur = root;
    for (std::size_t i = 2; i <= n; ++i) { cur->right = new N(static_cast<int>(i)); cur = cur->right; }
    expect(treeStats(root), n, static_cast<int>(n), static_cast<unsigned long long>(n) * (n + 1) / 2);
    freeTree(root);

    std::puts("test_utils: OK");
    return 0;
}