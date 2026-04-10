#include <stdio.h>
#include <string.h>

/* Tính maximal suffix tiếp theo */
void nextMaximalSuffix(char *x, int m, int *i, int *j, int *k, int *p) {
    char a, b;
    
    while (*j + *k < m) {
        a = x[*i + *k];
        b = x[*j + *k];
        
        if (a == b) {
            if (*k == *p) {
                *j += *p;
                *k = 1;
            } else {
                ++(*k);
            }
        } else if (a > b) {
            *j += *k;
            *k = 1;
            *p = *j - *i;
        } else {  /* a < b */
            *i = *j;
            ++(*j);
            *k = *p = 1;
        }
    }
}

/* Tìm kiếm theo SMOA */
void SMOA(char *x, int m, char *y, int n) {
    int i, ip, j, jp, k, p;
    
    /* Tìm kiếm */
    ip = -1;
    i = j = jp = 0;
    k = p = 1;
    
    while (j <= n - m) {
        /* So sánh cho đến khi không khớp */
        while (i + j < n && i < m && x[i] == y[i + j])
            ++i;
        
        if (i == 0) {
            ++j;
            ip = -1;
            jp = 0;
            k = p = 1;
        } else {
            if (i >= m)
                printf("Mẫu xuất hiện tại vị trí: %d\n", j);
            
            nextMaximalSuffix(y + j, i + 1, &ip, &jp, &k, &p);
            
            if (ip < 0 || (ip < p && memcmp(y + j, y + j + p, ip + 1) == 0)) {
                j += p;
                i -= p;
                if (i < 0) i = 0;
                if (jp - ip > p)
                    jp -= p;
                else {
                    ip = -1;
                    jp = 0;
                    k = p = 1;
                }
            } else {
                int shift;
                shift = (ip + 1 > i - ip - 1) ? ip + 1 : i - ip - 1;
                if (shift < jp + 1) shift = jp + 1;
                j += shift + 1;
                i = jp = 0;
                ip = -1;
                k = p = 1;
            }
        }
    }
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);
    
    printf("Mẫu (x): %s (độ dài %d)\n", x, m);
    printf("Văn bản (y): %s (độ dài %d)\n\n", y, n);
    
    SMOA(x, m, y, n);
    
    return 0;
}