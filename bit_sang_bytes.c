#include "des.h"

void bit_sang_bytes(const int bits[], int so_bit, unsigned char bytes[]) {
    int so_byte = so_bit / 8;
    int i, k, val;

    for (i = 0; i < so_byte; i++) {
        val = 0;
        for (k = 0; k < 8; k++) {
            val += bits[i*8 + k] * (int)(pow(2.0, 7 - k) + 0.5);
        }
        bytes[i] = (unsigned char)val;
    }
}
