//this program takes a 24 hour time and displays a 12 hour equivalent

#include<stdio.h>

int main(void)
{
    int hour, minute;
    printf("Enter a 24-hour time: ");
    scanf("%d :%d", &hour, &minute);

    if (hour < 0 || hour >= 24 || minute < 0 || minute >= 60)
    {
    printf("Error: Enter a correct 24-hour time.\n");
    return 0;
    }

    if (hour == 0)
    {
    printf("Equivalent 12-hour: %d:%.2d AM\n", 12, minute);
    }
    else if (hour > 0 && hour < 12)
    {
    printf("Equivalent 12-hour: %d:%.2d AM\n", hour, minute);
    }
    else if (hour == 12)
    {
    printf("Equivalent 12-hour: %d:%.2d PM\n", hour, minute);
    }
    else if (hour > 12 && hour < 24)
    {
    printf("Equivalent 12-hour: %d:%.2d PM\n", hour - 12, minute);
    }

    return 0;
}
