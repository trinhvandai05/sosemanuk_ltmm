#include "des.h"

void ham_feistel_f(const int nua_phai[32], const int khoa_48[48], int ket_qua[32]) {
    int R_48[48];
    int R_xor_K[48];
    int dau_ra_sbox[32];
    int i, k, hang, cot, gia_tri;

    if (E[0] == 0) {
        tao_bang_e(E);
    }

    // 1. mo rong R len 48 bit qua bang E
    hoan_vi(nua_phai, E, R_48, 48);

    // 2. XOR voi khoa con 48 bit
    xor_mang(R_48, khoa_48, R_xor_K, 48);

    // 3. qua 8 hop S-box
    for (i = 0; i < 8; i++) {
        int *khoi = &R_xor_K[i * 6];
        hang = (khoi[0] << 1) | khoi[5];
        cot = (khoi[1] << 3) | (khoi[2] << 2) | (khoi[3] << 1) | khoi[4];
        gia_tri = S_BOXES[i][hang][cot];

        for (k = 0; k < 4; k++) {
            dau_ra_sbox[i*4 + k] = (gia_tri >> (3 - k)) & 1;
        }
    }

    // 4. hoan vi P
    hoan_vi(dau_ra_sbox, P, ket_qua, 32);
}
