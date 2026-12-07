#include <stdio.h>
#include <stdint.h>


void print_reg( uint8_t reg) {
    // printf("%u    ",reg >> 6);
    printf("0b");
    for(int i = 7; i>=0; i--) {
        printf("%u", (reg >> i) & 1U);
        if (i == 4) {
            printf("_");
        }
    }
    printf(" (0x%02X)\n", reg);
}

void set_bit(uint8_t *reg, uint8_t bit) {
    if (bit < 8) {
        *reg |= (1U << bit);
    }
}

void clear_bit(uint8_t *reg, uint8_t bit) {
    if (bit < 8) {
        *reg &= ~(1U << bit);
    }
}

void toggle_bit(uint8_t *reg, uint8_t bit) {
    if (bit < 8) {
        *reg ^= (1U << bit);
    }
}

uint8_t read_bit(uint8_t reg, uint8_t bit) {
    if (bit < 8) {
        return (reg >> bit & 1U);
    }
    return 0;
}


int main(void) {
    uint8_t DDRB =0x41; // 0b0100_0001

    printf("Start:   ");
    print_reg(DDRB);

    set_bit(&DDRB,3);
    printf("Set 3:   ");
    print_reg(DDRB);

    clear_bit(&DDRB, 6);
    printf("Clear 6:   ");
    print_reg(DDRB);

    toggle_bit(&DDRB, 0);
    printf("Toggle 0:   ");
    print_reg(DDRB);

    uint8_t bit_r = read_bit(DDRB, 3);
    printf("Read bit 3: %u\n", bit_r);

    return 0;
}