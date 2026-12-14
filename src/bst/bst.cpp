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

bool BST::erase(int key) {
    Node** link = &root_;
    while (*link != nullptr && (*link)->key != key) {
        link = key < (*link)->key ? &(*link)->left : &(*link)->right;
    }
    if (*link == nullptr) return false;

    Node* target = *link;
    if (target->left != nullptr && target->right != nullptr) {
        Node** succLink = &target->right;
        while ((*succLink)->left != nullptr) succLink = &(*succLink)->left;
        Node* succ = *succLink;
        target->key = succ->key;
        *succLink = succ->right;   
        delete succ;
    } else {
        *link = target->left != nullptr ? target->left : target->right;
        delete target;
    }
    --size_;
    return true;
}

std::vector<int> BST::inorder() const {
    std::vector<int> out;
    out.reserve(size_);
    std::vector<const Node*> stack;
    const Node* cur = root_;
    while (cur != nullptr || !stack.empty()) {
        while (cur != nullptr) {   
            stack.push_back(cur);
            cur = cur->left;
        }
        cur = stack.back();
        stack.pop_back();
        out.push_back(cur->key);
        cur = cur->right;
    }
    return out;
}

void BST::clear() {
    Node* cur = root_;
    while (cur != nullptr) {
        if (cur->left != nullptr) {
            Node* l = cur->left;
            cur->left = l->right;
            l->right = cur;
            cur = l;
        } else {
            Node* next = cur->right;
            delete cur;
            cur = next;
        }
    }
    root_ = nullptr;
    size_ = 0;
}