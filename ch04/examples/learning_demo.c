// c99 integer division & remainder

#include <stdio.h>

int main(void)
{
    int x = 17, y = 5;

    printf("%d\n", x / y);
    printf("%d\n", -x / y);
    printf("%d\n", x / -y);
    printf("%d\n", -x % y);
    printf("%d\n", x % -y);

    return 0;
}
