#include "des.h"

void xor_mang(const int a[], const int b[], int out[], int do_dai) {
    int i;
    for (i = 0; i < do_dai; i++) {
        out[i] = a[i] ^ b[i];
    }
}
