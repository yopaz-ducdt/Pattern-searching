#include <stdio.h>
#include <string.h>

#define ASIZE 256

/* Tiền xử lý bảng Berry-Ravindran (2 ký tự sau cửa sổ) */
void preBrBc(char *x, int m, int brBc[ASIZE][ASIZE]) {
    int a, b, i;

    /* Khởi tạo: mặc định shift = m+2 */
    for (a = 0; a < ASIZE; ++a)
        for (b = 0; b < ASIZE; ++b)
            brBc[a][b] = m + 2;

    /* Với mọi a, cặp (a, x[0]) có shift = m+1 */
    for (a = 0; a < ASIZE; ++a)
        brBc[a][(unsigned char)x[0]] = m + 1;

    /* Các cặp xuất hiện trong mẫu */
    for (i = 0; i < m - 1; ++i)
        brBc[(unsigned char)x[i]][(unsigned char)x[i + 1]] = m - i;

    /* Với mọi a, cặp (x[m-1], a) có shift = 1 */
    for (a = 0; a < ASIZE; ++a)
        brBc[(unsigned char)x[m - 1]][a] = 1;
}

/* Tìm kiếm theo Berry-Ravindran */
void BR(char *x, int m, char *y, int n) {
    int j;
    int brBc[ASIZE][ASIZE];

    /* Tiền xử lý */
    preBrBc(x, m, brBc);

    /* Thêm ký tự null để tránh tràn */
    /* Tìm kiếm */
    j = 0;
    while (j <= n - m) {
        /* So sánh toàn bộ mẫu */
        if (memcmp(x, y + j, m) == 0)
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);

        /* Dịch chuyển dựa trên 2 ký tự ngay sau cửa sổ */
        j += brBc[(unsigned char)y[j + m]][(unsigned char)y[j + m + 1]];
    }
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);

    printf("Mẫu (x): %s (độ dài %d)\n", x, m);
    printf("Văn bản (y): %s (độ dài %d)\n\n", y, n);

    BR(x, m, y, n);

    return 0;
}