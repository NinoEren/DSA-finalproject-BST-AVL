#pragma once
#include <cstddef>

class BST {
public:
     struct Node {
        int key;
        Node* left = nullptr;
        Node* right = nullptr;
        explicit Node(int k) : key(k) {}
    };

    BST() = default;
    ~BST() {clear();}
    BST(const BST&) = delete;             
    BST& operator=(const BST&) = delete;
};