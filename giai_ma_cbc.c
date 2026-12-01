#include "des.h"

int giai_ma_des_cbc(const unsigned char ban_ma[], int do_dai_ma, const int khoa[64], const int iv[64], unsigned char ban_ro[], int in_trang_thai) {
    unsigned char dem_ro[1024];
    int so_khoi = do_dai_ma / 8;
    int truoc[64], khoi_c[64], giai_ma_tam[64], khoi_m[64];
    int k, i;
    char hex_c[17], hex_truoc[17], hex_m[17];

    if (do_dai_ma <= 0 || (do_dai_ma % 8) != 0) {
        return -1;
    }

    for (i = 0; i < 64; i++) {
        truoc[i] = iv[i];
    }

    if (in_trang_thai) {
        printf("\n=== GIAI MA DES-CBC (%d khoi) ===\n", so_khoi);
    }

    for (k = 0; k < so_khoi; k++) {
        bytes_sang_bit(&ban_ma[k * 8], 8, khoi_c);
        giai_ma_khoi_des(khoi_c, khoa, giai_ma_tam, in_trang_thai);
        xor_mang(giai_ma_tam, truoc, khoi_m, 64);
        bit_sang_bytes(khoi_m, 64, &dem_ro[k * 8]);

        if (in_trang_thai) {
            bit_sang_hex(khoi_c, 64, hex_c);
            bit_sang_hex(truoc, 64, hex_truoc);
            bit_sang_hex(khoi_m, 64, hex_m);
            printf("-- Khoi C[%d] = %s | %s = %s => M[%d] = %s\n",
                   k, hex_c, (k == 0) ? "IV" : "C[truoc]", hex_truoc, k, hex_m);
        }

        for (i = 0; i < 64; i++) {
            truoc[i] = khoi_c[i];
        }
    }

    return go_dem_pkcs7(dem_ro, do_dai_ma, ban_ro);
}
