#include "bst.h"

bool BST::insert(int key){
    Node** link = &root_;
    while (*link != nullptr) {
        if (key == (*link)->key) return false;
        link = key < (*link)->key ? &(*link)->left : &(*link)->right;
    }
    *link = new Node(key);
    ++size_;
    return true;
}

bool BST::search(int key) const {
    const Node* cur = root_;
    while (cur != nullptr) {
        if (key == cur->key) return true;
        cur = key < cur->key ? cur->left : cur->right;
    }
    return false;
}
