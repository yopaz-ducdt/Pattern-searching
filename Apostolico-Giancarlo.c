#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ASIZE 256
#define XSIZE 100

int MAX(int a, int b) { return (a > b) ? a : b; }

/* Hàm suffixes (giống Boyer-Moore) */
void suffixes(char *x, int m, int *suff) {
    int f, g, i;
    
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

/* Tiền xử lý good-suffix shift */
void preBmGs(char *x, int m, int bmGs[], int suff[]) {
    int i, j;
    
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
}

/* Tiền xử lý bad-character shift */
void preBmBc(char *x, int m, int bmBc[]) {
    int i;
    for (i = 0; i < ASIZE; ++i)
        bmBc[i] = m;
    for (i = 0; i < m - 1; ++i)
        bmBc[(unsigned char)x[i]] = m - i - 1;
}

/* Tìm kiếm theo Apostolico-Giancarlo */
void AG(char *x, int m, char *y, int n) {
    int i, j, k, s, shift;
    int *bmGs = malloc(m * sizeof(int));
    int *skip = malloc(m * sizeof(int));
    int *suff = malloc(m * sizeof(int));
    int bmBc[ASIZE];
    
    /* Tiền xử lý */
    suffixes(x, m, suff);
    preBmGs(x, m, bmGs, suff);
    preBmBc(x, m, bmBc);
    memset(skip, 0, m * sizeof(int));
    
    /* Tìm kiếm */
    j = 0;
    while (j <= n - m) {
        i = m - 1;
        while (i >= 0) {
            k = skip[i];
            s = suff[i];
            
            if (k > 0) {
                if (k > s) {
                    if (i + 1 == s)
                        i = -1;
                    else
                        i -= s;
                    break;
                } else {
                    i -= k;
                    if (k < s)
                        break;
                }
            } else {
                if (x[i] == y[i + j])
                    --i;
                else
                    break;
            }
        }
        
        if (i < 0) {
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);
            skip[m - 1] = m;
            shift = bmGs[0];
        } else {
            skip[m - 1] = m - 1 - i;
            shift = MAX(bmGs[i], bmBc[(unsigned char)y[i + j]] - m + 1 + i);
        }
        
        j += shift;
        memcpy(skip, skip + shift, (m - shift) * sizeof(int));
        memset(skip + m - shift, 0, shift * sizeof(int));
    }
    
    free(bmGs);
    free(skip);
    free(suff);
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);
    
    printf("Mẫu (x): %s (độ dài %d)\n", x, m);
    printf("Văn bản (y): %s (độ dài %d)\n\n", y, n);
    
    AG(x, m, y, n);
    
    return 0;
}