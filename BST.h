#ifndef TICKET_BST_H
#define TICKET_BST_H

struct BSTNode {
    int id;
    BSTNode* left;
    BSTNode* right;
    BSTNode(int value);
};

BSTNode* insertBST(BSTNode* root, int id);
bool searchBST(BSTNode* root, int id);
BSTNode* minValueNode(BSTNode* node);
BSTNode* deleteBST(BSTNode* root, int id);
void inorderBST(BSTNode* root);
void destroyBST(BSTNode* root);

#endif
