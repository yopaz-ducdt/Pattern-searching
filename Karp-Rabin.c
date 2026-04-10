#include <stdio.h>
#include <string.h>

/* d là số lượng ký tự trong bảng chữ cái đầu vào */
#define d 256
/* q là một số nguyên tố để tính hash (chọn số lớn để giảm đụng độ) */
#define q 101

void KR(char *x, int m, char *y, int n) {
    int i, j;
    int hx = 0; // Giá trị hash cho mẫu
    int hy = 0; // Giá trị hash cho văn bản
    int h = 1;

    // Giá trị của h sẽ là "pow(d, m-1) % q"
    for (i = 0; i < m - 1; i++)
        h = (h * d) % q;

    /* TIỀN XỬ LÝ: Tính giá trị hash ban đầu */
    for (i = 0; i < m; i++) {
        hx = (d * hx + x[i]) % q;
        hy = (d * hy + y[i]) % q;
    }

    /* TÌM KIẾM */
    for (j = 0; j <= n - m; j++) {
        // Nếu giá trị hash khớp, mới kiểm tra từng ký tự
        if (hx == hy) {
            for (i = 0; i < m; i++) {
                if (y[j + i] != x[i])
                    break;
            }
            if (i == m)
                printf("Mẫu xuất hiện tại vị trí: %d\n", j);
        }

        // Tính giá trị hash cho cửa sổ tiếp theo: Rolling Hash
        if (j < n - m) {
            hy = (d * (hy - y[j] * h) + y[j + m]) % q;

            // Xử lý nếu hy bị âm
            if (hy < 0)
                hy = (hy + q);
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

    KR(x, m, y, n);

    return 0;
}