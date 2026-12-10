// utils.h - tiện ích dùng chung cho BST và AVL.
// Quy ước (docs/design.md): chiều cao = số nút trên đường dài nhất (rỗng = 0),
// độ sâu gốc = 1. treeStats chạy LẶP và tính lại từ cấu trúc cây,
// KHÔNG đọc trường height lưu trong node AVL.
#pragma once

#include <cstddef>
#include <utility>
#include <vector>

struct TreeStats {
    std::size_t size = 0;                 
    int height = 0;                       
    unsigned long long totalDepth = 0;   

    double avgDepth() const {
        return size == 0 ? 0.0 : static_cast<double>(totalDepth) / static_cast<double>(size);
    }
};

template <class Node>
TreeStats treeStats(const Node* root) {
    TreeStats s;
    if (root == nullptr) return s;

    std::vector<std::pair<const Node*, int>> st;
    st.emplace_back(root, 1);

    while (!st.empty()) {
        const Node* node = st.back().first;
        const int depth = st.back().second;
        st.pop_back();

        ++s.size;
        s.totalDepth += static_cast<unsigned long long>(depth);
        if (depth > s.height) s.height = depth;   

        if (node->left)  st.emplace_back(node->left,  depth + 1);
        if (node->right) st.emplace_back(node->right, depth + 1);
    }
    return s;
}