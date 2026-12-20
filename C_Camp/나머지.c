#include <stdio.h>
    int main()
    {   
        // 나머지 연산을 활용하여 주어진 수를 42로 나누었을 때, 서로 다른 나머지가 몇 개 있는지 출력
        int remainders[42] = {0}; // 0~41까지의 나머지 개수를 저장할 배열
        for(int i = 0; i < 10; i++){
            int num;
            scanf("%d", &num);
            int remainder = num % 42;
            remainders[remainder] = 1; // 해당 나머지가 존재함을 표시
        }
        int distinct_count = 0;
        for(int i = 0; i < 42; i++){
            if(remainders[i] == 1){
                distinct_count++;
            }
        }
        printf("%d\n", distinct_count);
        return 0;
    }