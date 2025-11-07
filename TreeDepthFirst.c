#include "Tree.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

TreeIntNode *findNode(TreeIntNode *node, int value);
TreeIntNode *findSmallest(TreeIntNode *node, TreeIntNode *smallest);
TreeIntNode *insertNode(TreeIntNode *node, int value);
bool deleteNode(TreeIntNode *node);

int main(int argc, char *argv[]) {
    int maxLevels = 3;
    int value = 120;
    if (argc == 3) {
        maxLevels = atoi(argv[1]);
        value = atoi(argv[2]);
    }

    Tree *tree = createTree(maxLevels);
    TreeIntNode *foundNode = findNode(tree->root, value);
    if (foundNode != NULL) {
        printf("node - %p, value - %d\n", foundNode, foundNode->value);
    } else {
        printf("The value - %d not found\n", value);
    }

    value = 180;
    insertNode(tree->root, value);
    printTree(tree->root);

    value = 125;
    TreeIntNode *nodeToDelete = findNode(tree->root, value);
    if (deleteNode(nodeToDelete)) {
        printf("\nNode with value %d deleted!\n", value);
    } else {
        printf("\nNode with value %d not deleted!\n", value);
    }

    printTree(tree->root);

    return 0;
}

TreeIntNode *findNode(TreeIntNode *node, int value) {
    if (node == NULL) {
        return NULL;
    }

    if (node->value == value) {
        return node;
    }

    if (node->value < value) {
        return findNode(node->right, value);
    }
    return findNode(node->left, value);
}

TreeIntNode *insertNode(TreeIntNode *node, int value) {
    if (node == NULL) {
        TreeIntNode *new_node = malloc(sizeof(TreeIntNode));
        new_node->value = value;
        return new_node;
    } 

    if (node->value < value) {
        TreeIntNode *new_node = insertNode(node->right, value);
        if (new_node != NULL) {
            node->right = new_node;
            new_node->parent = node;
        }
    } else if (node->value >= value) {
        TreeIntNode *new_node = insertNode(node->left, value);
        if (new_node != NULL) {
            node->left = new_node;
            new_node->parent = node;
        }
    }

    return NULL;
}

bool deleteNode(TreeIntNode *node) {
    if (node == NULL) {
        return false;
    }

    if (node->left == NULL && node->right == NULL) {
        free(node);
        return true;
    } 

    TreeIntNode *parent = node->parent;
    bool leftNode = parent->left == node;
    if (node->left != NULL && node->right == NULL) {
        node->left->parent = parent;
        if (leftNode) {
            parent->left = node->left;
        } else {
            parent->right = node->left;
        }
        free(node);
        return true;
    } else if (node->right != NULL && node->left == NULL) {
        node->right->parent = parent;
        if (leftNode) {
            parent->left = node->right;
        } else {
            parent->right = node->right;
        }
        free(node);
        return true;
    }

    TreeIntNode *smallest = findSmallest(node->right, node->right);
    if (leftNode) {
        parent->left = smallest;
    } else {
        parent->right = smallest;
    }
    smallest->parent = parent;
    if (smallest->right != NULL) {
        smallest->parent->left = smallest->right;
        smallest->right->parent = smallest->parent;
    }
    smallest->left = node->left;
    node->left->parent = smallest;
    free(node);
    return true;
}

TreeIntNode *findSmallest(TreeIntNode *node, TreeIntNode *smallest) {
    if (node == NULL) {
        return smallest;
    }

    return findSmallest(node->left, node);
}
