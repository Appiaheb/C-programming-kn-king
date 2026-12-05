#include <stdio.h>

int main(void)
{
    float x, final_value;
    printf("Enter a number: ");
    scanf("%f", &x);
    //final_value = (3 * x * x * x * x * x) + (2 * x * x * x * x) - (5 * x * x * x)
    //- (x * x) + (7 * x) - 6;
    //final_value = ((( (((3 * x) + 2) + x - 5)  + x -1 ) + x + 7) + x - 6);
     final_value = ((((((3 * x) + 2) * x - 5) * x - 1) * x + 7) * x - 6);
    printf("final value of the expression if x is %f is %f\n", x, final_value);

    return 0;
}
