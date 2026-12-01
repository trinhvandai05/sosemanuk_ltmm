#include "des.h"

int ma_hoa_des_cbc(const unsigned char ban_ro[], int do_dai_ro, const int khoa[64], const int iv[64], unsigned char ban_ma[], int in_trang_thai) {
    unsigned char dem_ro[1024];
    int tong_do_dai = them_dem_pkcs7(ban_ro, do_dai_ro, dem_ro);
    int so_khoi = tong_do_dai / 8;
    int truoc[64], khoi_m[64], dau_vao_des[64], khoi_c[64];
    int k, i;
    char hex_m[17], hex_truoc[17], hex_xor[17], hex_c[17];

    for (i = 0; i < 64; i++) {
        truoc[i] = iv[i];
    }

    if (in_trang_thai) {
        bit_sang_hex(iv, 64, hex_truoc);
        printf("\n=== MA HOA DES-CBC (%d khoi, do dai sau padding = %d byte) ===\n", so_khoi, tong_do_dai);
        printf("IV = %s\n", hex_truoc);
    }

    for (k = 0; k < so_khoi; k++) {
        bytes_sang_bit(&dem_ro[k * 8], 8, khoi_m);
        xor_mang(khoi_m, truoc, dau_vao_des, 64);

        if (in_trang_thai) {
            bit_sang_hex(khoi_m, 64, hex_m);
            bit_sang_hex(truoc, 64, hex_truoc);
            bit_sang_hex(dau_vao_des, 64, hex_xor);
            printf("\n-- Khoi M[%d] --\n", k);
            printf("  M[%d]        = %s\n", k, hex_m);
            printf("  %s  = %s\n", (k == 0) ? "IV        " : "C[truoc]  ", hex_truoc);
            printf("  M XOR truoc = %s\n", hex_xor);
        }

        ma_hoa_khoi_des(dau_vao_des, khoa, khoi_c, in_trang_thai);
        bit_sang_bytes(khoi_c, 64, &ban_ma[k * 8]);

        if (in_trang_thai) {
            bit_sang_hex(khoi_c, 64, hex_c);
            printf("  => C[%d]     = %s\n", k, hex_c);
        }

        for (i = 0; i < 64; i++) {
            truoc[i] = khoi_c[i];
        }
    }

    return tong_do_dai;
}
