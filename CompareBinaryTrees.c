#include "Tree.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

Tree *createTree(int endValue) {
    Tree *tree = malloc(sizeof(Tree));

    tree->root = malloc(sizeof(TreeIntNode));
    tree->root->value = 10;

    TreeIntNode *lnode = malloc(sizeof(TreeIntNode));
    lnode->value = 20;
    lnode->parent = tree->root;
    tree->root->left = lnode;

    TreeIntNode *rnode = malloc(sizeof(TreeIntNode));
    rnode->value = 30;
    rnode->parent = tree->root;
    tree->root->right = rnode;

    while (true) {
        TreeIntNode *new_lnode = malloc(sizeof(TreeIntNode));
        lnode->left = new_lnode;
        new_lnode->parent = lnode;
        new_lnode->value = lnode->value + 10;

        TreeIntNode *right_node = malloc(sizeof(TreeIntNode));
        lnode->right = right_node;
        right_node->parent = lnode;
        right_node->value = lnode->value + 20;
        lnode = new_lnode;

        TreeIntNode *new_lnode2 = malloc(sizeof(TreeIntNode));
        rnode->left = new_lnode2;
        new_lnode2->parent = rnode;
        new_lnode2->value = lnode->value + 10;

        TreeIntNode *right_node2 = malloc(sizeof(TreeIntNode));
        rnode->right = right_node2;
        right_node2->parent = rnode;
        right_node2->value = lnode->value + 20;
        rnode = right_node2;

        if (lnode->value == endValue) {
            break;
        }
    }

    return tree;
}

void printTree(TreeIntNode *node) {
    if (node == NULL) {
        return;
    }
    if (node->parent != NULL) {
        printf("\n(%p) -> (%p) == (%d)\n", node->parent, node, node->value);
    } else {
        printf("\n(%p) == (%d)\n", node, node->value);
    }
    printTree(node->left);
    printTree(node->right);
}

bool compareTrees(TreeIntNode *node1, TreeIntNode *node2) {
    if (node1 == NULL && node2 == NULL) {
        return true;
    }

    if ((node1 == NULL && node2 != NULL) || (node1 != NULL && node2 == NULL)) {
        return false;
    }

    if (node1->value != node2->value) {
        return false;
    }

    printf("\n(%d) == (%d)\n", node1->value, node2->value);

    return compareTrees(node1->left, node2->left) &&
           compareTrees(node1->right, node2->right);
}

int main(int argc, char *argv[]) {
    Tree *tree = createTree(30);
    Tree *tree2 = createTree(30);
    printTree(tree->root);
    printTree(tree2->root);
    if (compareTrees(tree->root, tree2->root)) {
        printf("Trees are equal!\n");
    } else {
        printf("Trees are not equal!\n");
    }
    return 0;
}
