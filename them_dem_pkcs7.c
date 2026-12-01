#include "des.h"

int them_dem_pkcs7(const unsigned char dau_vao[], int do_dai, unsigned char dau_ra[]) {
    int pad = 8 - (do_dai % 8);
    int tong_do_dai = do_dai + pad;
    int i;

    for (i = 0; i < do_dai; i++) {
        dau_ra[i] = dau_vao[i];
    }
    for (i = do_dai; i < tong_do_dai; i++) {
        dau_ra[i] = (unsigned char)pad;
    }

    return tong_do_dai;
}
