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

    BST() = default;
    ~BST() { clear(); }
    BST(const BST&) = delete;             
    BST& operator=(const BST&) = delete;

    bool insert(int key);                 
    bool erase(int key);                 
    bool search(int key) const;
    std::vector<int> inorder() const;     
    std::size_t size() const { return size_; }

    void clear();
    const Node* root() const { return root_; }
private:
    Node* root_ = nullptr;
    std::size_t size_ = 0;
};