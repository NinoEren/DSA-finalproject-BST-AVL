// utils.h - tiện ích dùng chung cho BST và AVL.
// Quy ước (docs/design.md): chiều cao = số nút trên đường dài nhất (rỗng = 0),
// độ sâu gốc = 1. treeStats chạy LẶP và tính lại từ cấu trúc cây,
// KHÔNG đọc trường height lưu trong node AVL.
#pragma once

#include <cstddef>
#include <utility>
#include <vector>

struct TreeStats {
    std::size_t size = 0;                 // số nút
    int height = 0;                       // số tầng (rỗng = 0)
    unsigned long long totalDepth = 0;    // tổng độ sâu mọi nút (gốc = 1)

    // Độ sâu tìm kiếm trung bình (tìm thành công, mỗi khoá một lần).
    double avgDepth() const {
        return size == 0 ? 0.0 : static_cast<double>(totalDepth) / static_cast<double>(size);
    }
};

// Node bất kỳ có thành viên left và right (con trỏ tới Node) đều dùng được.
template <class Node>
TreeStats treeStats(const Node* root) {
    TreeStats s;
    if (root == nullptr) return s;

    // Stack tường minh trên heap: cây suy biến 100.000 tầng cũng không tràn stack.
    std::vector<std::pair<const Node*, int>> st;
    st.emplace_back(root, 1);

    while (!st.empty()) {
        const Node* node = st.back().first;
        const int depth = st.back().second;
        st.pop_back();

        ++s.size;
        s.totalDepth += static_cast<unsigned long long>(depth);
        if (depth > s.height) s.height = depth;   // độ sâu lớn nhất = chiều cao

        if (node->left)  st.emplace_back(node->left,  depth + 1);
        if (node->right) st.emplace_back(node->right, depth + 1);
    }
    return s;
}