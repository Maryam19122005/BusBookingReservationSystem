#include <iostream>
#include "AVL.h"
using namespace std;

AVLNode::AVLNode(int value) : id(value), nodeHeight(1), left(0), right(0) {}

int height(AVLNode* node) {
    return node ? node->nodeHeight : 0;
}

int getBalanceFactor(AVLNode* node) {
    return node ? height(node->left) - height(node->right) : 0;
}

AVLNode* rightRotate(AVLNode* node) {
    AVLNode* newRoot = node->left;
    AVLNode* middle = newRoot->right;
    newRoot->right = node;
    node->left = middle;
    int leftHeight = height(node->left), rightHeight = height(node->right);
    node->nodeHeight = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    leftHeight = height(newRoot->left);
    rightHeight = height(newRoot->right);
    newRoot->nodeHeight = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    return newRoot;
}

AVLNode* leftRotate(AVLNode* node) {
    AVLNode* newRoot = node->right;
    AVLNode* middle = newRoot->left;
    newRoot->left = node;
    node->right = middle;
    int leftHeight = height(node->left), rightHeight = height(node->right);
    node->nodeHeight = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    leftHeight = height(newRoot->left);
    rightHeight = height(newRoot->right);
    newRoot->nodeHeight = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    return newRoot;
}

AVLNode* insertAVL(AVLNode* node, int id) {
    if (!node) return new AVLNode(id);
    if (id < node->id) node->left = insertAVL(node->left, id);
    else if (id > node->id) node->right = insertAVL(node->right, id);
    else return node;
    int leftHeight = height(node->left), rightHeight = height(node->right);
    node->nodeHeight = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    int balance = getBalanceFactor(node);
    if (balance > 1 && id < node->left->id) return rightRotate(node);
    if (balance < -1 && id > node->right->id) return leftRotate(node);
    if (balance > 1 && id > node->left->id) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && id < node->right->id) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

void inorderAVL(AVLNode* root) {
    if (!root) return;
    inorderAVL(root->left);
    cout << root->id << " ";
    inorderAVL(root->right);
}

void destroyAVL(AVLNode* root) {
    if (!root) return;
    destroyAVL(root->left);
    destroyAVL(root->right);
    delete root;
}
