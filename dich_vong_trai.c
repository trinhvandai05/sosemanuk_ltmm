#include "des.h"

void dich_vong_trai(int mang[], int do_dai, int so_buoc) {
    int i;
    int tam[64];

    for (i = 0; i < do_dai; i++) {
        tam[i] = mang[(i + so_buoc) % do_dai];
    }
    for (i = 0; i < do_dai; i++) {
        mang[i] = tam[i];
    }
}
