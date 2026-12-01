#include "des.h"

void tao_bang_fp(const int ip[64], int fp[64]) {
    int i;
    // FP la hoan vi nguoc cua IP
    for (i = 0; i < 64; i++) {
        fp[ip[i] - 1] = i + 1; 
        // giá trị fp[] được xác định bằng cách lấy chỉ số của ip[i] - 1 và gán giá trị i + 1 vào vị trí đó trong fp[]
    }
}
