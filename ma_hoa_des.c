#include "des.h"

void ma_hoa_khoi_des(const int ban_ro[64], const int khoa[64], int ban_ma[64], int in_trang_thai) {
    int khoa_con[16][48];
    int khoi_ip[64];
    int L[32], R[32], L_moi[32], R_moi[32], f_ra[32];
    int ghep_nguoc[64];
    int r, i;
    char hex_buf1[17], hex_buf2[17], hex_k[13];

    if (IP[0] == 0) tao_bang_ip(IP);
    if (FP[0] == 0) tao_bang_fp(IP, FP);

    if (in_trang_thai) {
        bit_sang_hex(ban_ro, 64, hex_buf1);
        bit_sang_hex(khoa, 64, hex_buf2);
        printf("  [DES Ma hoa] Ban ro = %s | Khoa = %s\n", hex_buf1, hex_buf2);
    }

    sinh_16_khoa_con(khoa, khoa_con);
    hoan_vi(ban_ro, IP, khoi_ip, 64);

    for (i = 0; i < 32; i++) {
        L[i] = khoi_ip[i];
        R[i] = khoi_ip[i + 32];
    }

    if (in_trang_thai) {
        bit_sang_hex(L, 32, hex_buf1);
        bit_sang_hex(R, 32, hex_buf2);
        printf("  Sau IP:  L00 = %s, R00 = %s\n", hex_buf1, hex_buf2);
    }

    for (r = 0; r < 16; r++) {
        for (i = 0; i < 32; i++) {
            L_moi[i] = R[i];
        }
        ham_feistel_f(R, khoa_con[r], f_ra);
        xor_mang(L, f_ra, R_moi, 32);

        for (i = 0; i < 32; i++) {
            L[i] = L_moi[i];
            R[i] = R_moi[i];
        }

        if (in_trang_thai) {
            bit_sang_hex(khoa_con[r], 48, hex_k);
            bit_sang_hex(L, 32, hex_buf1);
            bit_sang_hex(R, 32, hex_buf2);
            printf("  Vong %2d: K%02d = %s | L%02d = %s, R%02d = %s\n", r + 1, r + 1, hex_k, r + 1, hex_buf1, r + 1, hex_buf2);
        }
    }

    // doi cho R16 ghep truoc L16
    for (i = 0; i < 32; i++) {
        ghep_nguoc[i] = R[i];
        ghep_nguoc[i + 32] = L[i];
    }

    hoan_vi(ghep_nguoc, FP, ban_ma, 64);

    if (in_trang_thai) {
        bit_sang_hex(ban_ma, 64, hex_buf1);
        printf("  Sau FP (Ban ma): %s\n", hex_buf1);
    }
}
