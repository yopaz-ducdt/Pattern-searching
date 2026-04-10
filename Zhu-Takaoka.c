#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASIZE 256

int MAX(int a, int b) {
    return (a > b) ? a : b;
}

void suffixes(char *x, int m, int *suff) {
    int f = 0, g, i;

    suff[m - 1] = m;
    g = m - 1;

    for (i = m - 2; i >= 0; --i) {
        if (i > g && suff[i + m - 1 - f] < i - g)
            suff[i] = suff[i + m - 1 - f];
        else {
            if (i < g) g = i;
            f = i;
            while (g >= 0 && x[g] == x[g + m - 1 - f])
                --g;
            suff[i] = f - g;
        }
    }
}

void preBmGs(char *x, int m, int *bmGs) {
    int i, j;
    int *suff = malloc(m * sizeof(int));

    suffixes(x, m, suff);

    for (i = 0; i < m; ++i)
        bmGs[i] = m;

    j = 0;
    for (i = m - 1; i >= 0; --i) {
        if (suff[i] == i + 1) {
            for (; j < m - 1 - i; ++j)
                if (bmGs[j] == m)
                    bmGs[j] = m - 1 - i;
        }
    }

    for (i = 0; i <= m - 2; ++i)
        bmGs[m - 1 - suff[i]] = m - 1 - i;

    free(suff);
}

void preZtBc(char *x, int m, int ztBc[ASIZE][ASIZE]) {
    int i, j;

    for (i = 0; i < ASIZE; ++i)
        for (j = 0; j < ASIZE; ++j)
            ztBc[i][j] = m;

    for (i = 0; i < m - 1; ++i)
        ztBc[(unsigned char)x[i]][(unsigned char)x[i + 1]] = m - 1 - i;
}

void ZT(char *x, int m, char *y, int n) {
    int i, j;

    int *bmGs = malloc(m * sizeof(int));
    int (*ztBc)[ASIZE] = malloc(sizeof(int[ASIZE][ASIZE]));

    /* Tiền xử lý */
    preBmGs(x, m, bmGs);
    preZtBc(x, m, ztBc);

    /* Tìm kiếm */
    j = 0;
    while (j <= n - m) {
        i = m - 1;

        while (i >= 0 && x[i] == y[i + j])
            --i;

        if (i < 0) {
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);

            if (bmGs[0] > 0)
                j += bmGs[0];
            else
                j += 1;
        } else {
            int shift_gs = bmGs[i];
            int shift_bc = m;

            if (j + m < n) {
                shift_bc = ztBc[(unsigned char)y[j + m - 1]]
                                 [(unsigned char)y[j + m]];
            }

            j += MAX(shift_gs, shift_bc);
        }
    }

    free(bmGs);
    free(ztBc);
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);

    printf("Mẫu (x): %s (độ dài %d)\n", x, m);
    printf("Văn bản (y): %s (độ dài %d)\n\n", y, n);

    ZT(x, m, y, n);

    return 0;
}