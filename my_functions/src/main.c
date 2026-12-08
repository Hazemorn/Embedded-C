#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

void *my_memset(void *dst, uint8_t val, size_t len) {
    // TODO 1: Fill len bytes with the value val using a uint8_t * pointer
    uint8_t *d = (uint8_t *)dst;
    while(len) {
        *d++ = val;
        //*d++;
        len--;
    }
    return dst;
}

void *my_memcpy(void *dst, const void *src, size_t len) {
    // TODO 2: Copy len bytes from src to dst using uint8_t * pointers
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0; i < len; i++) {
        *d++ = *s++;
    }
    return dst;
}

size_t my_strlen(const char *str) {
    // TODO 3: Count the number of characters before '\0'
    size_t counter = 0;
    while (*str != '\0') {
        counter++;
        str++;
    }
    return counter;
}

int my_strcmp(const char *s1, const char *s2) {
    // TODO 4: Compare the strings character by character until '\0' or the first discrepancy
    while (*s1 != 0 && *s1 == *s2) {
        s1++;
        s2++;
    }
    return (*(const uint8_t *)s1 - *(const uint8_t *)s2);
}

int32_t my_atoi(const char *str) {
   // TODO 5: Convert the string (taking into account spaces and the +/- sign) into a number
    int32_t sign = 1;//uint8_t unsigned 0..255
    uint32_t result = 0;
    
    while (*str == ' ' || *str == '\t') {
        str++;
    }
    if (*str == '-') {
        sign = -1;
        str++;
    } else if (*str == '+') {
        str++;
    }

    while (*str >= '0' && *str <= '9') {
        result = result * 10 + (*str - '0');
        str++;
    }

    return result * sign;

}
    

int main(void) {
    // 1. Test my_memset and my_memcpy
    uint8_t buf1[5];
    uint8_t buf2[5] = {0};

    my_memset(buf1, 0xAA, sizeof(buf1));
    my_memcpy(buf2, buf1, sizeof(buf1));
    printf("memcpy test: 0x%02X 0x%02X (0xAA 0xAA expected)\n", buf2[0], buf2[4]);

    // 2. Test my_strlen
    const char *msg = "STM32";
    printf("strlen('%s') = %zu (5 expected)\n", msg, my_strlen(msg));

    // 3. Test my_strcmp
    printf("strcmp('LED_ON', 'LED_ON')  = %d (0 expected)\n", my_strcmp("LED_ON", "LED_ON"));
    printf("strcmp('LED_ON', 'LED_OFF') = %d (!= 0 expected)\n", my_strcmp("LED_ON", "LED_OFF"));

    // 4. Test my_atoi
    printf("atoi('  -425') = %d (-425 expected)\n", my_atoi("  -425"));
    printf("atoi('+1024')  = %d (1024 expected)\n", my_atoi("+1024"));

    return 0;
}
