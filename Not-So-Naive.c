#include <stdio.h>
#include <string.h>

void NSN(char *x, int m, char *y, int n) {
    int j, i;

    /* Tiền xử lý */
    int k, ell;
    if (x[0] == x[1]) {
        k = 2;
        ell = 1;
    } else {
        k = 1;
        ell = 2;
    }

    /* Tìm kiếm */
    j = 0;
    while (j <= n - m) {
        /* So sánh từ vị trí 1 đến m-1 */
        i = 1;
        while (i < m && x[i] == y[j + i])
            i++;

        /* Nếu khớp từ 1 đến m-1, kiểm tra vị trí 0 */
        if (i >= m && x[0] == y[j])
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);

        /* Dịch chuyển */
        if (x[1] == y[j + 1])
            j += ell;
        else
            j += k;
    }
}

/* Cài đặt đầy đủ hơn (theo đúng mã nguồn tài liệu) */
void NSN_full(char *x, int m, char *y, int n) {
    int j, i;

    /* Tiền xử lý */
    int k, ell;
    if (x[0] == x[1]) {
        k = 2;
        ell = 1;
    } else {
        k = 1;
        ell = 2;
    }

    /* Tìm kiếm */
    j = 0;
    while (j <= n - m) {
        /* So sánh từ vị trí 1 đến m-1 */
        i = 1;
        while (i < m && x[i] == y[j + i])
            i++;

        /* Nếu khớp từ 1 đến m-1, kiểm tra vị trí 0 */
        if (i >= m && x[0] == y[j])
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);

        /* Dịch chuyển */
        if (x[1] == y[j + 1])
            j += ell;
        else
            j += k;
    }
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = 8;
    int n = 24;

    printf("Mẫu (x): %s (độ dài %d)\n", x, m);
    printf("Văn bản (y): %s (độ dài %d)\n\n", y, n);

    NSN_full(x, m, y, n);
    return 0;
}