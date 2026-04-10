#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ASIZE 256
#define UNDEFINED -1

/* Cấu trúc một trạng thái của suffix automaton */
typedef struct State {
    int length;          /* Độ dài đường đi dài nhất đến state này */
    int link;            /* Suffix link */
    int next[ASIZE];     /* Transition (có thể dùng mảng hoặc hash) */
    int terminal;        /* Đánh dấu state kết thúc */
} State;

/* Cấu trúc suffix automaton */
typedef struct {
    State *states;
    int size;            /* Số lượng state hiện tại */
    int maxSize;         /* Số lượng state tối đa */
    int last;            /* State cuối cùng được thêm vào */
} SuffixAutomaton;

/* Khởi tạo suffix automaton mới */
SuffixAutomaton* newSuffixAutomaton(int maxSize) {
    SuffixAutomaton *sa = (SuffixAutomaton*)malloc(sizeof(SuffixAutomaton));
    sa->states = (State*)malloc(maxSize * sizeof(State));
    sa->maxSize = maxSize;
    sa->size = 1;        /* State 0 là state khởi tạo */
    sa->last = 0;

    /* Khởi tạo state 0 */
    sa->states[0].length = 0;
    sa->states[0].link = -1;
    sa->states[0].terminal = 0;
    for (int c = 0; c < ASIZE; c++)
        sa->states[0].next[c] = UNDEFINED;

    return sa;
}

/* Thêm một ký tự vào suffix automaton (xây dựng online) */
void saExtend(SuffixAutomaton *sa, char ch, int pos) {
    int c = (unsigned char)ch;
    int cur = sa->size++;
    sa->states[cur].length = sa->states[sa->last].length + 1;
    sa->states[cur].terminal = 0;
    for (int i = 0; i < ASIZE; i++)
        sa->states[cur].next[i] = UNDEFINED;

    int p = sa->last;
    while (p != -1 && sa->states[p].next[c] == UNDEFINED) {
        sa->states[p].next[c] = cur;
        p = sa->states[p].link;
    }

    if (p == -1) {
        sa->states[cur].link = 0;
    } else {
        int q = sa->states[p].next[c];
        if (sa->states[p].length + 1 == sa->states[q].length) {
            sa->states[cur].link = q;
        } else {
            int clone = sa->size++;
            sa->states[clone].length = sa->states[p].length + 1;
            sa->states[clone].link = sa->states[q].link;
            memcpy(sa->states[clone].next, sa->states[q].next, ASIZE * sizeof(int));
            sa->states[clone].terminal = 0;

            while (p != -1 && sa->states[p].next[c] == q) {
                sa->states[p].next[c] = clone;
                p = sa->states[p].link;
            }
            sa->states[q].link = sa->states[cur].link = clone;
        }
    }
    sa->last = cur;
}

/* Xây dựng suffix automaton hoàn chỉnh cho mẫu x */
void buildSuffixAutomaton(char *x, int m, SuffixAutomaton *sa) {
    for (int i = 0; i < m; i++)
        saExtend(sa, x[i], i);

    /* Đánh dấu các state kết thúc */
    int p = sa->last;
    while (p != -1) {
        sa->states[p].terminal = 1;
        p = sa->states[p].link;
    }
}

/* Tìm kiếm bằng FDM */
void FDM(char *x, int m, char *y, int n) {
    SuffixAutomaton *sa = newSuffixAutomaton(2 * m);

    /* Tiền xử lý: xây dựng suffix automaton */
    buildSuffixAutomaton(x, m, sa);

    /* Tìm kiếm */
    int state = 0;
    int length = 0;

    for (int j = 0; j < n; j++) {
        int c = (unsigned char)y[j];

        /* Nếu có transition từ state hiện tại */
        if (sa->states[state].next[c] != UNDEFINED) {
            length++;
            state = sa->states[state].next[c];
        } else {
            /* Đi theo suffix link cho đến khi tìm được transition */
            while (state != -1 && sa->states[state].next[c] == UNDEFINED)
                state = sa->states[state].link;

            if (state == -1) {
                state = 0;
                length = 0;
            } else {
                length = sa->states[state].length + 1;
                state = sa->states[state].next[c];
            }
        }

        /* Nếu tìm thấy mẫu */
        if (length == m) {
            printf("Mẫu xuất hiện tại vị trí: %d\n", j - m + 1);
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

    FDM(x, m, y, n);
    return 0;
}