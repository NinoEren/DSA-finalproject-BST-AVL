#pragma once
#include <string>
#include "avl/avl.h"   // chỉnh theo kiểu include trong dự án

// Dạng ngoặc lồng: nút lá in khoá; nhánh rỗng in "."
// Ví dụ: 30(20(10,25),40(.,50))
inline std::string printTree(const AVLNode* n) {
    if (!n) return ".";
    if (!n->left && !n->right) return std::to_string(n->key);
    return std::to_string(n->key) + "(" + printTree(n->left) + "," +
           printTree(n->right) + ")";
}