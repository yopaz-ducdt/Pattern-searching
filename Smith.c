#include <stdio.h>
#include <string.h>

#define ASIZE 256

/* Tiền xử lý bảng bad-character shift (giống Horspool) */
void preBmBc(char *x, int m, int bmBc[]) {
    int i;
    for (i = 0; i < ASIZE; ++i)
        bmBc[i] = m;
    for (i = 0; i < m - 1; ++i)
        bmBc[(unsigned char)x[i]] = m - i - 1;
}

/* Tiền xử lý bảng Quick Search shift */
void preQsBc(char *x, int m, int qsBc[]) {
    int i;
    for (i = 0; i < ASIZE; ++i)
        qsBc[i] = m + 1;
    for (i = 0; i < m; ++i)
        qsBc[(unsigned char)x[i]] = m - i;
}

/* Hàm tìm max */
int MAX(int a, int b) { return (a > b) ? a : b; }

/* Tìm kiếm theo Smith */
void SMITH(char *x, int m, char *y, int n) {
    int j;
    int bmBc[ASIZE];
    int qsBc[ASIZE];

    /* Tiền xử lý */
    preBmBc(x, m, bmBc);
    preQsBc(x, m, qsBc);

    /* Tìm kiếm */
    j = 0;
    while (j <= n - m) {
        /* So sánh toàn bộ mẫu */
        if (memcmp(x, y + j, m) == 0)
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);

        /* Dịch chuyển: lấy giá trị lớn nhất giữa hai cách tính */
        j += MAX(bmBc[(unsigned char)y[j + m - 1]],
                 qsBc[(unsigned char)y[j + m]]);
    }
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);

    printf("Mẫu (x): %s (độ dài %d)\n", x, m);
    printf("Văn bản (y): %s (độ dài %d)\n\n", y, n);

    SMITH(x, m, y, n);

    return 0;
}