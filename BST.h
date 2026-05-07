#ifndef BST_H
#define BST_H

#include "Book.h"

struct BSTNode {
    Book data;
    BSTNode *left;
    BSTNode *right;
    BSTNode(const Book &b);
};

class BST {
private:
    BSTNode *root;

    BSTNode* insertNode(BSTNode *node, const Book &b);
    void inorder(BSTNode *node) const;
    Book* searchNode(BSTNode *node, const std::string &title);
    void destroy(BSTNode *node);

public:
    BST();
    ~BST();

    void insert(const Book &b);
    void inorderPrint() const;
    Book* search(const std::string &title);
};

#endif
