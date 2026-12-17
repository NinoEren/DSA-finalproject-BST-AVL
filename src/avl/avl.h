#pragma once
#include <algorithm>
#include <cstddef>

// Quy ước (docs/design.md): cây rỗng = 0, một nút = 1; khoá trùng bị bỏ qua.

struct AVLNode {
    int key;
    AVLNode* left;
    AVLNode* right;
    int height;  // số nút trên đường dài nhất từ nút này xuống lá

    explicit AVLNode(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

// Quy ước đếm: LR/RL tính 1 ca (ghi vào design.md ở bước 9).
struct RotationStats {
    long long LL = 0, RR = 0, LR = 0, RL = 0;
    long long total() const { return LL + RR + LR + RL; }
};

class AVLTree {
public:
    AVLTree() : root_(nullptr), size_(0) {}
    ~AVLTree() { clear(root_); }
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    bool insert(int key) {
        bool inserted = false;
        root_ = insertRec(root_, key, inserted);
        if (inserted) ++size_;
        return inserted;
    }

    bool erase(int key) {
        bool erased = false;
        root_ = eraseRec(root_, key, erased);
        if (erased) --size_;
        return erased;
    }

    bool search(int key) const {
        const AVLNode* cur = root_;
        while (cur) {
            if (key < cur->key) cur = cur->left;
            else if (key > cur->key) cur = cur->right;
            else return true;
        }
        return false;
    }

    std::size_t size() const { return size_; }
    const AVLNode* root() const { return root_; }
    const RotationStats& insertRotations() const { return insRot_; }
    const RotationStats& eraseRotations() const { return eraRot_; }

    // ---- Helper: public static để tests/ gọi trực tiếp ----

    static int height(const AVLNode* n) { return n ? n->height : 0; }

    // Gọi khi hai con đã có height đúng (con trước, cha sau).
    static void updateHeight(AVLNode* n) {
        n->height = 1 + std::max(height(n->left), height(n->right));
    }

    // bf = h(trái) - h(phải); mất cân bằng khi |bf| > 1.
    static int balanceFactor(const AVLNode* n) {
        return n ? height(n->left) - height(n->right) : 0;
    }

    // Xoay phải quanh y, trả về gốc mới của cây con (ca LL).
    //        y              x
    //       / \            / \
    //      x   T3   ->   T1   y
    //     / \                / \
    //   T1   T2            T2   T3
    static AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* t2 = x->right;
        x->right = y;
        y->left = t2;
        updateHeight(y);  // y bị hạ xuống: cập nhật trước
        updateHeight(x);  // x lên làm gốc: cập nhật sau
        return x;
    }

    // Xoay trái quanh x, trả về gốc mới của cây con (ca RR). Ảnh gương của rotateRight.
    static AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* t2 = y->left;
        y->left = x;
        x->right = t2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // Gọi trên đường quay lại của insert/erase.
    // stats: insRot_ hoặc eraRot_ tuỳ đang insert hay erase.
    static AVLNode* rebalance(AVLNode* n, RotationStats& stats) {
        updateHeight(n);
        int bf = balanceFactor(n);

        if (bf > 1) {  // lệch trái
            // bf con trái >= 0: LL. Dấu = chỉ xảy ra khi erase và vẫn xoay đơn.
            if (balanceFactor(n->left) >= 0) {
                ++stats.LL;
                return rotateRight(n);
            }
            // bf con trái < 0: LR = xoay trái con, rồi xoay phải nút.
            ++stats.LR;
            n->left = rotateLeft(n->left);
            return rotateRight(n);
        }
        if (bf < -1) {  // lệch phải
            if (balanceFactor(n->right) <= 0) {
                ++stats.RR;
                return rotateLeft(n);
            }
            ++stats.RL;
            n->right = rotateRight(n->right);
            return rotateLeft(n);
        }
        return n;  // đã cân bằng
    }

private:
    AVLNode* root_;
    std::size_t size_;
    RotationStats insRot_, eraRot_;

    AVLNode* insertRec(AVLNode* n, int key, bool& inserted) {
        if (!n) {
            inserted = true;
            return new AVLNode(key);
        }
        if (key < n->key) n->left = insertRec(n->left, key, inserted);
        else if (key > n->key) n->right = insertRec(n->right, key, inserted);
        else return n;  // khoá trùng: không đổi
        return rebalance(n, insRot_);
    }

    static AVLNode* minNode(AVLNode* n) {
        while (n->left) n = n->left;
        return n;
    }

    AVLNode* eraseRec(AVLNode* n, int key, bool& erased) {
        if (!n) return nullptr;  // không tìm thấy

        if (key < n->key) {
            n->left = eraseRec(n->left, key, erased);
        } else if (key > n->key) {
            n->right = eraseRec(n->right, key, erased);
        } else {
            erased = true;
            if (!n->left || !n->right) {  // lá hoặc một con
                AVLNode* child = n->left ? n->left : n->right;
                delete n;
                return child;  // tổ tiên sẽ rebalance khi quay lại
            }
            // Hai con: thay bằng successor, rồi xoá successor khỏi cây con phải.
            AVLNode* s = minNode(n->right);
            n->key = s->key;
            bool dummy = false;
            n->right = eraseRec(n->right, s->key, dummy);
        }
        return rebalance(n, eraRot_);  // Mọi tổ tiên đều được cân bằng lại
    }

    static void clear(AVLNode* n) {
        if (!n) return;
        clear(n->left);
        clear(n->right);
        delete n;
    }
};