#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ASIZE 256
#define XSIZE 100

/* Tìm kiếm theo Reverse Colussi */
void RC(char *x, int m, char *y, int n) {
    int i, j, s;
    int rcBc[ASIZE][XSIZE];
    int rcGs[XSIZE];
    int h[XSIZE];
    
    /* Mảng phụ trợ */
    int hmin[XSIZE], kmin[XSIZE], rmin[XSIZE];
    int link[XSIZE], locc[ASIZE];
    int a, k, q, r;
    
    /* ===== PHẦN 1: TÍNH rcBc ===== */
    /* Khởi tạo locc và link */
    for (a = 0; a < ASIZE; ++a)
        locc[a] = -1;
    link[0] = -1;
    for (i = 0; i < m - 1; ++i) {
        link[i + 1] = locc[(unsigned char)x[i]];
        locc[(unsigned char)x[i]] = i;
    }
    
    /* Tính rcBc */
    for (a = 0; a < ASIZE; ++a) {
        for (s = 1; s <= m; ++s) {
            i = locc[a];
            j = link[m - s];
            while (i - j != s && j >= 0) {
                if (i - j > s)
                    i = link[i + 1];
                else
                    j = link[j + 1];
            }
            while (i - j > s)
                i = link[i + 1];
            rcBc[a][s] = m - i - 1;
        }
    }
    
    /* ===== PHẦN 2: TÍNH hmin, kmin, rmin ===== */
    /* Tính hmin */
    k = 1;
    i = m - 1;
    while (k <= m) {
        while (i - k >= 0 && x[i - k] == x[i])
            --i;
        hmin[k] = i;
        q = k + 1;
        while (hmin[q - k] - (q - k) > i) {
            hmin[q] = hmin[q - k];
            ++q;
        }
        i += (q - k);
        k = q;
        if (i == m)
            i = m - 1;
    }
    
    /* Tính kmin */
    memset(kmin, 0, m * sizeof(int));
    for (k = m; k > 0; --k)
        kmin[hmin[k]] = k;
    
    /* Tính rmin */
    for (i = m - 1; i >= 0; --i) {
        if (hmin[i + 1] == i)
            r = i + 1;
        rmin[i] = r;
    }
    
    /* ===== PHẦN 3: TÍNH h VÀ rcGs ===== */
    i = 1;
    for (k = 1; k <= m; ++k) {
        if (hmin[k] != m - 1 && kmin[hmin[k]] == k) {
            h[i] = hmin[k];
            rcGs[i++] = k;
        }
    }
    i = m - 1;
    for (j = m - 2; j >= 0; --j) {
        if (kmin[j] == 0) {
            h[i] = j;
            rcGs[i--] = rmin[j];
        }
    }
    rcGs[m] = rmin[0];
    
    /* ===== PHẦN 4: TÌM KIẾM ===== */
    j = 0;
    s = m;
    while (j <= n - m) {
        /* Dịch nhanh nếu ký tự cuối không khớp */
        while (j <= n - m && x[m - 1] != y[j + m - 1]) {
            s = rcBc[(unsigned char)y[j + m - 1]][s];
            j += s;
        }
        
        /* So sánh theo thứ tự trong bảng h */
        i = 1;
        while (i < m && x[h[i]] == y[j + h[i]])
            ++i;
        
        if (i >= m)
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);
        
        s = rcGs[i];
        j += s;
    }
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);
    
    printf("Mẫu (x): %s (độ dài %d)\n", x, m);
    printf("Văn bản (y): %s (độ dài %d)\n\n", y, n);
    
    RC(x, m, y, n);
    
    return 0;
}