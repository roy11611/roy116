#include <stdio.h>

int main() {
    int a = 0, b = 0;
    int res;

    // A 찾기
    for (int i = 1; i <= 9; i++) {
        // 형식: ? <공백> A <공백> 숫자 <개행>
        printf("? A %d\n", i);
        // 출력하자마자 즉시 서버로 전송
        fflush(stdout);

        if (scanf("%d", &res) == EOF) break;
        if (res == 1) {
            a = i;
            break;
        }
    }

    // B 찾기
    for (int i = 1; i <= 9; i++) {
        printf("? B %d\n", i);
        fflush(stdout);

        if (scanf("%d", &res) == EOF) break;
        if (res == 1) {
            b = i;
            break;
        }
    }

    // 최종 정답 출력
    printf("! %d %d\n", a, b);
    fflush(stdout);

    return 0;
}