#include "LinkedList.h"
#include <stdio.h>
#include <stdlib.h>

LinkedList *createLinkedList() {
    LinkedList *list = malloc(sizeof(LinkedList));
    list->head = malloc(sizeof(Node));

    list->length = length;
    list->print = print;
    list->insertAt = insertAt;
    list->removeAt = removeAt;
    list->removeValue = removeValue;
    list->append = append;
    list->prepend = prepend;
    list->get = get;

    return list;
}

int insertAt(LinkedList *l_list, int index, int value) {
    Node *node = l_list->head;
    for (int i = 0; i != index; i++) {
        node = node->next;
    }

    Node *new_node = malloc(sizeof(Node));

    Node *prev_node = node->prev;
    new_node->prev = prev_node;
    new_node->next = node;
    new_node->value = value;

    prev_node->next = new_node;
    node->prev = new_node;

    return 0;
}

int removeAt(LinkedList *l_list, int index) {
    Node *node = l_list->head;
    for (int i = 0; i != index; i++) {
        node = node->next;
    }

    Node *next_node = node->next;
    Node *prev_node = node->prev;
    prev_node->next = next_node;
    next_node->prev = prev_node;

    int value = node->value;
    free(node);
    return value;
}

int removeValue(LinkedList *l_list, int value) {
    Node *node = l_list->head;
    int val = node->value;
    while (val != value) {
        node = node->next;
        val = node->value;
    }
    if (val != value) {
        return 1;
    }

    Node *prev_node = node->prev;
    Node *next_node = node->next;
    prev_node->next = next_node;
    if (next_node != NULL) {
        next_node->prev = prev_node;
    }

    free(node);
    return val;
}

void append(Node *node, int value) {
    if (node->next == NULL) {
        Node *new_node = malloc(sizeof(Node));
        new_node->value = value;
        new_node->prev = node;
        node->next = new_node;
        return;
    }

    append(node->next, value);
}

void prepend(LinkedList *list, int value) {
    Node *old_head = list->head;
    Node *new_head = malloc(sizeof(Node));
    new_head->value = value;
    new_head->next = old_head;
    old_head->prev = new_head;
    list->head = new_head;
}

int get(LinkedList *list, int index) {
    Node *node = list->head;
    for (int i = 0; i != index; i++) {
        node = node->next;
    }

    return node->value;
}

void print(Node *node) {
    if (node == NULL) {
        return;
    }
    printf("Node: %p\nvalue: %d\nprev: %p\nnext: %p\n\n", node, node->value,
           node->prev, node->next);
    print(node->next);
}

int length(Node *node, int count) {
    if (node == NULL) {
        return count;
    }
    count++;
    return length(node->next, count);
}
