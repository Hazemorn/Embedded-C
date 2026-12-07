#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define PACKET_START_BYTE 0xAAU
#define PACKET_SIZE 7U

typedef struct {
    uint8_t device_id;
    uint16_t temperature;
    uint8_t humidity;
    uint8_t flags;
} SensorData;


uint8_t calc_checksum(const uint8_t *data, uint8_t len) {
    uint8_t crc = 0;
    for (uint8_t i= 0; i < len; i++) {
        crc ^=data[i];
    }
    return crc;
}

void print_packet(const uint8_t *buf, uint8_t len) {
    printf("Packet [%u bytes]: ", len);
    for (uint8_t i = 0; i < len; i++) {
        printf("0x%02X ", buf[i]);
    }
    printf("\n");
}

void pack_data(const SensorData *src, uint8_t *buf) {
    // TODO 1: Fill buf[0..5] with fields from the src structure
    buf[0] = PACKET_START_BYTE;
    buf[1] = src->device_id;
    buf[2] = (uint8_t)((src->temperature) >> 8);
    buf[3] = (uint8_t)((src->temperature) & 0xFF);
    buf[4] = src->humidity;
    buf[5] = src->flags;
    // TODO 2: Calculate the checksum for buf[0..5] and write it to buf[6]
    buf[6] = calc_checksum(buf, PACKET_SIZE - 1);
}

bool unpack_data(const uint8_t *buf, SensorData *dst) {
    // TODO 3: Check that buf[0] == PACKET_START_BYTE (if not, return false)
    if (buf[0] != PACKET_START_BYTE) {
        return false;
    }
    // TODO 4: Calculate the checksum for buf[0..5] and compare it with buf[6] (if it doesn't match, return false)
    if (buf[6] != calc_checksum(buf,PACKET_SIZE - 1)) {
        return false;
    }
    // TODO 5: Populate the fields of the dst structure from buf[1..5] and return true
    dst->device_id = buf[1];
    dst->temperature = ((uint16_t)buf[2] << 8) | buf[3];
    dst->humidity = buf[4];
    dst->flags = buf[5];

    return true;
}

int main(void) {
    SensorData tx_data = {
        .device_id   = 0x05,
        .temperature = 258,   // 25.8 °C (0x0102)
        .humidity    = 60,    // 60% (0x3C)
        .flags       = 0x03   // For example: battery power + sensor active
    };

    uint8_t tx_buffer[PACKET_SIZE] = {0};

    // 1. Packing
    pack_data(&tx_data, tx_buffer);
    print_packet(tx_buffer, PACKET_SIZE);

    // 2. Unpack on the "receiving side"
    SensorData rx_data = {0};
    if (unpack_data(tx_buffer, &rx_data)) {
        printf("Success! ID: 0x%02X, Temp: %u, Hum: %u%%, Flags: 0x%02X\n",
               rx_data.device_id, rx_data.temperature, rx_data.humidity, rx_data.flags);
    } else {
        printf("Error: The package is damaged!\n");
    }

    // 3. Protection check: corrupt 1 byte in the packet and try to unpack it again
    tx_buffer[3] ^= 0xFF; // Simulating interference on a UART line
    if (!unpack_data(tx_buffer, &rx_data)) {
        printf("Interference test passed: corrupted packet discarded!\n");
    }
    return 0;
}