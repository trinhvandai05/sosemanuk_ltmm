#include "des.h"

void hoan_vi(const int dau_vao[], const int bang[], int dau_ra[], int do_dai) {
    int i;
    int tam[64];
    for (i = 0; i < do_dai; i++) {
        tam[i] = dau_vao[bang[i] - 1];
    }
    for (i = 0; i < do_dai; i++) {
        dau_ra[i] = tam[i];
    }
}
