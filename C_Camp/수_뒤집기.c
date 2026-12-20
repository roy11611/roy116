#include <stdio.h>
int main()
{   
    //124를 뒤집으면 421이 됨
    //위 두 수를 더하면 545가 되는데 
    //이 처럼 원래수와 뒤집은 수를 더한 수가 대칭인 경우 
    //YES, 아닌 경우 NO 출력
    // 첫줄에 테스트 케이스 T 입력
    // 각 테스트 케이스마다 수 입력
    int T;
    scanf("%d", &T);
    for(int t = 0; t < T; t++){
        char num_str[6];
        scanf("%s", num_str);
        //뒤집은 수 만들기
        char rev_str[6];
        int len = 0;
        while(num_str[len] != '\0'){
            len++;
        }
        for(int i = 0; i < len; i++){
            rev_str[i] = num_str[len - 1 - i];
        }
        rev_str[len] = '\0';
        //문자열을 정수로 변환하여 더하기
        int original_num = 0;
        int reversed_num = 0;
        for(int i = 0; i < len; i++){
            original_num = original_num * 10 + (num_str[i] - '0');
            reversed_num = reversed_num * 10 + (rev_str[i] - '0');
        }
        int sum = original_num + reversed_num;
        //합이 대칭인지 확인
        char sum_str[12];
        int sum_len = 0;
        int temp_sum = sum;
        while(temp_sum > 0){
            sum_str[sum_len++] = (temp_sum % 10) + '0';
            temp_sum /= 10;
        }
        sum_str[sum_len] = '\0';
        int is_palindrome = 1;
        for(int i = 0; i < sum_len / 2; i++){
            if(sum_str[i] != sum_str[sum_len - 1 - i]){
                is_palindrome = 0;
                break;
            }
        }
        if(is_palindrome){
            printf("YES\n");
        } else {
            printf("NO\n");
        }
    }
    return 0;
}