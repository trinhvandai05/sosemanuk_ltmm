#include "des.h"
// mở rộng R lên 48 bit để XOR được với khoá con 48 bit
void tao_bang_e(int e[48]) {
    int idx = 0;
    int hang, cot;

    for (hang = 0; hang < 8; hang++) {
        if (hang == 0) {
            e[idx++] = 32;
        } else {
            e[idx++] = 4*hang;
        }

        for (cot = 1; cot <= 4; cot++) {
            e[idx++] = 4*hang + cot;
        }

        if (hang == 7) {
            e[idx++] = 1;
        } else {
            e[idx++] = 4*hang + 5;
        }
    }
}
