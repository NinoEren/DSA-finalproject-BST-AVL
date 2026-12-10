#pragma once
#include <cstddef>
#include <vector>

class BST{
public:
     struct Node {
        int key;
        Node* left = nullptr;
        Node* right = nullptr;
        explicit Node(int k) : key(k) {}
    };

    bool insert(int key);                 
    bool erase(int key);                 
    bool search(int key) const;
    std::vector<int> inorder() const;     
    std::size_t size() const { return size_; }

private:
    Node* root_ = nullptr;
    std::size_t size_ = 0;
};