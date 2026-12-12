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
    bool        has_digits;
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
    p->state      = STATE_WAIT_START;
    p->cmd[0]     = '\0';
    p->cmd_idx    = 0;
    p->param      = 0; //memset(p->cmd, 0, sizeof(p->cmd))
    p->param_sign = 1;
    p->has_digits = false;
    p->calc_cs    = 0;
    p->rx_cs      = 0;
}

// Returns true ONLY at the moment when a valid packet has been fully received and verified
bool parser_feed_byte(UartParser *p, char ch) {
    // Safeguard: if a new '$' arrives at any point, restart the packet reception process
    if (ch == '$') {
        p->state      = STATE_READ_CMD;
        p->cmd_idx    = 0;
        p->param      = 0;
        p->param_sign = 1;
        p->has_digits = false;
        p->calc_cs    = 0;
        p->rx_cs      = 0;
        return false;
    }

    switch (p->state) {
        case STATE_WAIT_START:
            // We’re waiting for '$' (it’s handled above); we ignore any other noise
            break;

        case STATE_READ_CMD:
            // TODO 2: If ch == ',' -> terminate the string with cmd[cmd_idx] = '\0', update calc_cs ^= ch,
            //         and transition to STATE_READ_PARAM. 
            //         Otherwise -> write ch to cmd (if there is space) and update calc_cs ^= ch.
            if (ch == ',') {
                p->cmd[p->cmd_idx] = '\0';
                p->calc_cs ^= (uint8_t)ch;
                p->state = STATE_READ_PARAM;
            } else if (p->cmd_idx < MAX_CMD_LEN - 1) {
                p->cmd[p->cmd_idx++] = ch;
                p->calc_cs ^= (uint8_t)ch;
            } else {
                p->state = STATE_WAIT_START;
            }
            break;

        case STATE_READ_PARAM:
            // TODO 3: If ch == '*' -> transition to STATE_READ_CS_HIGH (the '*' itself is NOT included in calc_cs!). 
            //         If ch == '-' and no digits have been encountered yet -> set param_sign = -1 and update calc_cs ^= ch. 
            //         If ch >= '0' && ch <= '9' -> accumulate the param value and update calc_cs ^= ch. 
            //         Otherwise (format error) -> reset to STATE_WAIT_START.
            
            if (ch == '*') {
                p->state = STATE_READ_CS_HIGH;
            } else if (ch == '-' && !p->has_digits) {
                p->param_sign = -1;
                p->calc_cs ^= (uint8_t)ch;
            } else if (ch >= '0' && ch <= '9') {
                p->param = p->param * 10 + (ch - '0');
                p->has_digits = true;
                p->calc_cs ^= (uint8_t)ch;
            } else {
                p->state = STATE_WAIT_START;
            }
            break;

        case STATE_READ_CS_HIGH: {
           // TODO 4: Convert `ch` using `hex_char_to_val(ch)`. If the result is < 0, reset to `STATE_WAIT_START`. 
            //         Otherwise, write the upper nibble to `rx_cs` as `(val << 4)` and transition to `STATE_READ_CS_LOW`.
            int8_t val = hex_char_to_val(ch);
            if (val < 0 ) {
                p->state = STATE_WAIT_START;
            } else {
                p->rx_cs = (uint8_t)(val << 4);
                p->state = STATE_READ_CS_LOW;
            }
            break;
        }

        case STATE_READ_CS_LOW: {
            // TODO 5: Convert ch using hex_char_to_val(ch). If the result is < 0, reset to STATE_WAIT_START. 
            //         Otherwise, append the lower nibble (rx_cs |= val) and transition to STATE_WAIT_END.
            int8_t val = hex_char_to_val(ch);
            if (val < 0) {
                p->state = STATE_WAIT_START;
            } else {
                p->rx_cs |= (uint8_t)val;
                p->state = STATE_WAIT_END;
            }
            break;
        }

        case STATE_WAIT_END:
            // TODO 6: Reset state = STATE_WAIT_START. 
            //         If ch == '\n' and p->calc_cs == p->rx_cs, then multiply param by param_sign and return true!
            p->state = STATE_WAIT_START;
            if (ch == '\n' && p->calc_cs == p->rx_cs) {
                p->param *= p->param_sign;
                return true;
            }
            break;
        }
    return false;
}

int main(void) {
    UartParser parser;
    parser_init(&parser);

   // Simulating a byte stream from a UART: garbage -> corrupted packet -> 2 valid packets
    const char *uart_stream =
        "noise_123_garbage"
        "$LED,1*99\n"          // Incorrect checksum (should be 55)
        "$LED,1*50\n"         // Valid packet #1 (XOR "LED,1" = 0x50)
        "more_noise$PWM,75*64\n"; // Valid packet #2 (XOR "PWM,75" = 0x64)

    for (size_t i = 0; uart_stream[i] != '\0'; i++) {
        if (parser_feed_byte(&parser, uart_stream[i])) {
            printf("Command accepted: [%s], parameter: %d (CS: 0x%02X)\n",
                   parser.cmd, parser.param, parser.rx_cs);
        }
    }

    return 0;
}
