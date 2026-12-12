#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    unsigned char input[4096];
    size_t size = fread(input, 1, sizeof(input), stdin);

    if (size < 6 || input[0] != 'H' || input[1] != 'Y' ||
        input[2] != 'B' || input[3] != 'R') {
        return 1;
    }

    uint16_t payload_length = (uint16_t)input[4] |
                              ((uint16_t)input[5] << 8);
    if (payload_length == 0 || payload_length > 0x1337) {
        return 1;
    }

    // Intentional bug fixture: the declared length is not checked against size.
    volatile unsigned char observed = input[6 + payload_length - 1];
    (void)observed;
    return 0;
}
