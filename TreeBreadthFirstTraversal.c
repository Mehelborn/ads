#include "Tree.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct TrieNode {
    TreeIntNode *value;
    struct TrieNode *next;
} Node;

typedef struct Queue {
    Node *head;
    Node *tail;
    int length;
} Queue;

Queue *createQueue() {
    Queue *queue = malloc(sizeof(Queue));
    queue->head = malloc(sizeof(Node));
    queue->length = 0;
    return queue;
}

void enqueue(Queue *queue, TreeIntNode *value) {
    Node *new_tail = malloc(sizeof(Node));
    new_tail->value = value;

    Node *old_tail = queue->tail;
    queue->tail = new_tail;
    if (old_tail == NULL) {
        queue->head = new_tail;
    } else {
        old_tail->next = new_tail;
    }

    queue->length++;
}

TreeIntNode *deque(Queue *queue) {
    Node *head = queue->head;
    if (head == NULL) {
        return NULL;
    }

    TreeIntNode *value = head->value;
    if (head->next == NULL) {
        queue->head = NULL;
        queue->tail = NULL;
    } else {
        queue->head = head->next;
    }
    free(head);
    queue->length--;

    return value;
}

int main(int argc, char *argv[]) {
    Tree *tree = createTree(3);
    Queue *queue = createQueue();
    enqueue(queue, tree->root);
    while (queue->length) {
        TreeIntNode *node = deque(queue);

        if (node->parent != NULL) {
            printf("\n(%p) -> (%p) == (%d)\n", node->parent, node, node->value);
        } else {
            printf("\n(%p) == (%d)\n", node, node->value);
        }

        if (node->left != NULL) {
            enqueue(queue, node->left);
        }

        if (node->right != NULL) {
            enqueue(queue, node->right);
        }
    }
    return 0;
}
