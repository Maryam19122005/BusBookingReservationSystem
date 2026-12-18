#ifndef BUS_AVL_H
#define BUS_AVL_H

struct AVLNode {
    int id;
    int nodeHeight;
    AVLNode* left;
    AVLNode* right;
    AVLNode(int value);
};

int height(AVLNode* node);
int getBalanceFactor(AVLNode* node);
AVLNode* leftRotate(AVLNode* node);
AVLNode* rightRotate(AVLNode* node);
AVLNode* insertAVL(AVLNode* node, int id);
void inorderAVL(AVLNode* root);
void destroyAVL(AVLNode* root);

#endif
