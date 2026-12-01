#include "des.h"

int go_dem_pkcs7(const unsigned char dau_vao[], int do_dai, unsigned char dau_ra[]) {
    int pad, i;

    if (do_dai <= 0 || (do_dai % 8) != 0) {
        return -1;
    }

    pad = dau_vao[do_dai - 1];
    if (pad < 1 || pad > 8) {
        return -1;
    }

    for (i = do_dai - pad; i < do_dai; i++) {
        if (dau_vao[i] != pad) {
            return -1;
        }
    }

    for (i = 0; i < do_dai - pad; i++) {
        dau_ra[i] = dau_vao[i];
    }

    return do_dai - pad;
}
