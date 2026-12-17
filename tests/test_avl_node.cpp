#ifdef NDEBUG
#error "Test phải chạy với assert bật (không đặt NDEBUG)"
#endif

#include <cassert>
#include <iostream>
#include "avl/avl.h"   // chỉnh theo test_bst.cp
#include <random>
#include <set>
#include "print.h"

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

static void test_insert_basic() {
    AVLTree t;
    CHECK(!t.search(5));
    CHECK(t.insert(5));
    CHECK(!t.insert(5));  // trùng: false, cây không đổi
    CHECK(t.size() == 1 && t.root()->height == 1);
    CHECK(t.search(5) && !t.search(6));
}

static void test_sorted_insert() {
    // Giá trị kỳ vọng lấy từ bảng sanity Mục 12 của kế hoạch.
    // Nếu lệch, tìm lỗi, không sửa số cho khớp.
    AVLTree t;
    for (int i = 1; i <= 1000; ++i) CHECK(t.insert(i));
    CHECK(t.size() == 1000);
    CHECK(t.root()->height == 10);
    CHECK(t.insertRotations().total() == 990);
    CHECK(t.insertRotations().RR == 990);  // chèn tăng dần chỉ sinh ca RR
    CHECK(t.insertRotations().LL == 0);
}

// Chèn 3 khoá theo từng kiểu mất cân bằng; kiểm tra ca xoay và gốc cây.
static void insert3(AVLTree& t, int a, int b, int c) {
    CHECK(t.insert(a));
    CHECK(t.insert(b));
    CHECK(t.insert(c));
}

static void test_four_insert_cases() {
    {   AVLTree t; insert3(t, 30, 20, 10);   // LL
        CHECK(t.insertRotations().LL == 1 && t.insertRotations().total() == 1);
        CHECK(t.root()->key == 20 && t.root()->height == 2); }
    {   AVLTree t; insert3(t, 10, 20, 30);   // RR
        CHECK(t.insertRotations().RR == 1 && t.insertRotations().total() == 1);
        CHECK(t.root()->key == 20 && t.root()->height == 2); }
    {   AVLTree t; insert3(t, 30, 10, 20);   // LR
        CHECK(t.insertRotations().LR == 1 && t.insertRotations().total() == 1);
        CHECK(t.root()->key == 20 && t.root()->height == 2); }
    {   AVLTree t; insert3(t, 10, 30, 20);   // RL
        CHECK(t.insertRotations().RL == 1 && t.insertRotations().total() == 1);
        CHECK(t.root()->key == 20 && t.root()->height == 2); }
}

static void inorder(const AVLNode* n, std::vector<int>& out) {
    if (!n) return;
    inorder(n->left, out);
    out.push_back(n->key);
    inorder(n->right, out);
}

static void test_erase_cases() {
    AVLTree t;
    for (int k : {20, 10, 30, 5, 15, 25, 40}) t.insert(k);

    CHECK(!t.erase(999));   // khoá không tồn tại
    CHECK(t.size() == 7);
    CHECK(t.erase(5));      // lá
    CHECK(t.erase(30));     // hai con
    CHECK(t.erase(20));     // gốc, hai con

    std::vector<int> v;
    inorder(t.root(), v);
    CHECK((v == std::vector<int>{10, 15, 25, 40}));
    CHECK(t.size() == 4);

    for (int k : v) CHECK(t.erase(k));   // xoá hết rồi cây rỗng
    CHECK(t.root() == nullptr && t.size() == 0);
}

static void test_random_vs_std_set() {
    // Smoke test. Bất biến cân bằng do checkInvariant độc lập của Phước kiểm tra.
    std::mt19937_64 rng(1);
    AVLTree t;
    std::set<int> ref;
    for (int i = 0; i < 20000; ++i) {
        int key = static_cast<int>(rng() % 200);
        if (rng() % 2 == 0) CHECK(t.insert(key) == ref.insert(key).second);
        else CHECK(t.erase(key) == (ref.erase(key) > 0));
    }
    std::vector<int> v;
    inorder(t.root(), v);
    CHECK((v == std::vector<int>(ref.begin(), ref.end())));
    CHECK(t.size() == ref.size());
}

static void test_print_tree() {
    CHECK(printTree(nullptr) == ".");

    AVLNode* n30 = new AVLNode(30);
    n30->left = new AVLNode(20);
    n30->left->left = new AVLNode(10);
    n30->left->right = new AVLNode(25);
    n30->right = new AVLNode(40);
    n30->right->right = new AVLNode(50);
    CHECK(printTree(n30) == "30(20(10,25),40(.,50))");
    freeTree(n30);
}

int main() {
    AVLTree t;
    CHECK(t.size() == 0);
    CHECK(t.root() == nullptr);
    std::cout << "test_avl_node: OK\n";
    test_height_and_balance();
    test_rotations_by_hand();
    test_insert_basic();
    test_sorted_insert();
    test_four_insert_cases();
    test_erase_cases();
    test_random_vs_std_set();
    test_print_tree();

    return 0;
}