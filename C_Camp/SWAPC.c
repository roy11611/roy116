#include <stdio.h>

char s[500001];
int p_idx[500001];
int c_idx[500001];

int main() {
    int n;
    scanf("%d", &n);
    scanf("%s", s);

    int p_count = 0;
    int c_count = 0;

    // 1. P와 C의 위치(인덱스) 기록
    for (int i = 0; i < n; i++) {
        if (s[i] == 'P') {
            p_idx[p_count++] = i;
        } else if (s[i] == 'C') {
            c_idx[c_count++] = i;
        }
    }

    // 2. 더 적은 개수만큼 교환(Swap) 수행
    int swap_limit = (p_count < c_count) ? p_count : c_count;

    for (int i = 0; i < swap_limit; i++) {
        int pos_p = p_idx[i];
        int pos_c = c_idx[i];

        // 문자 교환
        char temp = s[pos_p];
        s[pos_p] = s[pos_c];
        s[pos_c] = temp;
    }

    // 3. 결과 출력
    printf("%s\n", s);

    return 0;
}