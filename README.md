# c-ring-buffer-uart

A high-performance, non-blocking circular buffer (FIFO) driver designed for UART serial communication in resource-constrained embedded systems. Written in pure ANSI C (C99).

This implementation eliminates dynamic memory allocation (`malloc`), complying with strict industrial and automotive safety standards (Zero Heap usage).

## The Problem It Solves

When an MCU receives serial data asynchronously via UART, bytes will be overwritten and lost if the main CPU loop is busy executing other processes. 

This driver acts as a circular elastic memory band. Incoming hardware interrupt bytes (ISR) are safely queued into a static RAM array and processed sequentially by the application loop whenever the system clears up, preventing data corruption or packet loss.

## Core Features

- **100% Static Allocation**: Zero dynamic overhead, highly secure for bare-metal and RTOS workloads.
- **Atomic Operations Ready**: Independent tracking variables for write (`head`) and read (`tail`) cycles using circular modulo mathematics.
- **Overflow Protection**: Built-in boundary validation that rejects incoming bytes if the storage structure reaches maximum capacity.
- **Ultra-Low Footprint**: Tailored for minimal memory and clock-cycle overhead.

## API Specification

```c
void ring_buffer_init(ring_buffer_t *rb, uint8_t *buffer_storage, uint32_t size);
bool ring_buffer_queue(ring_buffer_t *rb, uint8_t data);
bool ring_buffer_dequeue(ring_buffer_t *rb, uint8_t *data);
bool ring_buffer_is_empty(const ring_buffer_t *rb);
```

## Local Verification (Ubuntu Linux)

The repository provides a modular simulation (`main.c`) showcasing an asynchronous telemetry command parser (`"GET_TMP"`) inside isolated RAM frames.

### Build Instructions

Compile utilizing the native structure layout:

```bash
make
```

### Execution

```bash
./uart_sim
```

## Commercial Licensing

To access production wrappers, integration test benches, optimization matrices, or to purchase the commercial deployment bundle, visit the store:

[Available on Gumroad](https://fersoto4.gumroad.com/?section=x9qaBV9xny7W5iPAYktqjQ==#x9qaBV9xny7W5iPAYktqjQ==)
