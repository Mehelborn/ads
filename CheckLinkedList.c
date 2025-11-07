#include "LinkedList.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int values[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int len = 10;

    LinkedList *list = createLinkedList();
    Node *node = malloc(sizeof(Node));
    node->value = values[0];
    list->head = node;
    for (int i = 0; i < len; i++) {
        list->head
        node = 
    }

    insertAt(list, 5, 17);
    int val = removeAt(list, 5);
    int val1 = removeValue(list, 9);
    append(list, 12);
    prepend(list, 13);

    printf("Linked list length: %d\n", length(list->head, 0));
    printf("Removed value at index 5: %d\n", val);
    printf("Removed value: %d\n", val1);
    printf("Got value: %d\n", get(list, 7));
    print(list->head);
    free(list);
    return 0;
}
