//this is a simple program to find the total digits there are in a number
//it is assumed that the max digits a number could have was 4

#include<stdio.h>
int main(void)
{
    int number;
    printf("Enter a number: ");
    scanf("%d", &number);

    if(number <0 || number >9999)
    {
    printf("Error: number must be two digits (10-99).\n");
    return 0;
    }
    if (0 <= number && number <= 9)
        printf("The number %d has 1 digit\n", number);
    else if(number <= 99)
        printf("The number %d has 2 digits\n", number);
    else if(number <=999)
        printf("The number %d has 3 digits\n", number );    
    else if(number <=9999)
        printf("The number %d has 4 digits\n", number);
    return 0;
}
