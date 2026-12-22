//operator precedence & associativity

#include<stdio.h>

int main(void)
{
    int i = 7, j = 8, k = 9;

    printf("%d\n", i - j - k);
    printf("%d\n", (i + 10) % k / j);
    printf("%d\n", (i + 5) % (j + 2 ) / k);

    return 0;
}
