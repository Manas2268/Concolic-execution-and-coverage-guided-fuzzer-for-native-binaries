#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {
    unsigned char input[512];
    size_t size = fread(input, 1, sizeof(input), stdin);
    if (size < 3) {
        return 1;
    }

    size_t payload_length = input[0];
    if (payload_length == 0 || size != payload_length + 2) {
        return 1;
    }

    unsigned char checksum = 0;
    for (size_t i = 0; i < payload_length; i++) {
        checksum ^= input[i + 2];
    }
    if (checksum != input[1]) {
        return 1;
    }

    // Intentional bug fixture: accepted payloads can exceed this destination.
    volatile unsigned char destination[16];
    for (size_t i = 0; i < payload_length; i++) {
        destination[i] = input[i + 2];
    }
    return 0;
}
