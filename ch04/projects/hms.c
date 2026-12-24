/* Converts total seconds into hours, minutes, and seconds */

#include <stdio.h>

int main(void)
{
    int seconds, hours, minutes;

    printf("Enter total seconds: ");
    scanf("%d", &seconds);

    hours = seconds / 3600;
    seconds %= 3600;
    minutes = seconds / 60;
    seconds %= 60;

    printf("%d hours : %d minutes : %d seconds\n", hours, minutes, seconds);

    return 0;
}
