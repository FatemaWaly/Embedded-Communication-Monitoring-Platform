#include "frame.h"
#include <string.h>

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

size_t frame_encode(const Frame *frame, uint8_t *out, size_t out_size) {
    if (frame == NULL || out == NULL) return 0;
    if (frame->length > FRAME_MAX_PAYLOAD) return 0;
    if (out_size < FRAME_OVERHEAD + frame->length) return 0;

    out[0] = FRAME_START_BYTE;
    out[1] = frame->length;
    out[2] = frame->sensor_id;
    out[3] = frame->type;

    memcpy(&out[4], frame->payload, frame->length);

    uint16_t crc_res = crc16_ccitt(&out[1], 3 + frame->length); 

    out[4 + frame->length] = crc_res >> 8;
    out[5 + frame->length] = crc_res & 0xFF;

    return FRAME_OVERHEAD + frame->length;
}