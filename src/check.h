#pragma once
#include <cstddef>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>
struct CheckResult{
    bool ok = true;
    std::string msg;
    explicit operator bool() const {return ok;}
};

//ktra Node có trường height ko
namespace check_detail{
    inline CheckResult fail(std::string m){return CheckResult{false, std::move(m)};}

    template <class N, class = void>
    struct HasHeight : std::false_type {};
    template <class N>
    struct HasHeight<N, std::void_t<decltype(std::declval<const N&>().height)>>: std::true_type {}; 
}

//expectedSize: số khóa cây phải có
//requireBalanced: true cho AVL(|hL-hR|<=1), false để kiểm BST thường
template <class Node>
CheckResult checkInvariant(const Node* root, std::size_t  expectedSize, bool requireBalanced = true){
    using check_detail::fail;

    {
        // 1) Thứ tự BST + đếm size: duyệt inorder bằng stack, khoá phải tăng NGẶT.
        //    Kiểm tăng ngặt giữa hai khoá liên tiếp trong inorder tương đương kiểm
        //    cận trên/dưới ở mọi nút. Dừng sớm nếu đếm vượt expectedSize (phòng chu trình).
        std::vector<const Node*> st;
        const Node* cur = root;
        const Node* prev = nullptr;
        std::size_t count = 0;
        while (cur != nullptr || !st.empty()) {
            while (cur != nullptr) {
                st.push_back(cur);
                cur = cur->left;
                if (st.size() > expectedSize + 1)
                    return fail("cay sau bat thuong (co chu trinh hoac thua nut)");
            }
            cur = st.back();
            st.pop_back();
            if (prev != nullptr && !(prev->key < cur->key))
                return fail("sai thu tu BST: khoa " + std::to_string(prev->key) +
                            " dung truoc " + std::to_string(cur->key) +
                            " trong inorder (trung hoac nguoc)");
            prev = cur;
            if (++count > expectedSize)
                return fail("so nut vuot expectedSize = " + std::to_string(expectedSize));
            cur = cur->right;
        }
        if (count != expectedSize)
            return fail("size sai: dem duoc " + std::to_string(count) +
                        " nut, ky vong " + std::to_string(expectedSize));
    }

    // 2) Chiều cao + cân bằng: duyệt postorder bằng stack, tính lại height của
    //    từng nút từ hai con.
    std::unordered_map<const Node*, int> h;
    h.reserve(expectedSize * 2 + 1);
    std::vector<const Node*> st;
    const Node* cur = root;
    const Node* last = nullptr;
    while (cur != nullptr || !st.empty()) {
        if (cur != nullptr) {
            st.push_back(cur);
            cur = cur->left;
            continue;
        }
        const Node* top = st.back();
        if (top->right != nullptr && last != top->right) {
            cur = top->right;
            continue;
        }
        int hl = top->left ? h[top->left] : 0;
        int hr = top->right ? h[top->right] : 0;
        int real = 1 + (hl > hr ? hl : hr);
        h[top] = real;

        if (requireBalanced) {
            int diff = hl - hr;
            if (diff > 1 || diff < -1)
                return fail("mat can bang tai khoa " + std::to_string(top->key) +
                            ": hL = " + std::to_string(hl) +
                            ", hR = " + std::to_string(hr));
        }
        if constexpr (check_detail::HasHeight<Node>::value) {
            if (static_cast<int>(top->height) != real)
                return fail("height luu trong node sai tai khoa " +
                            std::to_string(top->key) + ": luu " +
                            std::to_string(static_cast<int>(top->height)) +
                            ", thuc te " + std::to_string(real));
        }
        last = top;
        st.pop_back();
    }
    return CheckResult{};
}