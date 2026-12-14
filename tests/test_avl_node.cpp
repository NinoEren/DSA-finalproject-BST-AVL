#ifdef NDEBUG
#error "Test phải chạy với assert bật (không đặt NDEBUG)"
#endif

#include <cassert>
#include <iostream>
#include "avl/avl.h"   // chỉnh theo test_bst.cpp

// CHECK đánh giá biểu thức ngoài assert, tránh side effect nằm trong assert.
#define CHECK(x) do { bool c_ = (x); assert(c_); (void)c_; } while (0)

static void freeTree(AVLNode* n) {
    if (!n) return;
    freeTree(n->left);
    freeTree(n->right);
    delete n;
}

static void test_height_and_balance() {
    AVLNode* root = new AVLNode(20);
    root->left = new AVLNode(10);
    root->right = new AVLNode(30);
    AVLTree::updateHeight(root);

    CHECK(AVLTree::height(nullptr) == 0);
    CHECK(AVLTree::height(root->left) == 1);
    CHECK(AVLTree::height(root) == 2);
    CHECK(AVLTree::balanceFactor(root) == 0);

    root->left->left = new AVLNode(5);
    AVLTree::updateHeight(root->left);
    AVLTree::updateHeight(root);
    CHECK(AVLTree::height(root) == 3);
    CHECK(AVLTree::balanceFactor(root) == 1);
    freeTree(root);
}

int main() {
    AVLTree t;
    CHECK(t.size() == 0);
    CHECK(t.root() == nullptr);
    std::cout << "test_avl_node: OK\n";
    test_height_and_balance();
    return 0;
}