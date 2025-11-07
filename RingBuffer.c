#include "RingBuffer.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
    int item;
    int capacity = 3;
    RingBuffer *buffer = create_ring_buffer(capacity);

    buffer->write(buffer, 256);
    buffer->write(buffer, 512);

    int first_el, second_el;
    int result = buffer->read(buffer, &item);
    if (result != 1) {
        first_el = item;
    }
    result = buffer->read(buffer, &item);
    if (result != 1) {
        second_el = item;
    }

    buffer->write(buffer, 1024);
    buffer->write(buffer, 1);

    printf("Head: %d, Tail: %d\n", buffer->head, buffer->tail);
    printf("First read: %d, Second read: %d\n", first_el, second_el);

    int third_el;
    result = buffer->read(buffer, &item);
    if (result != 1) {
        third_el = item;
    }

    printf("Head: %d, Tail: %d\n", buffer->head, buffer->tail);
    printf("Third read: %d\n", third_el);

    return 0;
}

RingBuffer *create_ring_buffer(int capacity) {
    if (capacity < 1) {
        return NULL;
    }

    RingBuffer *buffer = malloc(sizeof(RingBuffer));
    buffer->capacity = capacity;
    buffer->head = 0;
    buffer->tail = 0;
    buffer->items = malloc(capacity * sizeof(int));

    buffer->write = write_ring_buffer;
    buffer->read = read_ring_buffer;

    return buffer;
}

int write_ring_buffer(RingBuffer *buffer, int item) {
    if (buffer->head == buffer->capacity) {
        return 1;
    }
    buffer->items[buffer->head] = item;
    buffer->head = (buffer->head + 1) % buffer->capacity;
    return 0;
}

int read_ring_buffer(RingBuffer *buffer, int *item) {
    if (buffer->tail == buffer->head) {
        return 1;
    }
    *item = buffer->items[buffer->tail];
    buffer->tail = (buffer->tail + 1) % buffer->capacity;
    return 0;
}
