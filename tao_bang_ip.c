#include "des.h"

void tao_bang_ip(int ip[64]) {
    int idx = 0;
    int i, j;

    // 4 hang dau (0 den 3)
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            ip[idx++] = 58 + 2*i - 8*j;
        }
    }

    // 4 hang sau (4 den 7)
    for (i = 4; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            ip[idx++] = 57 + 2*(i - 4) - 8*j;
        }
    }
}
