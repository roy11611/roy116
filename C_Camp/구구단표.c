#include <stdio.h>

int main() {
    int N;
    int answer = 0; // 구구단에 있는지 여부를 저장할 변수 (기본값 0)

    scanf("%d", &N);

    // 2단부터 9단까지 반복 (i: 단)
    for (int i = 2; i <= 9; i++) {
        // 각 단마다 1부터 9까지 곱함 (j: 곱하는 수)
        for (int j = 1; j <= 9; j++) {
            if (i * j == N) {
                answer = 1; // 찾는 값이 있으면 1로 변경
                break;      // 찾았으면 더 이상 반복할 필요 없으므로 내부 루프 탈출
            }
        }
        if (answer == 1) break; // 찾았으면 외부 루프도 탈출
    }

    printf("%d\n", answer);

    return 0;
}