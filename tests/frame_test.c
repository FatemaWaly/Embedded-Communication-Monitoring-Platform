#include "assert.h"
#include <stdio.h>
#include "../src/frame.h"

int main(void) {
    uint16_t res = crc16_ccitt((const uint8_t *)"123456789",  9);
    if (res == 0x29B1) {
        printf("PASS");
    } else {
        printf("FAIL");
    }

    return 1;
}

