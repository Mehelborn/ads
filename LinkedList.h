typedef struct Node {
    int value;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct LinkedList {
    Node *head;
    int (*insertAt)(struct LinkedList *, int index, int value);
    int (*removeAt)(struct LinkedList *, int index);
    int (*removeValue)(struct LinkedList *, int value);
    void (*append)(Node *, int value);
    void (*prepend)(struct LinkedList *, int value);
    int (*get)(struct LinkedList *, int index);
    int (*length)(Node *, int count);
    void (*print)(Node *);
} LinkedList;

LinkedList *createLinkedList();
int insertAt(LinkedList *, int index, int value);
int removeAt(LinkedList *, int index);
int removeValue(LinkedList *, int value);
void append(Node *, int value);
void prepend(LinkedList *, int value);
int get(LinkedList *, int index);
void print(Node *node);
int length(Node *node, int count);
