#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ASIZE 256
#define UNDEFINED -1

/* Cấu trúc trạng thái của suffix automaton */
typedef struct State {
    int length;
    int link;
    int next[ASIZE];
    int terminal;
} State;

/* Cấu trúc suffix automaton */
typedef struct {
    State *states;
    int size;
    int last;
} SuffixAutomaton;

/* Khởi tạo suffix automaton */
SuffixAutomaton* newSuffixAutomaton(int maxSize) {
    SuffixAutomaton *sa = malloc(sizeof(SuffixAutomaton));
    sa->states = malloc(maxSize * sizeof(State));
    sa->size = 1;
    sa->last = 0;

    sa->states[0].length = 0;
    sa->states[0].link = -1;
    sa->states[0].terminal = 0;
    for (int c = 0; c < ASIZE; c++)
        sa->states[0].next[c] = UNDEFINED;

    return sa;
}

/* Thêm một ký tự vào suffix automaton */
void saExtend(SuffixAutomaton *sa, char ch) {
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
            sa->states[clone].terminal = 0;
            memcpy(sa->states[clone].next, sa->states[q].next, ASIZE * sizeof(int));

            while (p != -1 && sa->states[p].next[c] == q) {
                sa->states[p].next[c] = clone;
                p = sa->states[p].link;
            }
            sa->states[q].link = sa->states[cur].link = clone;
        }
    }
    sa->last = cur;
}

/* Xây dựng suffix automaton cho mẫu */
void buildSuffixAutomaton(char *x, int m, SuffixAutomaton *sa) {
    for (int i = 0; i < m; i++)
        saExtend(sa, x[i]);

    /* Đánh dấu các state kết thúc */
    int p = sa->last;
    while (p != -1) {
        sa->states[p].terminal = 1;
        p = sa->states[p].link;
    }
}

/* Đảo ngược mẫu */
char* reverse(char *x, int m) {
    char *xR = malloc((m + 1) * sizeof(char));
    for (int i = 0; i < m; i++)
        xR[i] = x[m - 1 - i];
    xR[m] = '\0';
    return xR;
}

/* Tìm kiếm theo Reverse Factor */
void RF(char *x, int m, char *y, int n) {
    char *xR = reverse(x, m);
    SuffixAutomaton *sa = newSuffixAutomaton(2 * m + 4);
    buildSuffixAutomaton(xR, m, sa);

    int j = 0;

    while (j <= n - m) {
        int state = 0;
        int length = 0;
        int i = m - 1;

        /* Đọc từ phải sang trái trong cửa sổ */
        while (i >= 0 && sa->states[state].next[(unsigned char)y[j + i]] != UNDEFINED) {
            state = sa->states[state].next[(unsigned char)y[j + i]];
            length++;
            i--;
        }

        /* Nếu tìm thấy toàn bộ mẫu */
        if (length == m && strncmp(x, y + j, m) == 0)
            printf("Mẫu xuất hiện tại vị trí: %d\n", j);

        /* Dịch chuyển: luôn tiến ít nhất 1 */
        if (length == 0)
            j += m;
        else
            j += 1;
    }

    free(xR);
    free(sa->states);
    free(sa);
}

int main() {
    char *x = "GCAGAGAG";
    char *y = "GCATCGCAGAGAGTATACAGTACG";
    int m = strlen(x);
    int n = strlen(y);

    printf("Mẫu (x): %s (độ dài %d)\n", x, m);
    printf("Văn bản (y): %s (độ dài %d)\n\n", y, n);

    RF(x, m, y, n);

    return 0;
}