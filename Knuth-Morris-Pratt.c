#include <stdio.h>
#include <string.h>

#define XSIZE 100

void preKmp(char *x, int m, int kmpNext[]) {
    int i, j;

    i = 0;
    j = kmpNext[0] = -1;
    while (i < m) {
        while (j > -1 && x[i] != x[j])
            j = kmpNext[j];
        i++;
        j++;
        // So sánh thêm để tạo "tagged border" (cải tiến của KMP so với Morris-Pratt)
        if (x[i] == x[j])
            kmpNext[i] = kmpNext[j];
        else
            kmpNext[i] = j;
    }
}

void KMP(char *x, int m, char *y, int n) {
    int i, j;
    int kmpNext[XSIZE];

    /* Tiền xử lý */
    preKmp(x, m, kmpNext);

    /* Tìm kiếm */
    i = j = 0;
    while (j < n) {
        while (i > -1 && x[i] != y[j])
            i = kmpNext[i];
        i++;
        j++;
        if (i >= m) {
            /* Tìm thấy mẫu tại vị trí (j - i) */
            printf("Mẫu xuất hiện tại vị trí: %d\n", j - i);
            i = kmpNext[i]; // Tiếp tục tìm kiếm sự xuất hiện khác
        }
    }
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);

    printf("Mau: %s (dai %d)\n", x, m);
    printf("Van ban: %s (dai %d)\n\n", y, n);

    KMP(x, m, y, n);

    return 0;
}