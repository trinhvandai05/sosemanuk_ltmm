#ifndef DES_H
#define DES_H
// khai báo nhiều hàm dùng chung
#include <stdio.h>
#include <math.h>

extern int IP[64];
extern int FP[64];
extern int E[48];

extern const int P[32];
extern const int PC1[56];
extern const int PC2[48];
extern const int SO_BUOC_DICH[16];
extern const int S_BOXES[8][4][16];

void tao_bang_ip(int ip[64]);
void tao_bang_fp(const int ip[64], int fp[64]);
void tao_bang_e(int e[48]);

void hex_sang_bit(const char *hex, int bits[], int so_bit);
void bit_sang_hex(const int bits[], int so_bit, char *hex_out);
void bytes_sang_bit(const unsigned char bytes[], int so_byte, int bits[]);
void bit_sang_bytes(const int bits[], int so_bit, unsigned char bytes[]);

void xor_mang(const int a[], const int b[], int out[], int do_dai);
void hoan_vi(const int dau_vao[], const int bang[], int dau_ra[], int do_dai);
void dich_vong_trai(int mang[], int do_dai, int so_buoc);

void sinh_16_khoa_con(const int khoa_64[64], int khoa_con[16][48]);
void ham_feistel_f(const int nua_phai[32], const int khoa_48[48], int ket_qua[32]);

void ma_hoa_khoi_des(const int ban_ro[64], const int khoa[64], int ban_ma[64], int in_trang_thai);
void giai_ma_khoi_des(const int ban_ma[64], const int khoa[64], int ban_ro[64], int in_trang_thai);

int them_dem_pkcs7(const unsigned char dau_vao[], int do_dai, unsigned char dau_ra[]);
int go_dem_pkcs7(const unsigned char dau_vao[], int do_dai, unsigned char dau_ra[]);

int ma_hoa_des_cbc(const unsigned char ban_ro[], int do_dai_ro, const int khoa[64], const int iv[64], unsigned char ban_ma[], int in_trang_thai);
int giai_ma_des_cbc(const unsigned char ban_ma[], int do_dai_ma, const int khoa[64], const int iv[64], unsigned char ban_ro[], int in_trang_thai);

#endif
