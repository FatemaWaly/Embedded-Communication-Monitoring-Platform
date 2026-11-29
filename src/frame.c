#include "frame.h"

uint16_t crc16_ccitt(const uint8_t *data, size_t len) {
    // standard starting value for crc
    uint16_t crc = 0xFFFF;
    size_t i;
    for (i = 0; i < len; i++) {
        uint8_t curr_byte = data[i];
        crc ^= curr_byte << 8;

        for (uint8_t j=0; j<8; j++) {
            if (crc & 0x8000) {
                crc = (crc << 1) ^ 0x1021;
            } else {
                crc <<= 1; 
            }
        }
    }

    return crc;

}