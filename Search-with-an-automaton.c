#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ASIZE 256    /* Kích thước bảng chữ cái ASCII */
#define XSIZE 100

/* Cấu trúc đồ thị (automaton) - giả lập theo tài liệu */
typedef struct {
    int **trans;      /* Bảng chuyển tiếp [state][char] */
    int *terminal;    /* Đánh dấu trạng thái kết thúc */
    int numStates;
} Graph;

/* Tạo automaton mới với v đỉnh */
Graph* newAutomaton(int v) {
    Graph *g = (Graph*)malloc(sizeof(Graph));
    g->numStates = v;
    g->trans = (int**)malloc(v * sizeof(int*));
    g->terminal = (int*)calloc(v, sizeof(int));
    for (int i = 0; i < v; i++) {
        g->trans[i] = (int*)malloc(ASIZE * sizeof(int));
        for (int c = 0; c < ASIZE; c++)
            g->trans[i][c] = 0;  /* 0 là trạng thái khởi tạo mặc định */
    }
    return g;
}

int getInitial(Graph *g) { return 0; }

int isTerminal(Graph *g, int v) { return g->terminal[v]; }

void setTerminal(Graph *g, int v) { g->terminal[v] = 1; }

int getTarget(Graph *g, int v, unsigned char c) { return g->trans[v][c]; }

void setTarget(Graph *g, int v, unsigned char c, int t) { g->trans[v][c] = t; }

/* Xây dựng DFA cho mẫu x */
void preAut(char *x, int m, Graph *aut) {
    int i, state, target, oldTarget;

    state = getInitial(aut);
    for (i = 0; i < m; ++i) {
        oldTarget = getTarget(aut, state, x[i]);
        target = i + 1;  /* Trạng thái mới */
        setTarget(aut, state, x[i], target);
        /* Sao chép các transition từ oldTarget sang target */
        for (int c = 0; c < ASIZE; c++)
            setTarget(aut, target, c, getTarget(aut, oldTarget, c));
        state = target;
    }
    setTerminal(aut, state);
}

/* Tìm kiếm bằng DFA */
void AUT(char *x, int m, char *y, int n) {
    int j, state;
    Graph *aut;

    /* Tiền xử lý: xây dựng DFA với m+1 trạng thái */
    aut = newAutomaton(m + 1);
    preAut(x, m, aut);

    /* Tìm kiếm: duyệt từng ký tự văn bản */
    state = getInitial(aut);
    for (j = 0; j < n; ++j) {
        state = getTarget(aut, state, y[j]);
        if (isTerminal(aut, state))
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

    AUT(x, m, y, n);
    return 0;
}