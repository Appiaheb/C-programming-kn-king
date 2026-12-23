#include<stdio.h>

int main(void)
{
    int a = 2, b = 3, c= 4;
    int i = 9;
    float f = 2.5f;

    printf("%d\n", (a + b) * c);
    printf("%d\n", a + b * c);
    printf("%d\n", a * b + c);

    printf("%d\n", 7 / 2);
    printf("%d\n", 7 % 2);
    printf("%d\n", -7 / 2);
    printf("%d\n", -7 % 2);

    printf("%d\n", 10 % 3);
    printf("%d\n", 6 % 3);
    printf("%d\n", 5 % 7);

    printf("%d\n", 7 % -2);
    printf("%d\n", -7 % -2);

    printf("%f\n", i + f);
    printf("%f\n", f / 2);
    printf("%d\n", 1 / 2);
    printf("%f\n", 1 / 2.0f);
    
    return 0;
}
