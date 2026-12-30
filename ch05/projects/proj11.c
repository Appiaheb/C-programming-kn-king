//this program let's you enter a two digit number and prints it in English

//trap caught: handling 10-19 separately before tens and ones
//keeping the hyphens off the multiples of 10
//extra: adding the number must be a two digit guard
#include<stdio.h>

int main(void)
{
    int number;
    printf("Enter a two-digit number: ");
    scanf("%d", &number);
    int first_digit, second_digit;
    first_digit = number / 10; 
    second_digit = number % 10;

    if(number <10 || number >99)
    {
    printf("Error: number must be two digits (10-99).\n");
    return 0;
    }

    if (number >= 20)
    {

    printf("You entered the number ");
    
    switch(first_digit)
    {
        case 2:
            printf("twenty");
            break;
        case 3:
            printf("thirty");
            break;
        case 4:
            printf("forty");
            break;
        case 5:
            printf("fifty");
            break;
        case 6:
            printf("sixty");
            break;
        case 7:
            printf("seventy");
            break;
        case 8:
            printf("eighty");
            break;
        case 9:
            printf("ninety");
            break;
    }

    //printf("%d.", second_digit);

    switch(second_digit)
    {
        case 1: printf("-one.\n");break;
        case 2: printf("-two.\n");break;
        case 3: printf("-three.\n");break;
        case 4: printf("-four.\n");break;
        case 5: printf("-five.\n");break;
        case 6: printf("-six.\n");break;
        case 7: printf("-seven.\n");break;
        case 8: printf("-eight.\n");break;
        case 9: printf("-nine.\n");break;
        case 0: printf(".\n");break;
    }

    }

    else
    {

    switch (second_digit)
    {
        case 0: printf("You entered the number ten.\n"); break;
        case 1: printf("You entered the number eleven.\n"); break;
        case 2: printf("You entered the number twelve.\n"); break;
        case 3: printf("You entered the number thirteen.\n"); break;
        case 4: printf("You entered the number fourteen.\n"); break;
        case 5: printf("You entered the number fifteen.\n"); break;
        case 6: printf("You entered the number sixteen.\n"); break;
        case 7: printf("You entered the number seventeen.\n");break;
        case 8: printf("You entered the number eighteen.\n"); break;
        case 9: printf("You entered the number nineteen.\n");break;

    }

    }

    return 0;

}
