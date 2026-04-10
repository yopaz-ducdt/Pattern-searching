#include <stdio.h>
#include <string.h>
#include <limits.h>

#define ASIZE 256
#define WORD (sizeof(unsigned int) * 8)  /* Số bit của unsigned int */

/* Tiền xử lý: xây dựng mảng S[c] và trả về lim (mask kiểm tra bit cao nhất) */
unsigned int preSo(char *x, int m, unsigned int S[]) {
    unsigned int lim, j;
    int i;

    /* Khởi tạo S[c] = toàn bit 1 */
    for (i = 0; i < ASIZE; ++i)
        S[i] = ~0u;

    /* Với mỗi vị trí i trong mẫu, set bit thứ i của S[x[i]] về 0 */
    for (lim = 0, i = 0, j = 1; i < m; ++i, j <<= 1) {
        S[(unsigned char)x[i]] &= ~j;
        lim |= j;
    }

    /* lim có bit thấp nhất đến bit thứ m-1 = 1, dịch phải 1 rồi đảo bit */
    lim = ~(lim >> 1);
    return lim;
}

/* Tìm kiếm theo thuật toán Shift-Or */
void SO(char *x, int m, char *y, int n) {
    unsigned int lim, state;
    unsigned int S[ASIZE];
    int j;

    /* Kiểm tra độ dài mẫu */
    if (m > WORD) {
        printf("Lỗi: Mẫu dài %d vượt quá kích thước từ máy (%d bit)\n", m, WORD);
        return;
    }

    /* Tiền xử lý */
    lim = preSo(x, m, S);

    /* Tìm kiếm */
    state = ~0u;  /* Khởi tạo R = toàn bit 1 */
    for (j = 0; j < n; ++j) {
        state = (state << 1) | S[(unsigned char)y[j]];
        if (state < lim)  /* Bit cao nhất (thứ m-1) = 0 */
            printf("Mẫu xuất hiện tại vị trí: %d\n", j - m + 1);
    }
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);

    printf("Mẫu (x): %s (độ dài %d)\n", x, m);
    printf("Văn bản (y): %s (độ dài %d)\n\n", y, n);

    printf("Kích thước từ máy: %d bit\n", WORD);
    SO(x, m, y, n);

    return 0;
}