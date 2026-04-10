#include <stdio.h>
#include <string.h>

#define ASIZE 256
#define WORD (sizeof(unsigned int) * 8)

unsigned int B[ASIZE];

/* Tiền xử lý: Xây dựng bảng B theo chiều ngược của mẫu */
void preBndm(char *x, int m) {
    for (int i = 0; i < ASIZE; i++)
        B[i] = 0;

    for (int i = 0; i < m; i++)
        // Bit (m-1-i) đại diện cho ký tự x[i]
            B[(unsigned char)x[i]] |= (1u << (m - 1 - i));
}

void BNDM(char *x, int m, char *y, int n) {
    if (m > WORD) {
        printf("Loi: Mau qua dai\n");
        return;
    }

    preBndm(x, m);

    int j = 0;
    while (j <= n - m) {
        int i = m - 1;
        unsigned int state = ~0u; // Khởi tạo tất cả bit là 1
        int last = m;             // Khoảng cách dịch chuyển mặc định

        while (i >= 0 && state != 0) {
            state &= B[(unsigned char)y[j + i]];

            // Nếu bit cao nhất (m-1) được bật, ta tìm thấy một tiền tố của mẫu
            if (state & (1u << (m - 1))) {
                if (i > 0) {
                    last = i; // Ghi nhận vị trí để dịch chuyển (shift)
                } else {
                    printf("Mẫu xuất hiện tại vị trí: %d\n", j);
                }
            }
            state <<= 1;
            i--;
        }
        j += last; // Dịch chuyển j theo thuộc tính của BNDM (thay vì j++)
    }
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);

    printf("Mau (x): %s (do dai %d)\n", x, m);
    printf("Van ban (y): %s (do dai %d)\n\n", y, n);

    BNDM(x, m, y, n);

    return 0;
}