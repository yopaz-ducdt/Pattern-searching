#include <stdio.h>
#include <string.h>

#define ASIZE 256

/* Tiền xử lý bảng bad-character shift */
void preBmBc(char *x, int m, int bmBc[]) {
    int i;
    for (i = 0; i < ASIZE; ++i)
        bmBc[i] = m;
    for (i = 0; i < m - 1; ++i)
        bmBc[(unsigned char)x[i]] = m - i - 1;
}

/* Tìm kiếm theo Tuned Boyer-Moore */
void TUNEDBM(char *x, int m, char *y, int n) {
    int j, k, shift;
    int bmBc[ASIZE];

    /* Tiền xử lý */
    preBmBc(x, m, bmBc);
    shift = bmBc[(unsigned char)x[m - 1]];
    bmBc[(unsigned char)x[m - 1]] = 0;

    /* Thêm sentinel: m ký tự x[m-1] vào cuối văn bản */
    /* Lưu ý: Trong thực tế cần cấp phát bộ nhớ đủ lớn cho y */

    /* Tìm kiếm */
    j = 0;
    while (j < n) {
        /* 3 bước dịch liên tiếp không so sánh */
        k = bmBc[(unsigned char)y[j + m - 1]];
        while (k != 0) {
            j += k;
            k = bmBc[(unsigned char)y[j + m - 1]];
            j += k;
            k = bmBc[(unsigned char)y[j + m - 1]];
            j += k;
            k = bmBc[(unsigned char)y[j + m - 1]];
        }

        /* Kiểm tra m-1 ký tự đầu */
        if (memcmp(x, y + j, m - 1) == 0 && j < n)
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);

        /* Dịch chuyển */
        j += shift;
    }
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);

    printf("Mẫu (x): %s (độ dài %d)\n", x, m);
    printf("Văn bản (y): %s (độ dài %d)\n\n", y, n);

    TUNEDBM(x, m, y, n);

    return 0;
}