#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *prev;
} Node;

typedef struct Stack {
    int length;
    Node *head;

    void (*print)(struct Stack *);
    int (*peek)(struct Stack *);
    void (*push)(struct Stack *, int value);
    int (*pop)(struct Stack *);
} Stack;

Stack *createStack(int values[], int len);
void printStack(Stack *stack);
int peekStack(Stack *stack);
void pushStack(Stack *stack, int value);
int popStack(Stack *stack);

int main() {
    int values[] = {0, 1, 2, 3, 4};
    int len = 5;

    Stack *stack = createStack(values, len);
    stack->print(stack);

    printf("Peeked:%d\n\n", stack->peek(stack));

    stack->push(stack, 5);
    stack->print(stack);

    printf("Popped:%d\n\n", stack->pop(stack));
    stack->print(stack);

    return 0;
}

Stack *createStack(int values[], int len) {
    Stack *stack = malloc(sizeof(Stack));

    stack->print = &printStack;
    stack->peek = &peekStack;
    stack->push = &pushStack;
    stack->pop = &popStack;

    if (len == 0) {
        return stack;
    }

    Node *prev_node = malloc(sizeof(Node));
    prev_node->value = values[0];
    stack->length++;
    for (int i = 1; i < len; i++, stack->length++) {
        Node *new_node = malloc(sizeof(Node));
        new_node->value = values[i];
        new_node->prev = prev_node;
        prev_node = new_node;
    }
    stack->head = prev_node;

    return stack;
}

void printStack(Stack *stack) {
    printf("Head:%p;Length:%d\n", stack->head, stack->length);
    Node *node = stack->head;
    for (int i = 0; i < stack->length; i++) {
        printf("Address:%p;Value:%d;Prev:%p\n", node, node->value, node->prev);
        node = node->prev;
    }
    printf("\n");
}

int peekStack(Stack *stack) { return stack->head->value; }

void pushStack(Stack *stack, int value) {
    Node *new_node = malloc(sizeof(Node));
    new_node->value = value;
    new_node->prev = stack->head;
    stack->head = new_node;
    stack->length++;
}

int popStack(Stack *stack) {
    Node *head = stack->head;
    if (head == NULL) {
        return -1;
    }
    int value = head->value;
    stack->head = head->prev;
    free(head);
    stack->length--;
    return value;
}
