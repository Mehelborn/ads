#include "Tree.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void printTree(TreeIntNode *node) {
    if (node == NULL) {
        return;
    }

    printTree(node->left);
    printTree(node->right);
    if (node->parent != NULL) {
        printf("\n(%p) -> (%p) == (%d)\n", node->parent, node,
        node->value);
    } else {
        printf("\n(%p) == (%d)\n", node, node->value);
    }
}

int main(int argc, char *argv[]) {
    Tree *tree = createTree(3);
    printTree(tree->root);
    return 0;
}
