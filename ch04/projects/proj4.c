/* Decimal to Octal */

#include <stdio.h>

int main(void)
{
    int number, current_number, r1, r2, r3, r4, r5;

    printf("Enter a number between 0 and 32767: ");
    scanf("%d", &number);
    current_number = number;
    r1 = number % 8;
    current_number = number / 8;
    r2 = (current_number) % 8;
    current_number = (number / 8) / 8;
    r3 = current_number % 8;
    current_number = ((number / 8) / 8) / 8;
    r4 = current_number % 8;
    current_number = (((number / 8) / 8) / 8) / 8;
    r5 = current_number % 8;
    printf("%d%d%d%d%d\n", r5,r4,r3,r2,r1);



    return 0;
}
