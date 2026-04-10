#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define XSIZE 100

int preColussi(char *x, int m, int h[], int next[], int shift[]) {
    int i, k, nd, q, r, s;
    int hmax[XSIZE], kmin[XSIZE], nhdo[XSIZE], rmin[XSIZE];

    /* === Bước 1: Tính hmax === */
    for (i = 0; i < XSIZE; i++) hmax[i] = 0;
    i = k = 1;
    do {
        while (i < m && x[i] == x[i - k]) i++;
        hmax[k] = i;
        q = k + 1;
        while (q <= m && hmax[q - k] + k < i) {
            hmax[q] = hmax[q - k] + k;
            q++;
        }
        k = q;
        if (k > i) i = k;
    } while (k <= m);

    /* === Bước 2: Tính kmin === */
    memset(kmin, 0, sizeof(kmin));
    for (i = m; i >= 1; i--)
        if (hmax[i] < m) kmin[hmax[i]] = i;

    /* === Bước 3: Tính rmin (SỬA LỖI: r khởi tạo là m) === */
    r = m;
    for (i = m - 1; i >= 0; i--) {
        if (hmax[i + 1] == m) r = i + 1;
        rmin[i] = r;
    }

    /* === Bước 4: Tính h === */
    s = -1; r = m;
    for (i = 0; i < m; i++)
        if (kmin[i] != 0) h[++s] = i;
        else h[--r] = i;
    nd = s;

    /* === Bước 5: Tính shift và next === */
    s = 0;
    for (i = 0; i < m; i++) {
        nhdo[i] = s;
        if (kmin[i] > 0) s++;
    }

    for (i = 0; i <= nd; i++) {
        shift[i] = kmin[h[i]];
        next[i] = nhdo[h[i] - kmin[h[i]]];
    }
    for (i = nd + 1; i < m; i++) {
        shift[i] = rmin[h[i]];
        next[i] = nhdo[m - rmin[h[i]]];
    }
    shift[m] = rmin[0];
    next[m] = nhdo[m - rmin[0]];

    return nd;
}

void COLUSSI(char *x, int m, char *y, int n) {
    int i, j, last, nd;
    int h[XSIZE], next[XSIZE], shift[XSIZE];

    nd = preColussi(x, m, h, next, shift);

    i = j = 0;
    last = -1;

    while (j <= n - m) {
        while (i < m && last < j + h[i] && x[h[i]] == y[j + h[i]])
            i++;

        if (i >= m || last >= j + h[i]) {
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);
            i = m; // Chuyển sang trạng thái khớp hoàn toàn
        }

        // SỬA LỖI: Logic cập nhật i và j
        if (i > nd) last = j + m - 1;
        else last = -1;

        int s = shift[i];
        i = next[i];
        j += s;
    }
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = (int)strlen(x);
    int n = (int)strlen(y);

    printf("Mau (x): %s (do dai %d)\n", x, m);
    printf("Van ban (y): %s (do dai %d)\n\n", y, n);

    COLUSSI(x, m, y, n);
    return 0;
}