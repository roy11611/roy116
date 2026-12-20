#include <stdio.h>
int main()

    {
        int x,y= 0;
        char n[10000] = " ";
        char m[10000] = " ";
        int num1 = 0;
        int num2 = 0;

        scanf("%d %d", &x, &y);
        scanf("%s",n);
        scanf("%s",m);

        for(int i = 0; n[i] != '\0'; i++){
            num1 = num1 *10 + (n[i] - '0');
        }
        for(int i = 0; m[i] != '\0'; i++){
            num2 = num2 *10 + (m[i] - '0');
        }


        printf("%d", num1 * num2);

        return 0;
    }