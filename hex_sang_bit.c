#include "des.h"

void hex_sang_bit(const char *hex, int bits[], int so_bit) {
    int so_ky_tu = so_bit / 4;
    int i, k, val;
    char c;

    for (i = 0; i < so_ky_tu; i++) {
        c = hex[i];
        // Chuyển ký tự hex sang giá trị số nguyên
        if (c >= '0' && c <= '9') {
            val = c - '0';
        } else if (c >= 'A' && c <= 'F') {
            val = c - 'A' + 10;
        } else if (c >= 'a' && c <= 'f') {
            val = c - 'a' + 10;
        } else {
            val = 0;
        }

        for (k = 0; k < 4; k++) {
            bits[i*4 + k] = (val >> (3 - k)) & 1;
            // bits[i*4 + k] được xác định bằng cách dịch bit của val sang phải (3 - k) vị trí và lấy bit cuối cùng bằng phép AND với 1
            // ví dụ val = 11 = 1011 , k = 0 , 0001 , k=1 , 0010 , k=2 , 0101 , k=3 , 1011 chỉ lấy bit cuối cùng
        }
    }
}
