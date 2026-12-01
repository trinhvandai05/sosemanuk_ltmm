#include "des.h"

void sinh_16_khoa_con(const int khoa_64[64], int khoa_con[16][48]) {
    int khoa_56[56];
    int C[28], D[28], CD[56];
    int r, i;

    hoan_vi(khoa_64, PC1, khoa_56, 56);

    for (i = 0; i < 28; i++) {
        C[i] = khoa_56[i];
        D[i] = khoa_56[i + 28];
    }

    for (r = 0; r < 16; r++) {
        dich_vong_trai(C, 28, SO_BUOC_DICH[r]);
        dich_vong_trai(D, 28, SO_BUOC_DICH[r]);

        for (i = 0; i < 28; i++) {
            CD[i] = C[i];
            CD[i + 28] = D[i];
        }

        hoan_vi(CD, PC2, khoa_con[r], 48);
    }
}
