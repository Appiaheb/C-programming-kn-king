#include<stdio.h>

int main(void)
{
    int number, d1, d2, d3, d4;
    printf("Enter a decimal integer: ");
    scanf("%d", &number);
    d4 = number % 5;
    number /= 5;
    d3 = number % 5;
    number /= 5;
    d2 = number % 5;
    number /= 5;
    d1 = number % 5;

    printf("In base 5, your number is: %d%d%d%d\n", d1, d2, d3, d4);

    return 0;
}
