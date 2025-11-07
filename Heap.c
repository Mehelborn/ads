#include "ArrayList.h"
#include <stdbool.h>
#include <stdio.h>

void printHeap(ArrayList *heap);
int heapParent(ArrayList *heap, int idx);
int heapLeftChild(int idx);
int heapRightChild(int idx);
void heapifyUp(ArrayList *heap, int idx);
void heapifyDown(ArrayList *heap, int idx);
void pushHeap(ArrayList *heap, int value);
int popHeap(ArrayList *heap);

int main(int argc, char *argv[]) {
    int values[] = {5, 10, 15, 238, 666, 69, 34, 0, 1, 2, 88};
    ArrayList *heap = createArrayList();
    for (int i = 0; i < 11; i++) {
        pushHeap(heap, values[i]);
    }
    printHeap(heap);
    printf("\nPopped: %d\n", popHeap(heap));
    printHeap(heap);
    return 0;
}

void printHeap(ArrayList *heap) {
    for (int i = 0; i < heap->length; i++) {
        printf("\nparent - %d, value - %d\n", heap->values[heapParent(heap, i)],
               heap->values[i]);
    }
}

void pushHeap(ArrayList *heap, int value) {
    heap->push(heap, value);
    heapifyUp(heap, heap->length - 1);
}

int popHeap(ArrayList *heap) {
    if (heap->length == 0) {
        return -1;
    }

    int out = heap->values[0];
    heap->length--;
    if (heap->length == 0) {
        return out;
    }

    heap->values[0] = heap->values[heap->length - 1];
    heapifyDown(heap, 0);
    return out;
}

void heapifyDown(ArrayList *heap, int idx) {
    int lIdx = heapLeftChild(idx);
    int rIdx = heapRightChild(idx);
    if (idx >= heap->length || lIdx >= heap->length) {
        return;
    }

    int lValue = heap->values[lIdx];
    int rValue = heap->values[rIdx];
    int value = heap->values[idx];
    if (lValue < rValue && value > lValue) {
        heap->values[lIdx] = value;
        heap->values[idx] = lValue;
        heapifyDown(heap, lIdx);
    } else if (rValue < lValue && value > rValue) {
        heap->values[rIdx] = value;
        heap->values[idx] = rValue;
        heapifyDown(heap, rIdx);
    }
}

void heapifyUp(ArrayList *heap, int idx) {
    if (idx <= 0) {
        return;
    }

    int parentIdx = heapParent(heap, idx);
    int parentValue = heap->values[parentIdx];
    int value = heap->values[idx];

    if (value < parentValue) {
        heap->values[idx] = parentValue;
        heap->values[parentIdx] = value;
        heapifyUp(heap, parentIdx);
    }
}

int heapParent(ArrayList *heap, int idx) { return (idx - 1) / 2; }

int heapLeftChild(int idx) { return 2 * idx + 1; }

int heapRightChild(int idx) { return 2 * idx + 2; }
