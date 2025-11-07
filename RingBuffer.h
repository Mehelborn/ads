#ifndef RINGBUFFER_H_
#define RINGBUFFER_H_

typedef struct RingBuffer {
    int capacity;
    int head;
    int tail;
    int (*write)(struct RingBuffer *, int);
    int (*read)(struct RingBuffer *, int*);
    int *items;
} RingBuffer;

RingBuffer *create_ring_buffer(int);
int write_ring_buffer(RingBuffer *, int);
int read_ring_buffer(RingBuffer *, int *);

#endif // RINGBUFFER_H_
