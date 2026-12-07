#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define BUFFER_SIZE 8U

typedef struct {
    uint8_t data[BUFFER_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} RingBuffer;

void rb_init(RingBuffer *rb) {
    // TODO 1: Reset head, tail and count in 0
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

bool rb_push(RingBuffer *rb, uint8_t byte) {
    // TODO 2: Check if the buffer is full (if it is, return false)
    // Write a byte at the head index, advance the head circularly, increment the count, and return true
    if (rb->count == BUFFER_SIZE) {
        return false;
    }
    rb->data[rb->head] = byte;

    if (rb->head == BUFFER_SIZE - 1) {
        rb->head = 0;
    }else{
        rb->head +=1;
    }
    rb->count += 1;
    return true;

   
}

bool rb_pop(RingBuffer *rb, uint8_t *byte) {
    // TODO 3: Check if the buffer is empty (if it is, return false)
    // Read the element at the tail index into *byte, advance the tail index (wrapping around), decrement count, and return true
    if (rb->count == 0) {
        return false;
    }
    *byte = rb->data[rb->tail];

    if (rb->tail == BUFFER_SIZE - 1) {
        rb->tail = 0;
    }else{
        rb->tail += 1;
    }
    rb->count--;
    return true;
   
}

uint8_t rb_available(const RingBuffer *rb) {
    return rb->count;
}

int main(void) {
    RingBuffer uart_rx;
    rb_init(&uart_rx);

   // 1. Simulate the arrival of 10 bytes via UART (only the first 8 will fit!)
    printf("--- Writing to buffer ---\n");
    for (uint8_t i = 1; i <= 10; i++) {
        uint8_t val = i * 10;
        if (rb_push(&uart_rx, val)) {
            printf("Recorded: %u (in buffer: %u)\n", val, rb_available(&uart_rx));
        } else {
            printf("The buffer is full! Byte %u discarded.\n", val);
        }
    }

    // 2. Read 3 bytes to make room at the beginning of the array
    printf("\n--- Read 3 bytes ---\n");
    uint8_t rx_byte = 0;
    for (int i = 0; i < 3; i++) {
        if (rb_pop(&uart_rx, &rx_byte)) {
            printf("Read: %u (remain: %u)\n", rx_byte, rb_available(&uart_rx));
        }
    }

   // 3. Write another 2 bytes (they should "wrap around" to the beginning of the array!)
    printf("\n--- Appending with looping ---\n");
    rb_push(&uart_rx, 99);
    rb_push(&uart_rx, 100);

    // 4. Read everything through to the end (should come out strictly in FIFO order: 40, 50, 60, 70, 80, 99, 100)
    printf("\n--- Reading the remainder until empty ---\n");
    while (rb_pop(&uart_rx, &rx_byte)) {
        printf("Read: %u\n", rx_byte);
    }

    return 0;
}

