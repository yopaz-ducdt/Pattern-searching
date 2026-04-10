#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define UNDEFINED -1
#define XSIZE 100

typedef struct _cell {
    int target_state; // Trạng thái đích
    char character;   // Ký tự kích hoạt transition
    struct _cell *next;
} Cell, *List;

// Thêm một transition mới từ p đến q với ký tự c
void setTransition(int p, char c, int q, List L[]) {
    Cell *cell = malloc(sizeof(Cell));
    cell->target_state = q;
    cell->character = c;
    cell->next = L[p];
    L[p] = cell;
}

// Lấy trạng thái đích từ p với ký tự c
int getTransition(char *x, int m, int p, List L[], char c) {
    // Transition mặc định theo "xương sống" của Oracle
    if (p < m && x[p] == c)
        return p + 1;

    // Transition bổ sung (backward edges)
    Cell *cell = L[p];
    while (cell != NULL) {
        if (cell->character == c)
            return cell->target_state;
        cell = cell->next;
    }
    return UNDEFINED;
}

// Xây dựng Factor Oracle cho chuỗi x
void buildOracle(char *x, int m, char T[], List L[]) {
    int i, p, S[XSIZE + 1];

    for (i = 0; i <= m; i++) L[i] = NULL;
    memset(T, 0, XSIZE + 1);

    S[0] = UNDEFINED;
    for (i = 0; i < m; i++) {
        char c = x[i];
        p = S[i];

        // Thêm các transition cho các trạng thái chưa có transition với ký tự c
        while (p != UNDEFINED && getTransition(x, m, p, L, c) == UNDEFINED) {
            setTransition(p, c, i + 1, L);
            p = S[p];
        }

        if (p == UNDEFINED)
            S[i + 1] = 0;
        else
            S[i + 1] = getTransition(x, m, p, L, c);
    }

    // Xác định các Terminal States bằng cách truy ngược Supply Links từ m
    p = m;
    while (p != UNDEFINED) {
        T[p] = 1;
        p = S[p];
    }
}

char* reverse(char *x, int m) {
    char *xR = malloc((m + 1) * sizeof(char));
    for (int i = 0; i < m; i++)
        xR[i] = x[m - 1 - i];
    xR[m] = '\0';
    return xR;
}

void BOM(char *x, int m, char *y, int n) {
    char *xR = reverse(x, m);
    char T[XSIZE + 1];
    List L[XSIZE + 1];

    buildOracle(xR, m, T, L);

    int j = 0;
    while (j <= n - m) {
        int i = m - 1;
        int p = 0;
        int shift = m; // Mặc định dịch chuyển cả độ dài m

        while (i >= 0) {
            int q = getTransition(xR, m, p, L, y[j + i]);
            if (q == UNDEFINED) {
                break;
            }

            p = q;
            // Nếu trạng thái hiện tại là Terminal,
            // đoạn y[j+i...j+m-1] là một tiền tố của mẫu x.
            // Ta lưu lại vị trí i để làm bước nhảy tiếp theo.
            if (T[p] && i > 0) {
                shift = i;
            }
            i--;
        }

        if (i < 0) {
            // Khớp hoàn toàn tại j
            printf("Mau xuat hien tai vi tri: %d\n", j);
            // Sau khi khớp, ta dùng giá trị shift đã tìm được
            // hoặc nếu không có tiền tố nào khác thì nhảy m.
            j += shift;
        } else {
            // Không khớp hoàn toàn, nhảy tới tiền tố gần nhất đã tìm thấy
            j += shift;
        }
    }

    // Giải phóng bộ nhớ (giữ nguyên như cũ)
    for (int i = 0; i <= m; i++) {
        Cell *cell = L[i];
        while (cell) {
            Cell *tmp = cell;
            cell = cell->next;
            free(tmp);
        }
    }
    free(xR);
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);

    printf("Mau: %s (dai %d)\n", x, m);
    printf("Van ban: %s (dai %d)\n\n", y, n);

    BOM(x, m, y, n);

    return 0;
}