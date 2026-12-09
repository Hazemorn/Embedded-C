#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define MAX_CMD_LEN 16U

typedef enum {
    STATE_WAIT_START,
    STATE_READ_CMD,
    STATE_READ_PARAM,
    STATE_READ_CS_HIGH,
    STATE_READ_CS_LOW,
    STATE_WAIT_END
} ParserState;

typedef struct {
    ParserState state;
    char        cmd[MAX_CMD_LEN];
    uint8_t     cmd_idx;
    int32_t     param;
    int32_t     param_sign;
    uint8_t     calc_cs;
    uint8_t     rx_cs;
} UartParser;

// Ready-to-use helper function: converts a HEX character ('0'..'9', 'A'..'F') into a number from 0 to 15
// Returns -1 if the character is not a HEX digit
int8_t hex_char_to_val(char ch) {
    if (ch >= '0' && ch <= '9') return (int8_t)(ch - '0');
    if (ch >= 'A' && ch <= 'F') return (int8_t)(ch - 'A' + 10);
    if (ch >= 'a' && ch <= 'f') return (int8_t)(ch - 'a' + 10);
    return -1;
}

void parser_init(UartParser *p) {
    // TODO 1: Reset the state to STATE_WAIT_START and clear the fields
}

// Returns true ONLY at the moment when a valid packet has been fully received and verified
bool parser_feed_byte(UartParser *p, char ch) {
   
    return false;
}

int main(void) {
    UartParser parser;
    parser_init(&parser);

   // Simulating a byte stream from a UART: garbage -> corrupted packet -> 2 valid packets
    const char *uart_stream =
        "noise_123_garbage"
        "$LED,1*99\n"          // Incorrect checksum (should be 55)
        "$LED,1*55\n"         // Valid packet #1
        "more_noise$PWM,75*48\n"; // Valid packet #2 (XOR "PWM,75" = 0x48)

    for (size_t i = 0; uart_stream[i] != '\0'; i++) {
        if (parser_feed_byte(&parser, uart_stream[i])) {
            printf("Command accepted: [%s], parameter: %d (CS: 0x%02X)\n",
                   parser.cmd, parser.param, parser.rx_cs);
        }
    }

    return 0;
}
