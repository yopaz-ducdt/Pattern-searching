#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define XSIZE 100
#define ASIZE 256

/* Cấu trúc linked list lưu danh sách các đích đến của backward edges */
struct _cell {
    int element;
    struct _cell *next;
};
typedef struct _cell *List;

/* Lấy transition từ trạng thái p với ký tự c */
int getTransition(char *x, int m, int p, List L[], char c) {
    List cell;
    /* Forward edge: nếu ký tự tiếp theo của mẫu khớp với c */
    if (p < m - 1 && x[p + 1] == c)
        return p + 1;
    /* Backward edge: tìm trong danh sách L[p] */
    if (p > -1) {
        cell = L[p];
        while (cell != NULL) {
            if (x[cell->element] == c)
                return cell->element;
            cell = cell->next;
        }
    }
    return -1;  /* Về trạng thái khởi tạo */
}

/* Thêm một backward edge từ p đến q */
void setTransition(int p, int q, List L[]) {
    List cell = (List)malloc(sizeof(struct _cell));
    cell->element = q;
    cell->next = L[p];
    L[p] = cell;
}

/* Tiền xử lý: xây dựng bảng L và tính ℓ */
int preSimon(char *x, int m, List L[]) {
    int i, k, ell;
    List cell;
    
    memset(L, 0, (m - 1) * sizeof(List));
    ell = -1;
    
    for (i = 1; i < m; ++i) {
        k = ell;
        cell = (ell == -1) ? NULL : L[k];
        ell = -1;
        
        if (x[i] == x[k + 1])
            ell = k + 1;
        else
            setTransition(i - 1, k + 1, L);
        
        while (cell != NULL) {
            k = cell->element;
            if (x[i] == x[k])
                ell = k;
            else
                setTransition(i - 1, k, L);
            cell = cell->next;
        }
    }
    return ell;
}

/* Tìm kiếm theo thuật toán Simon */
void SIMON(char *x, int m, char *y, int n) {
    int j, ell, state;
    List L[XSIZE];
    
    /* Tiền xử lý */
    ell = preSimon(x, m, L);
    
    /* Tìm kiếm */
    state = -1;  /* Bắt đầu từ trạng thái khởi tạo */
    for (j = 0; j < n; ++j) {
        state = getTransition(x, m, state, L, y[j]);
        if (state >= m - 1) {  /* Đạt trạng thái cuối cùng */
            printf("Mẫu xuất hiện tại vị trí: %d\n", j - m + 1);
            state = ell;  /* Tiếp tục tìm kiếm với border */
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
    
    SIMON(x, m, y, n);
    return 0;
}