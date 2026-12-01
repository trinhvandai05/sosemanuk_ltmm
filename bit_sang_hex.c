#include "des.h"

void bit_sang_hex(const int bits[], int so_bit, char *hex_out) {
    int so_ky_tu = so_bit / 4;
    int i, k, val;
    const char *bang_hex = "0123456789ABCDEF";

    for (i = 0; i < so_ky_tu; i++) {
        val = 0;
        for (k = 0; k < 4; k++) {
            val += bits[i*4 + k] * (int)(pow(2.0, 3 - k) + 0.5);
            // đếm trọng số từng bit trong nhóm 4 bit để tính giá trị thập phân của ký tự hex
        }
        hex_out[i] = bang_hex[val];
    }
    hex_out[so_ky_tu] = '\0';
}
