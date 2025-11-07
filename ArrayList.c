#include "ArrayList.h"
#include <errno.h>
#include <stdlib.h>
#include <string.h>

ArrayList *createArrayList() {
    ArrayList *array_list = malloc(sizeof(ArrayList));
    array_list->length = 0;
    array_list->_capacity = 10;

    array_list->get = getArrayList;
    array_list->push = pushArrayList;
    array_list->pop = popArrayList;
    array_list->insertAt = insertAtArrayList;
    array_list->deleteAt = deleteAtArrayList;

    array_list->values = malloc(sizeof(int) * array_list->_capacity);

    return array_list;
}

int getArrayList(ArrayList *array_list, int idx) {
    return array_list->values[idx];
}

void pushArrayList(ArrayList *array_list, int value) {
    if (array_list->length == array_list->_capacity) {
        _increaseArrayListCapacity(array_list);
    }

    array_list->values[array_list->length] = value;
    array_list->length++;
}

int popArrayList(ArrayList *array_list) {
    if (array_list->length == 0) {
        return -1;
    }

    int result = array_list->values[array_list->length - 1];
    array_list->length--;
    return result;
}

void insertAtArrayList(ArrayList *array_list, int idx, int value) {
    if (array_list->length + 1 > array_list->_capacity ||
        idx >= array_list->length || idx < 0) {
        errno = EINVAL;
        return;
    }

    for (int i = array_list->length - 1, saved_value; i >= idx; i--) {
        saved_value = array_list->values[i];
        array_list->values[i + 1] = saved_value;
        if (i == idx) {
            array_list->values[i] = value;
        }
    }

    array_list->length++;
}

int deleteAtArrayList(ArrayList *array_list, int idx) {
    if (idx >= array_list->length || idx < 0) {
        return -1;
    }

    int value = array_list->values[idx];
    for (int i = idx; i < array_list->length - 1; i++) {
        array_list->values[i] = array_list->values[i + 1];
    }

    array_list->length--;
    return value;
}

void _increaseArrayListCapacity(ArrayList *array_list) {
    int old_length = array_list->length;
    int old_capacity = array_list->_capacity;

    int new_capacity = old_capacity * 2;
    int *new_values = malloc(new_capacity * sizeof(int));

    memcpy(new_values, array_list->values, old_length * sizeof(int));

    array_list->values = new_values;
    array_list->_capacity = new_capacity;
}
