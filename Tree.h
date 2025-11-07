#ifndef TREE_H_
#define TREE_H_

#include <stdbool.h>

typedef struct TreeIntNode {
    int value;
    struct TreeIntNode *parent;
    struct TreeIntNode *left;
    struct TreeIntNode *right;
} TreeIntNode;

typedef struct Tree {
    TreeIntNode *root;
} Tree;

Tree *createTree(int endValue);
void printTree(TreeIntNode *node); 
bool isEmptyNode(TreeIntNode *node);

#endif // !TREE_H_
