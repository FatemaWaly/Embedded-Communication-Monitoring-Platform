#include "assert.h"
#include <stdio.h>
#include "../src/frame.h"


static int test_crc(void) {
    uint16_t res = crc16_ccitt((const uint8_t *)"123456789",  9);
    if (res != 0x29B1) {
        printf("FAIL");
        return 1;
    }

    printf("PASS");
    return 0;
}

static int test_encode_valid(void) {
    Frame f = {0};
    f.sensor_id = 1;
    f.type = SENSOR_TYPE_TEMP;
    f.length = 2;
    f.payload[0] = 0x00;
    f.payload[1] = 0xEB;

    uint8_t buf[64];
    size_t n = frame_encode(&f, buf, sizeof(buf));

    const uint8_t expected[] = {0xAA, 0x02, 0x01, 0x01, 0x00, 0xEB, 0x58, 0x4E};

    if (n != sizeof(expected)) {
        printf("FAIL test_encode_valid: returned %zu, expected 8\n", n);
        return 1;
    }

    for (size_t i=0; i <n; i++) {
        if (buf[i] != expected[i]) {
            printf("FAIL test_encode_valid: byte %zu is %02X, expected %02X\n",
            i, buf[i], expected[i]);
            return 1;
        }
    }

    printf("PASS test_encode: ");
    for (size_t i = 0; i < n; i++) {
        printf("%02X ", buf[i]);
    }
    printf("\n");
    return 0;
}

static int test_encode_oversized(void) {
    Frame f = {0};
    f.length = 40;  // more than FRAM_MAX_PAULOAD (32)

    uint8_t buf[64];
    size_t n = frame_encode(&f, buf, sizeof(buf));

    if (n!=0) {
        printf("FAIL test_encode_oversized: returned %zu, expected 0\n", n);
        return 1;
    }
    printf("PASS test_encode_oversized\n");
    return 0;
}

int main(void) {
    int failures = 0;
    failures += test_crc();
    failures += test_encode_valid();
    failures += test_encode_oversized();

    if (failures == 0) {
        printf("AALL tests passed\n");
    } else {
        printf("%d test(s) failed\n", failures);
    }
    return failures == 0 ? 0 : 1;
}

