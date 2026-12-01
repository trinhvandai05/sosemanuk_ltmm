#include "des.h"

// ham tu viet thay cho strcmp va memcmp (khong dung string.h)
static int so_sanh_chuoi(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

static int so_sanh_mang_byte(const unsigned char a[], const unsigned char b[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        if (a[i] != b[i]) return 0;
    }
    return 1;
}

static void in_hex_bytes(const unsigned char data[], int len) {
    int i;
    for (i = 0; i < len; i++) {
        printf("%02X", data[i]);
    }
}

static int test_tao_bang(void) {
    int i;
    tao_bang_ip(IP);
    tao_bang_fp(IP, FP);
    tao_bang_e(E);

    if (IP[0] != 58 || IP[31] != 8 || IP[32] != 57 || IP[63] != 7) {
        printf("[FAIL] tao_bang_ip\n");
        return 0;
    }
    for (i = 0; i < 64; i++) {
        if (FP[IP[i] - 1] != i + 1) {
            printf("[FAIL] tao_bang_fp\n");
            return 0;
        }
    }
    if (E[0] != 32 || E[5] != 5 || E[47] != 1) {
        printf("[FAIL] tao_bang_e\n");
        return 0;
    }
    printf("[PASS] test_tao_bang (IP, FP, E)\n");
    return 1;
}

static int test_chuyen_doi(void) {
    int bits[64];
    unsigned char bytes[8];
    char hex_out[17];

    hex_sang_bit("0123456789ABCDEF", bits, 64);
    bit_sang_hex(bits, 64, hex_out);
    if (!so_sanh_chuoi(hex_out, "0123456789ABCDEF")) {
        printf("[FAIL] hex_sang_bit / bit_sang_hex\n");
        return 0;
    }

    bit_sang_bytes(bits, 64, bytes);
    if (bytes[0] != 0x01 || bytes[7] != 0xEF) {
        printf("[FAIL] bit_sang_bytes\n");
        return 0;
    }

    bytes_sang_bit(bytes, 8, bits);
    bit_sang_hex(bits, 64, hex_out);
    if (!so_sanh_chuoi(hex_out, "0123456789ABCDEF")) {
        printf("[FAIL] bytes_sang_bit\n");
        return 0;
    }

    printf("[PASS] test_chuyen_doi (hex_sang_bit, bit_sang_hex, bytes_sang_bit, bit_sang_bytes)\n");
    return 1;
}

static int test_xor_va_hoan_vi(void) {
    int a[4] = {1, 0, 1, 0};
    int b[4] = {1, 1, 0, 0};
    int out[4];
    int bang[4] = {4, 3, 2, 1};
    int hv[4];

    xor_mang(a, b, out, 4);
    if (out[0] != 0 || out[1] != 1 || out[2] != 1 || out[3] != 0) {
        printf("[FAIL] xor_mang\n");
        return 0;
    }

    hoan_vi(a, bang, hv, 4);
    if (hv[0] != 0 || hv[1] != 1 || hv[2] != 0 || hv[3] != 1) {
        printf("[FAIL] hoan_vi\n");
        return 0;
    }

    printf("[PASS] test_xor_va_hoan_vi\n");
    return 1;
}

static int test_dich_vong_trai(void) {
    int mang[4] = {1, 0, 1, 1};
    dich_vong_trai(mang, 4, 1);
    if (mang[0] != 0 || mang[1] != 1 || mang[2] != 1 || mang[3] != 1) {
        printf("[FAIL] dich_vong_trai (1 buoc)\n");
        return 0;
    }
    dich_vong_trai(mang, 4, 2);
    if (mang[0] != 1 || mang[1] != 1 || mang[2] != 0 || mang[3] != 1) {
        printf("[FAIL] dich_vong_trai (2 buoc)\n");
        return 0;
    }
    printf("[PASS] test_dich_vong_trai\n");
    return 1;
}

static int test_sinh_khoa_con(void) {
    int khoa[64];
    int khoa_con[16][48];
    char hex_k[13];

    hex_sang_bit("133457799BBCDFF1", khoa, 64);
    sinh_16_khoa_con(khoa, khoa_con);

    bit_sang_hex(khoa_con[0], 48, hex_k);
    if (!so_sanh_chuoi(hex_k, "1B02EFFC7072")) {
        printf("[FAIL] sinh_16_khoa_con K1 = %s\n", hex_k);
        return 0;
    }

    bit_sang_hex(khoa_con[15], 48, hex_k);
    if (!so_sanh_chuoi(hex_k, "CB3D8B0E17F5")) {
        printf("[FAIL] sinh_16_khoa_con K16 = %s\n", hex_k);
        return 0;
    }

    printf("[PASS] test_sinh_khoa_con (K1 = 1B02EFFC7072, K16 = CB3D8B0E17F5)\n");
    return 1;
}

static int test_ham_f(void) {
    int r0[32], k1[48], f_out[32];
    char hex_f[9];

    hex_sang_bit("F0AAF0AA", r0, 32);
    hex_sang_bit("1B02EFFC7072", k1, 48);
    ham_feistel_f(r0, k1, f_out);
    bit_sang_hex(f_out, 32, hex_f);

    if (!so_sanh_chuoi(hex_f, "234AA9BB")) {
        printf("[FAIL] ham_feistel_f = %s\n", hex_f);
        return 0;
    }
    printf("[PASS] test_ham_f (F(R0, K1) = %s)\n", hex_f);
    return 1;
}

static int test_des_1_khoi(void) {
    int p[64], k[64], c[64], p_giai[64];
    char hex_c[17], hex_p[17];

    hex_sang_bit("0123456789ABCDEF", p, 64);
    hex_sang_bit("133457799BBCDFF1", k, 64);

    printf("\n--- TEST DES 1 KHOI CHUAN NIST (IN TUNG TRANG THAI) ---\n");
    ma_hoa_khoi_des(p, k, c, 1);
    bit_sang_hex(c, 64, hex_c);

    if (!so_sanh_chuoi(hex_c, "85E813540F0AB405")) {
        printf("[FAIL] ma_hoa_khoi_des ra %s\n", hex_c);
        return 0;
    }

    giai_ma_khoi_des(c, k, p_giai, 0);
    bit_sang_hex(p_giai, 64, hex_p);
    if (!so_sanh_chuoi(hex_p, "0123456789ABCDEF")) {
        printf("[FAIL] giai_ma_khoi_des ra %s\n", hex_p);
        return 0;
    }

    printf("[PASS] test_des_1_khoi (Ma hoa & Giai ma khop NIST)\n");
    return 1;
}

static int test_pkcs7(void) {
    unsigned char in1[5] = {'H', 'E', 'L', 'L', 'O'};
    unsigned char out1[16], rec1[16];
    int len_pad, len_rec;

    len_pad = them_dem_pkcs7(in1, 5, out1);
    if (len_pad != 8 || out1[5] != 3 || out1[6] != 3 || out1[7] != 3) {
        printf("[FAIL] them_dem_pkcs7\n");
        return 0;
    }

    len_rec = go_dem_pkcs7(out1, len_pad, rec1);
    if (len_rec != 5 || !so_sanh_mang_byte(in1, rec1, 5)) {
        printf("[FAIL] go_dem_pkcs7\n");
        return 0;
    }

    // truong hop chia het cho 8: phai them 1 khoi dem gia 8 byte 0x08
    unsigned char in2[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    unsigned char out2[16];
    len_pad = them_dem_pkcs7(in2, 8, out2);
    if (len_pad != 16 || out2[8] != 8 || out2[15] != 8) {
        printf("[FAIL] them_dem_pkcs7 (khoi dem gia)\n");
        return 0;
    }

    printf("[PASS] test_pkcs7 (them_dem_pkcs7 & go_dem_pkcs7)\n");
    return 1;
}

static int test_des_cbc(void) {
    const unsigned char ban_ro[] = "Xin chao LTMM! DES CBC";
    int do_dai_ro = 22;
    int khoa[64], iv[64];
    unsigned char ban_ma[64];
    unsigned char giai_ma[64];
    int do_dai_ma, do_dai_giai;
    int i;

    hex_sang_bit("133457799BBCDFF1", khoa, 64);
    hex_sang_bit("0123456789ABCDEF", iv, 64);

    printf("\n--- TEST DES CHE DO CBC (NHIEU KHOI, IN TUNG TRANG THAI) ---\n");
    printf("Chuoi dau vao (%d byte): \"%s\"\n", do_dai_ro, ban_ro);
    printf("Dang hex: ");
    in_hex_bytes(ban_ro, do_dai_ro);
    printf("\n");

    do_dai_ma = ma_hoa_des_cbc(ban_ro, do_dai_ro, khoa, iv, ban_ma, 1);

    printf("\nBan ma CBC (%d byte): ", do_dai_ma);
    in_hex_bytes(ban_ma, do_dai_ma);
    printf("\n");

    do_dai_giai = giai_ma_des_cbc(ban_ma, do_dai_ma, khoa, iv, giai_ma, 1);
    giai_ma[do_dai_giai] = '\0';

    printf("Chuoi giai ma CBC (%d byte): \"%s\"\n", do_dai_giai, giai_ma);

    if (do_dai_giai != do_dai_ro) {
        printf("[FAIL] Do dai giai ma khong khop (%d != %d)\n", do_dai_giai, do_dai_ro);
        return 0;
    }
    for (i = 0; i < do_dai_ro; i++) {
        if (ban_ro[i] != giai_ma[i]) {
            printf("[FAIL] Du lieu giai ma sai tai byte %d\n", i);
            return 0;
        }
    }

    printf("[PASS] test_des_cbc\n");
    return 1;
}

static int nhap_hex_64(const char *loi_nhac, char hex[18], int bits[64]) {
    int do_dai = 0, i;
    char c;

    printf("%s", loi_nhac);
    fflush(stdout);
    if (fgets(hex, 18, stdin) == NULL) {
        printf("Khong doc duoc du lieu.\n");
        return 0;
    }

    while (hex[do_dai] != '\0') {
        do_dai++;
    }
    if (do_dai > 0 && hex[do_dai - 1] == '\n') {
        hex[--do_dai] = '\0';
    }
    if (do_dai > 0 && hex[do_dai - 1] == '\r') {
        hex[--do_dai] = '\0';
    }
    if (do_dai != 16) {
        printf("Can nhap dung 16 ky tu hex (64 bit).\n");
        return 0;
    }

    for (i = 0; i < do_dai; i++) {
        c = hex[i];
        if (!((c >= '0' && c <= '9') ||
              (c >= 'A' && c <= 'F') ||
              (c >= 'a' && c <= 'f'))) {
            printf("Du lieu khong hop le, chi nhap ky tu hex 0-9, A-F.\n");
            return 0;
        }
    }

    hex_sang_bit(hex, bits, 64);
    return 1;
}

static int chay_du_lieu_nhap(void) {
    char ban_ro[1018];
    unsigned char ban_ro_bytes[1016];
    unsigned char ban_ma[1024];
    unsigned char ban_giai_ma[1017];
    int khoa[64], iv[64];
    int do_dai_ro = 0, do_dai_ma, do_dai_giai, i;
    char hex_khoa[18], hex_iv[18];

    printf("\nNhap noi dung muon ma hoa (toi da 1016 byte): ");
    fflush(stdout);
    if (fgets(ban_ro, sizeof(ban_ro), stdin) == NULL) {
        printf("Khong doc duoc noi dung.\n");
        return 0;
    }

    while (ban_ro[do_dai_ro] != '\0') {
        do_dai_ro++;
    }
    if (do_dai_ro > 0 && ban_ro[do_dai_ro - 1] == '\n') {
        ban_ro[--do_dai_ro] = '\0';
    }
    if (do_dai_ro > 0 && ban_ro[do_dai_ro - 1] == '\r') {
        ban_ro[--do_dai_ro] = '\0';
    }
    if (do_dai_ro > 1016) {
        printf("Noi dung dai qua, vui long nhap toi da 1016 byte.\n");
        return 0;
    }

    for (i = 0; i < do_dai_ro; i++) {
        ban_ro_bytes[i] = (unsigned char)ban_ro[i];
    }

    if (!nhap_hex_64("Nhap khoa DES (16 ky tu hex): ", hex_khoa, khoa)) {
        return 0;
    }
    if (!nhap_hex_64("Nhap IV (16 ky tu hex): ", hex_iv, iv)) {
        return 0;
    }

    bit_sang_hex(khoa, 64, hex_khoa);
    bit_sang_hex(iv, 64, hex_iv);

    printf("\nKhoa dang dung: %s\n", hex_khoa);
    printf("IV dang dung:   %s\n", hex_iv);
    printf("\n=== BAT DAU MA HOA ===\n");
    do_dai_ma = ma_hoa_des_cbc(ban_ro_bytes, do_dai_ro, khoa, iv, ban_ma, 1);

    printf("\nBan ma (%d byte): ", do_dai_ma);
    in_hex_bytes(ban_ma, do_dai_ma);
    printf("\n\n=== BAT DAU GIAI MA ===\n");
    do_dai_giai = giai_ma_des_cbc(ban_ma, do_dai_ma, khoa, iv, ban_giai_ma, 1);
    if (do_dai_giai < 0) {
        printf("Giai ma that bai.\n");
        return 0;
    }

    ban_giai_ma[do_dai_giai] = '\0';
    printf("\nNoi dung giai ma (%d byte): \"%s\"\n", do_dai_giai, ban_giai_ma);
    return 1;
}

int main(void) {
    int pass = 1;

    printf("==================================================\n");
    printf("KIEM THU TUNG HAM VA DES-CBC (NGON NGU C)\n");
    printf("==================================================\n\n");

    if (!test_tao_bang()) pass = 0;
    if (!test_chuyen_doi()) pass = 0;
    if (!test_xor_va_hoan_vi()) pass = 0;
    if (!test_dich_vong_trai()) pass = 0;
    if (!test_sinh_khoa_con()) pass = 0;
    if (!test_ham_f()) pass = 0;
    if (!test_pkcs7()) pass = 0;
    if (!test_des_1_khoi()) pass = 0;
    if (!test_des_cbc()) pass = 0;

    printf("\n==================================================\n");
    if (pass) {
        printf("KET QUA: TAT CA CAC TEST DEU PASS!\n");
    } else {
        printf("KET QUA: CO TEST BI FAIL!\n");
    }
    printf("==================================================\n");

    if (!chay_du_lieu_nhap()) {
        return 1;
    }

    return pass ? 0 : 1;
}
