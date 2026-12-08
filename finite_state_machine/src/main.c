#include <stdio.h>
#include <stdint.h>

#define SECRET_CODE  1234U
#define MAX_ATTEMPTS 3U

typedef enum {
    STATE_LOCKED,
    STATE_ENTERING,
    STATE_UNLOCKED,
    STATE_ALARM,
} LockState;

typedef enum {
    EVENT_DIGIT,
    EVENT_ENTER,
    EVENT_CLEAR,
    EVENT_ADMIN_RESET
} LockEvent;

typedef struct {
    LockState state;
    uint16_t  entered_code;
    uint8_t   digits_count;
    uint8_t   wrong_attempts;
} DoorLock;

// Helper function for nicely formatted console output of the state
const char *state_to_str(LockState st) {
    switch (st) {
        case STATE_LOCKED:   return "LOCKED";
        case STATE_ENTERING: return "ENTERING";
        case STATE_UNLOCKED: return "UNLOCKED";
        case STATE_ALARM:    return "ALARM!";
        default:             return "UNKNOWN";
    }
}

void lock_init(DoorLock *lock) {
    // TODO 1: Initialize the initial state to STATE_LOCKED and set the remaining fields to zero
    *lock = (DoorLock){
        .state = STATE_LOCKED,
        .entered_code = 0,
        .digits_count = 0,
        .wrong_attempts = 0,
    };
}

void lock_handle_event(DoorLock *lock, LockEvent event, uint8_t digit) {
    switch (lock->state) {
        case STATE_LOCKED:
            // TODO 2: Handle EVENT_DIGIT -> store the digit, set digits_count = 1, and set state = STATE_ENTERING
            if (event == EVENT_DIGIT) { 
                lock->state = STATE_ENTERING;
                lock->entered_code = digit;
                lock->digits_count = 1;
            }
            break;

        case STATE_ENTERING:
            // TODO 3: Handle EVENT_DIGIT, EVENT_CLEAR, and EVENT_ENTER (with checks for SECRET_CODE and MAX_ATTEMPTS)
            switch (event) {
                case EVENT_DIGIT:
                    lock->entered_code = (*lock).entered_code * 10 + digit;
                    lock->digits_count++;
                    break;
                case EVENT_CLEAR:
                    lock->state = STATE_LOCKED;
                    lock->entered_code = 0;
                    lock->digits_count = 0;
                    break;
                case EVENT_ENTER:
                    if (lock->entered_code == SECRET_CODE && lock->digits_count == 4) {
                        lock->state =STATE_UNLOCKED;
                        lock->wrong_attempts = 0;
                    } else {
                        lock->wrong_attempts++;
                        if(lock->wrong_attempts >= MAX_ATTEMPTS) {
                            lock->state = STATE_ALARM;
                        } else {
                            lock->state = STATE_LOCKED;
                        }
                    }
                    lock->entered_code = 0;
                    lock->digits_count = 0;
                    break;
                case EVENT_ADMIN_RESET: 
                    break;
            }
            break;

        case STATE_UNLOCKED:
            // TODO 4: Handle EVENT_CLEAR -> close the lock, returning to STATE_LOCKED
            if (event ==  EVENT_CLEAR) {
                lock->state = STATE_LOCKED;
                lock->entered_code = 0;
                lock->digits_count = 0;
            }
            break;

        case STATE_ALARM:
            // TODO 5: Handle only EVENT_ADMIN_RESET -> clear errors and return STATE_LOCKED
            if (event == EVENT_ADMIN_RESET) {
                lock->state = STATE_LOCKED;
                lock->wrong_attempts = 0;
                lock->entered_code = 0;
                lock->digits_count = 0;
            }
            break;
    }
}

int main(void) {
    DoorLock lock;
    lock_init(&lock);
    printf("Start: %s\n", state_to_str(lock.state));

    // 1. Enter an incorrect code (9999)
    lock_handle_event(&lock, EVENT_DIGIT, 9);
    lock_handle_event(&lock, EVENT_DIGIT, 9);
    lock_handle_event(&lock, EVENT_DIGIT, 9);
    lock_handle_event(&lock, EVENT_DIGIT, 9);
    lock_handle_event(&lock, EVENT_ENTER, 0);
    printf("After an incorrect code: %s (mistakes: %u)\n", state_to_str(lock.state), lock.wrong_attempts);

    // 2. Enter the correct code (1234)
    lock_handle_event(&lock, EVENT_DIGIT, 1);
    lock_handle_event(&lock, EVENT_DIGIT, 2);
    lock_handle_event(&lock, EVENT_DIGIT, 3);
    lock_handle_event(&lock, EVENT_DIGIT, 4);
    lock_handle_event(&lock, EVENT_ENTER, 0);
    printf("After a correct code:   %s\n", state_to_str(lock.state));

   // 3. Close the door
    lock_handle_event(&lock, EVENT_CLEAR, 0);
    printf("After closing:      %s\n", state_to_str(lock.state));

    // 4. Alarm check (3 incorrect entries in a row)
    for (int i = 0; i < 3; i++) {
        lock_handle_event(&lock, EVENT_DIGIT, 1);
        lock_handle_event(&lock, EVENT_ENTER, 0);
    }
    printf("After 3 mistakes:      %s\n", state_to_str(lock.state));

    // 5. Reset by administrator
    lock_handle_event(&lock, EVENT_ADMIN_RESET, 0);
    printf("After admin-reset:  %s\n", state_to_str(lock.state));

    return 0;
}
