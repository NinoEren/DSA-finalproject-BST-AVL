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

static void test_rotations_by_hand() {
    // 30(20(10)) -> xoay phải -> 20(10,30)
    AVLNode* n30 = new AVLNode(30);
    AVLNode* n20 = new AVLNode(20);
    AVLNode* n10 = new AVLNode(10);
    n30->left = n20;
    n20->left = n10;
    AVLTree::updateHeight(n20);
    AVLTree::updateHeight(n30);
    AVLNode* r = AVLTree::rotateRight(n30);
    CHECK(r == n20 && r->left == n10 && r->right == n30);
    CHECK(r->height == 2 && n30->height == 1);
    freeTree(r);

    // 10(.,20(.,30)) -> xoay trái -> 20(10,30)
    AVLNode* a = new AVLNode(10);
    AVLNode* b = new AVLNode(20);
    AVLNode* c = new AVLNode(30);
    a->right = b;
    b->right = c;
    AVLTree::updateHeight(b);
    AVLTree::updateHeight(a);
    AVLNode* r2 = AVLTree::rotateLeft(a);
    CHECK(r2 == b && r2->left == a && r2->right == c);
    CHECK(r2->height == 2 && a->height == 1);
    freeTree(r2);
}

int main() {
    AVLTree t;
    CHECK(t.size() == 0);
    CHECK(t.root() == nullptr);
    std::cout << "test_avl_node: OK\n";
    test_height_and_balance();
    test_rotations_by_hand();
    return 0;
}