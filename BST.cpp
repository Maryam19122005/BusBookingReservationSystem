#include <iostream>
#include "BST.h"
using namespace std;

BSTNode::BSTNode(int value) : id(value), left(0), right(0) {}

BSTNode* insertBST(BSTNode* root, int id) {
    if (!root) return new BSTNode(id);
    if (id < root->id) root->left = insertBST(root->left, id);
    else if (id > root->id) root->right = insertBST(root->right, id);
    return root;
}

bool searchBST(BSTNode* root, int id) {
    if (!root) return false;
    if (root->id == id) return true;
    return id < root->id ? searchBST(root->left, id) : searchBST(root->right, id);
}

BSTNode* minValueNode(BSTNode* node) {
    while (node && node->left) node = node->left;
    return node;
}

BSTNode* deleteBST(BSTNode* root, int id) {
    if (!root) return 0;
    if (id < root->id) root->left = deleteBST(root->left, id);
    else if (id > root->id) root->right = deleteBST(root->right, id);
    else {
        if (!root->left || !root->right) {
            BSTNode* child = root->left ? root->left : root->right;
            delete root;
            return child;
        }
        BSTNode* successor = minValueNode(root->right);
        root->id = successor->id;
        root->right = deleteBST(root->right, successor->id);
    }
    return root;
}

void inorderBST(BSTNode* root) {
    if (!root) return;
    inorderBST(root->left);
    cout << root->id << " ";
    inorderBST(root->right);
}

void destroyBST(BSTNode* root) {
    if (!root) return;
    destroyBST(root->left);
    destroyBST(root->right);
    delete root;
}
