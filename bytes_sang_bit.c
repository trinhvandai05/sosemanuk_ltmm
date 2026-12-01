#include "des.h"

void bytes_sang_bit(const unsigned char bytes[], int so_byte, int bits[]) {
    int i, k;
    for (i = 0; i < so_byte; i++) {
        for (k = 0; k < 8; k++) {
            bits[i*8 + k] = (bytes[i] >> (7 - k)) & 1;
        }
    }
}
