#include <stdio.h>
#include <string.h>

#define ASIZE 256

/* Tiền xử lý: xây dựng bảng bad-character shift (giống Boyer-Moore) */
void preBmBc(char *x, int m, int bmBc[]) {
    int i;
    
    /* Khởi tạo: nếu ký tự không xuất hiện, shift = m */
    for (i = 0; i < ASIZE; ++i)
        bmBc[i] = m;
    
    /* Với mỗi ký tự xuất hiện, shift = khoảng cách đến cuối */
    for (i = 0; i < m - 1; ++i)
        bmBc[(unsigned char)x[i]] = m - i - 1;
}

/* Tìm kiếm theo Horspool */
void HORSPOOL(char *x, int m, char *y, int n) {
    int j;
    int bmBc[ASIZE];
    
    /* Tiền xử lý */
    preBmBc(x, m, bmBc);
    
    /* Tìm kiếm */
    j = 0;
    while (j <= n - m) {
        /* So sánh ký tự cuối cùng trước */
        if (x[m-1] == y[j + m-1] && memcmp(x, y + j, m - 1) == 0)
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);
        
        /* Dịch chuyển dựa trên ký tự cuối cùng của cửa sổ */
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
    
    HORSPOOL(x, m, y, n);
    
    return 0;
}