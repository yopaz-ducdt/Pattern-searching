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

/* Tìm kiếm theo Raita */
void RAITA(char *x, int m, char *y, int n) {
    int j;
    int bmBc[ASIZE];
    
    /* Lưu các ký tự đặc biệt của mẫu */
    char firstCh = x[0];
    char middleCh = x[m / 2];
    char lastCh = x[m - 1];
    
    /* Tiền xử lý */
    preBmBc(x, m, bmBc);
    
    /* Tìm kiếm */
    j = 0;
    while (j <= n - m) {
        /* Bước 1: So sánh ký tự cuối */
        if (lastCh == y[j + m - 1]) {
            /* Bước 2: So sánh ký tự giữa */
            if (middleCh == y[j + m / 2]) {
                /* Bước 3: So sánh ký tự đầu */
                if (firstCh == y[j]) {
                    /* Bước 4: So sánh các ký tự còn lại */
                    if (memcmp(x + 1, y + j + 1, m - 2) == 0)
                        printf("Mẫu xuất hiện tại vị trí: %d\n", j);
                }
            }
        }
        
        /* Dịch chuyển dựa trên ký tự cuối cùng (giống Horspool) */
        j += bmBc[(unsigned char)y[j + m - 1]];
    }
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);
    
    printf("Mẫu (x): %s (độ dài %d)\n", x, m);
    printf("Văn bản (y): %s (độ dài %d)\n\n", y, n);
    
    RAITA(x, m, y, n);
    
    return 0;
}