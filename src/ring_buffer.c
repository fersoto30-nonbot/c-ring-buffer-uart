#include "../include/ring_buffer.h"
#include <stddef.h>

void ring_buffer_init(ring_buffer_t *rb, uint8_t *buffer_storage, uint32_t size) {
    if (rb == NULL || buffer_storage == NULL) {
        return;
    }    
    rb->buffer = buffer_storage;
    rb->size = size;
    rb->head = 0;
    rb->tail = 0;
}

bool ring_buffer_is_empty(const ring_buffer_t *rb) {
    if (rb == NULL) {
        return true;
    }
    return (rb->head == rb->tail);    
}

bool ring_buffer_queue(ring_buffer_t *rb, uint8_t data) {
    if (rb == NULL || rb->buffer == NULL) {
        return false;
    }
    uint32_t next_head = (rb->head + 1) % rb->size;
    if (next_head == rb->tail) {
        return false;
    }
    rb->buffer[rb->head] = data;
    rb->head = next_head;
    return true;
}

bool ring_buffer_dequeue(ring_buffer_t *rb, uint8_t *data) {
    if (rb == NULL || rb->buffer == NULL || data == NULL) {
        return false;
    }

    if (ring_buffer_is_empty(rb)) {
        return false;
    }

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % rb->size;
    
    return true;
}