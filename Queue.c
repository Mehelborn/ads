#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct Queue {
    Node *head;
    Node *tail;
    int length;

    void (*print)(struct Queue *);
    void (*enqueue)(struct Queue *, int value);
    int (*deque)(struct Queue *);
    int (*peek)(struct Queue *);
} Queue;

Queue *createQueue(int values[], int len);
void print(Queue *);
void enqueue(Queue *, int value);
int deque(Queue *);
int peek(Queue *);

int main() {
    int values[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int len = 10;

    Queue *queue = createQueue(values, len);

    queue->print(queue);

    queue->enqueue(queue, 10);
    queue->print(queue);

    int value1 = queue->deque(queue);
    printf("Dequeued:%d\n\n", value1);

    int value2 = queue->deque(queue);
    printf("Dequeued:%d\n\n", value2);

    int value3 = queue->deque(queue);
    printf("Dequeued:%d\n\n", value3);

    printf("peeked:%d\n\n", queue->peek(queue));

    queue->print(queue);

    int second_values[] = {0};
    Queue *second_queue = createQueue(second_values, 1);
    second_queue->enqueue(second_queue, 1);
    second_queue->print(second_queue);

    int value4 = second_queue->deque(second_queue);
    printf("Dequeued:%d\n\n", value4);
    int value5 = second_queue->deque(second_queue);
    printf("Dequeued:%d\n\n", value5);

    second_queue->enqueue(second_queue, 2);
    second_queue->print(second_queue);

    second_queue->enqueue(second_queue, 3);
    second_queue->print(second_queue);

    second_queue->enqueue(second_queue, 4);
    second_queue->print(second_queue);

    return 0;
}

Queue *createQueue(int values[], int len) {
    Queue *queue = malloc(sizeof(Queue));
    Node *prev_node = malloc(sizeof(Node));

    prev_node->value = values[0];
    queue->head = prev_node;
    queue->length++;
    for (int i = 1; i < len; i++, queue->length++) {
        Node *new_node = malloc(sizeof(Node));
        new_node->value = values[i];
        prev_node->next = new_node;

        prev_node = new_node;
    }
    queue->tail = prev_node;

    queue->print = &print;
    queue->enqueue = &enqueue;
    queue->deque = &deque;
    queue->peek = &peek;

    return queue;
}

void print(Queue *queue) {
    Node *node = queue->head;
    printf("Head:%p;Tail:%p;Length:%d\n", queue->head, queue->tail,
           queue->length);
    while (node != NULL) {
        printf("Address:%p;Value:%d;Next:%p\n", node, node->value, node->next);
        node = node->next;
    }
    printf("\n");
}

void enqueue(Queue *queue, int value) {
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

int deque(Queue *queue) {
    Node *head = queue->head;
    if (head == NULL) {
        exit(1);
    }

    int value = head->value;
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

int peek(Queue *queue) { return queue->head->value; }
