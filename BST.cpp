#include "BST.h"
#include <iostream>

BSTNode::BSTNode(const Book &b) : data(b), left(nullptr), right(nullptr) {}

BST::BST() : root(nullptr) {}

BST::~BST() {
    destroy(root);
}

void BST::destroy(BSTNode *node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

BSTNode* BST::insertNode(BSTNode *node, const Book &b) {
    if (!node) return new BSTNode(b);
    if (b.title < node->data.title)
        node->left = insertNode(node->left, b);
    else
        node->right = insertNode(node->right, b);
    return node;
}

void BST::insert(const Book &b) {
    root = insertNode(root, b);
}

void BST::inorder(BSTNode *node) const {
    if (!node) return;
    inorder(node->left);
    std::cout << "------------------------\n";
    node->data.print();
    inorder(node->right);
}

void BST::inorderPrint() const {
    if (!root) {
        std::cout << "No books to display.\n";
        return;
    }
    inorder(root);
}

Book* BST::search(const std::string &title) {
    return searchNode(root, title);
}

Book* BST::searchNode(BSTNode *node, const std::string &title) {
    if (!node) return nullptr;
    if (title == node->data.title) return &node->data;
    if (title < node->data.title)
        return searchNode(node->left, title);
    return searchNode(node->right, title);
}
