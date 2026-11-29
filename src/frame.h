#ifndef FRAME_H
#define FRAME_H

#include <stdint.h>
#include <stddef.h>

// Constants
#define FRAME_START_BYTE 0xAA
#define FRAME_MAX_PAYLOAD 32

// Sensor type codes
#define SENSOR_TYPE_TEMP 1
#define SENSOR_TYPE_HUMID 2
#define FRAME_OVERHEAD 6u

// One decoded frame
typedef struct {
    uint8_t sensor_id;
    uint8_t type;
    uint8_t length;
    uint8_t payload[FRAME_MAX_PAYLOAD];
} Frame;

// Encoder: builds a full frame into `out`
// Returns the number of bytes written or 0 if it doesn't fit
size_t frame_encode(const Frame *frame, uint8_t *out, size_t out_size);

// CRC
uint16_t crc16_ccitt(const uint8_t *data, size_t len);

#endif 