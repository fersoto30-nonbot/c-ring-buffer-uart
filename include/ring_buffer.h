#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t *buffer;
    uint32_t head;
    uint32_t tail;
    uint32_t size;    
} ring_buffer_t;

void ring_buffer_init(ring_buffer_t *rb, uint8_t *buffer_storage, uint32_t size);
bool ring_buffer_queue(ring_buffer_t *rb, uint8_t data);
bool ring_buffer_dequeue(ring_buffer_t *rb, uint8_t *data);
bool ring_buffer_is_empty(const ring_buffer_t *rb);

#endif