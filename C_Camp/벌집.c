#include <stdio.h>

int main()
{
    // 중간의 1을 기준으로 벌집 모양으로 1씩 증가하는 구조
    // n을 입력하여 1부터 n까지 몇 개의 층이 필요한지 계산
    int n;
    scanf("%d", &n);
    int layer = 1; // 현재 층
    int max_number_in_layer = 1; // 현재 층에서의 최대 숫자
    while (n > max_number_in_layer) {
        layer++;
        max_number_in_layer += 6 * (layer - 1);
    }

    printf("%d\n", layer);
    

    return 0;
}