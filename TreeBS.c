#include "Tree.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

TreeIntNode *createNode(TreeIntNode *parent, int value, int currentLevel,
                        int maxLevels);

Tree *createTree(int maxLevels) {
    Tree *tree = malloc(sizeof(Tree));

    tree->root = malloc(sizeof(TreeIntNode));
    tree->root->value = 100;
    tree->root->left = createNode(tree->root, 90, 1, maxLevels);
    tree->root->right = createNode(tree->root, 100 + 5 * maxLevels, 1, maxLevels);

    return tree;
}

TreeIntNode *createNode(TreeIntNode *parent, int value, int currentLevel,
                        int maxLevels) {
    if (currentLevel > maxLevels) {
        return NULL;
    }

    TreeIntNode *new_node = malloc(sizeof(TreeIntNode));
    new_node->parent = parent;
    new_node->value = value;

    new_node->left =
        createNode(new_node, value - 5, currentLevel + 1, maxLevels);
    new_node->right =
        createNode(new_node, value + 5, currentLevel + 1, maxLevels);

    return new_node;
}

bool isEmptyNode(TreeIntNode *node) {
    if (node->value == 0 && node->left == NULL && node->right == NULL &&
        node->parent == NULL) {
        return true;
    }
    return false;
}
