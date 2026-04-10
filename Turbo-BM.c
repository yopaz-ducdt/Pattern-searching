#include <stdio.h>
#include <string.h>
#include <limits.h>

#define ASIZE 256
#define XSIZE 100

/* Hàm tiền xử lý bad-character shift (giống Horspool/Boyer-Moore) */
void preBmBc(char *x, int m, int bmBc[]) {
    int i;
    for (i = 0; i < ASIZE; ++i)
        bmBc[i] = m;
    for (i = 0; i < m - 1; ++i)
        bmBc[(unsigned char)x[i]] = m - i - 1;
}

/* Hàm tính bảng suffixes (độ dài hậu tố chung) */
void suffixes(char *x, int m, int *suff) {
    int f, g, i;

    suff[m - 1] = m;
    g = m - 1;
    for (i = m - 2; i >= 0; --i) {
        if (i > g && suff[i + m - 1 - f] < i - g)
            suff[i] = suff[i + m - 1 - f];
        else {
            if (i < g)
                g = i;
            f = i;
            while (g >= 0 && x[g] == x[g + m - 1 - f])
                --g;
            suff[i] = f - g;
        }
    }
}

/* Tiền xử lý good-suffix shift */
void preBmGs(char *x, int m, int bmGs[]) {
    int i, j, suff[XSIZE];

    suffixes(x, m, suff);

    /* Khởi tạo */
    for (i = 0; i < m; ++i)
        bmGs[i] = m;

    /* Trường hợp 2: border của hậu tố */
    j = 0;
    for (i = m - 1; i >= -1; --i) {
        if (i == -1 || suff[i] == i + 1) {
            for (; j < m - 1 - i; ++j)
                if (bmGs[j] == m)
                    bmGs[j] = m - 1 - i;
        }
    }

    /* Trường hợp 1: sự xuất hiện của hậu tố */
    for (i = 0; i <= m - 2; ++i)
        bmGs[m - 1 - suff[i]] = m - 1 - i;
}

/* Hàm tìm max */
int MAX(int a, int b) { return (a > b) ? a : b; }
int MIN(int a, int b) { return (a < b) ? a : b; }

/* Tìm kiếm theo Turbo BM */
void TBM(char *x, int m, char *y, int n) {
    int bcShift, i, j, shift, u, v, turboShift;
    int bmGs[XSIZE], bmBc[ASIZE];

    /* Tiền xử lý */
    preBmGs(x, m, bmGs);
    preBmBc(x, m, bmBc);

    /* Tìm kiếm */
    j = u = 0;
    shift = m;
    while (j <= n - m) {
        i = m - 1;
        /* So sánh từ phải sang trái */
        while (i >= 0 && x[i] == y[i + j]) {
            --i;
            /* Turbo shift: nhảy qua đoạn đã biết */
            if (u != 0 && i == m - 1 - shift)
                i -= u;
        }

        if (i < 0) {  /* Tìm thấy mẫu */
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);
            shift = bmGs[0];
            u = m - shift;
        } else {
            v = m - 1 - i;
            turboShift = u - v;
            bcShift = bmBc[(unsigned char)y[i + j]] - m + 1 + i;

            /* Chọn shift lớn nhất */
            shift = MAX(turboShift, bcShift);
            shift = MAX(shift, bmGs[i]);

            /* Cập nhật u cho lần sau */
            if (shift == bmGs[i])
                u = MIN(m - shift, v);
            else {
                if (turboShift < bcShift)
                    shift = MAX(shift, u + 1);
                u = 0;
            }
        }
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

    TBM(x, m, y, n);

    return 0;
}