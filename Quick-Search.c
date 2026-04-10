#include <stdio.h>
#include <string.h>

#define ASIZE 256

/* Tiền xử lý: xây dựng bảng Quick Search shift */
void preQsBc(char *x, int m, int qsBc[]) {
    int i;

    /* Khởi tạo: nếu ký tự không xuất hiện, shift = m+1 */
    for (i = 0; i < ASIZE; ++i)
        qsBc[i] = m + 1;

    /* Với mỗi ký tự xuất hiện, shift = m - i */
    for (i = 0; i < m; ++i)
        qsBc[(unsigned char)x[i]] = m - i;
}

/* Tìm kiếm theo Quick Search */
void QS(char *x, int m, char *y, int n) {
    int j;
    int qsBc[ASIZE];

    /* Tiền xử lý */
    preQsBc(x, m, qsBc);

    /* Tìm kiếm */
    j = 0;
    while (j <= n - m) {
        /* So sánh toàn bộ mẫu với đoạn văn bản hiện tại */
        if (memcmp(x, y + j, m) == 0)
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);

        /* Dịch chuyển dựa trên ký tự NGAY SAU cửa sổ */
        j += qsBc[(unsigned char)y[j + m]];
    }
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);

    printf("Mẫu (x): %s (độ dài %d)\n", x, m);
    printf("Văn bản (y): %s (độ dài %d)\n\n", y, n);

    QS(x, m, y, n);

    return 0;
}