#ifndef ARRAYLIST_H_
#define ARRAYLIST_H_

typedef struct ArrayList {
    int length;
    int _capacity;
    int (*get)(struct ArrayList *array_list, int idx);
    void (*push)(struct ArrayList *array_list, int value);
    int (*pop)(struct ArrayList *array_list);
    void (*insertAt)(struct ArrayList *array_list, int idx, int value);
    int (*deleteAt)(struct ArrayList *array_list, int idx);
    int *values;
} ArrayList;

ArrayList *createArrayList();
int getArrayList(ArrayList *array_list, int idx);
void pushArrayList(ArrayList *array_list, int value);
int popArrayList(ArrayList *array_list);
void insertAtArrayList(ArrayList *array_list, int idx, int value);
int deleteAtArrayList(ArrayList *array_list, int idx);
void _increaseArrayListCapacity(ArrayList *array_list);

#endif // ARRAYLIST_H_
