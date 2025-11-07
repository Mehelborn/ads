#!/usr/bin/env python3

from ctypes import *


def main():
    lib = cdll.LoadLibrary('./librb.so')

    class _RingBuffer(Structure): ...

    _RingBuffer._fields_ = [
        ('capacity', c_int),
        ('head', c_int),
        ('tail', c_int),
        ('_write', CFUNCTYPE(c_int, POINTER(_RingBuffer), c_int)),
        ('_read', CFUNCTYPE(c_int, POINTER(_RingBuffer), POINTER(c_int))),
        ('items', POINTER(c_int)),
    ]

    create_ring_buffer = lib.create_ring_buffer
    create_ring_buffer.argtypes = (c_int,)
    create_ring_buffer.restype = POINTER(_RingBuffer)

    class RingBuffer:
        def __init__(self, capacity) -> None:
            self.rb: _RingBuffer = create_ring_buffer(capacity).contents

        @property
        def capacity(self):
            return self.rb.capacity

        @property
        def head(self):
            return self.rb.head

        @property
        def tail(self):
            return self.rb.tail

        @property
        def items(self):
            items = self.rb.items.contents
            return items

        def write(self, item: int):
            code = self.rb.write(self.rb, item)
            if code != 0:
                raise Exception

        def read(self) -> int:
            item = c_int()
            code = self.rb.read(self.rb, item)
            if code != 0:
                raise Exception
            return item.value
    
    rb = RingBuffer(3)
    print(rb.capacity)
    pass


if __name__ == "__main__":
    main()
