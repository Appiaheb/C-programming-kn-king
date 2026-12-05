#include <stdio.h>

int main(void)
{
    float amount;

    printf("Enter an amount: ");
    scanf("%f", &amount);
    float tax = 1.05f * amount;
    printf("With tax added: $%.2f\n", tax);


    return 0;
}
