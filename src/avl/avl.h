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

    bool search([[maybe_unused]] int key) const {
        // TODO (bước 2): dạng lặp (while)
        return false;
    }

    std::size_t size() const { return size_; }
    const AVLNode* root() const { return root_; }
    const RotationStats& insertRotations() const { return insRot_; }
    const RotationStats& eraseRotations() const { return eraRot_; }

    // ---- Helper: public static để tests/ gọi trực tiếp ----

    static int height(const AVLNode* n) { return n ? n->height : 0; }

    static void updateHeight([[maybe_unused]] AVLNode* n) {
        // TODO (bước 2): height của n tính từ hai con
    }

    static int balanceFactor([[maybe_unused]] const AVLNode* n) {
        // TODO (bước 2): h(trái) - h(phải); n có thể là nullptr
        return 0;
    }

    // Xoay phải quanh y, trả về gốc mới của cây con (ca LL).
    static AVLNode* rotateRight(AVLNode* y) {
        // TODO (bước 3): vẽ T1..T4 ra giấy trước. Con trỏ nào đổi?
        //   height nút nào cập nhật trước, nút nào sau?
        return y;
    }

    // Xoay trái quanh x, trả về gốc mới của cây con (ca RR).
    static AVLNode* rotateLeft(AVLNode* x) {
        // TODO (bước 3): ảnh gương của rotateRight
        return x;
    }

    // stats: insRot_ hoặc eraRot_ tuỳ đang insert hay erase.
    static AVLNode* rebalance(AVLNode* n, [[maybe_unused]] RotationStats& stats) {
        updateHeight(n);
        int bf = balanceFactor(n);

        if (bf > 1) {
            // TODO (bước 4): nhìn bf của n->left để chọn LL hay LR.
            //   Chú ý trường hợp bf con == 0 (chỉ xảy ra khi erase).
        }
        if (bf < -1) {
            // TODO (bước 4): nhìn bf của n->right để chọn RR hay RL.
            //   Chú ý trường hợp bf con == 0.
        }
        return n;  // đã cân bằng
    }

private:
    AVLNode* root_;
    std::size_t size_;
    RotationStats insRot_, eraRot_;

    AVLNode* insertRec(AVLNode* n, [[maybe_unused]] int key,
                       [[maybe_unused]] bool& inserted) {
        // TODO (bước 5):
        //  1. n == nullptr: tạo nút mới, inserted = true
        //  2. key nhỏ hơn: đi trái; lớn hơn: đi phải; bằng: không làm gì
        //  3. trên đường quay lại: return rebalance(n, insRot_)
        return n;
    }

    static AVLNode* minNode(AVLNode* n) {
        // TODO (bước 7): nút nhỏ nhất của cây con n
        return n;
    }

    AVLNode* eraseRec(AVLNode* n, [[maybe_unused]] int key,
                      [[maybe_unused]] bool& erased) {
        // TODO (bước 7):
        //  1. n == nullptr: không tìm thấy
        //  2. tìm key như insert
        //  3. gặp key: 3 trường hợp (lá / 1 con / 2 con dùng successor).
        //     Nhớ delete nút bị bỏ.
        //  4. n còn tồn tại thì rebalance(n, eraRot_) ở MỌI tổ tiên khi quay lại
        return n;
    }

    static void clear([[maybe_unused]] AVLNode* n) {
        // TODO (bước 5): giải phóng hậu thứ tự. Đệ quy chấp nhận được vì
        //   chiều cao AVL <= ~1,44 log2 n
    }
};