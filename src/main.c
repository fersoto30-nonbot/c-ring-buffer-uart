#include "../include/ring_buffer.h"
#include <stdio.h>

#define BUFFER_CAPACIDAD 8

void misimulador_insertarcomando(ring_buffer_t *buffer, const char *comando) {
    printf("[UART IRQ] Receiving streaming data bytes: ");
    while (*comando != '\0') {
        printf("%c", *comando);
        ring_buffer_queue(buffer, (uint8_t)(*comando));
        comando++;
    }
    printf("\n");
}

void misimulador_procesarbuffer(ring_buffer_t *buffer) {
    uint8_t byte_leido;
    printf("[PROCESSOR] Reading data from circular buffer: ");
    while (ring_buffer_dequeue(buffer, &byte_leido)) {
        printf("%c", byte_leido);
    }
    printf("\n");
}

int main(void) {
    ring_buffer_t mi_anillo;
    uint8_t memoria_estatica[BUFFER_CAPACIDAD];

    ring_buffer_init(&mi_anillo, memoria_estatica, BUFFER_CAPACIDAD);

    printf("[SYSTEM] --- Universal Ring Buffer Simulator Started ---\n\n");

    misimulador_insertarcomando(&mi_anillo, "GET_TMP");

    printf("[STATUS] Buffer empty check: %s\n", ring_buffer_is_empty(&mi_anillo) ? "TRUE" : "FALSE");

    misimulador_procesarbuffer(&mi_anillo);

    printf("[STATUS] Buffer empty check after processing: %s\n", ring_buffer_is_empty(&mi_anillo) ? "TRUE" : "FALSE");

    printf("\n[SYSTEM] --- Simulation Finished Successfully ---\n");
    return 0;
}
