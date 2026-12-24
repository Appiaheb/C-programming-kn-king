#include<stdio.h>

int main(void)
{
    int a = 8, b = 5;

    printf("%d\n", a / b);
    printf("%d\n", -a / b);
    printf("%d\n", a / -b);
    printf("%d\n", -a / -b);

    printf("%d %d %d %d\n", 8 % 5, -8 % 5, 8 % -5, -8 % -5);


    return 0;
}
