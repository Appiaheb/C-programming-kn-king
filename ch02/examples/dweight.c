//Computes the dimensional weight of a 12'' * 10'' * 8'' box

#include <stdio.h>
int main(void)
{
    int height = 8, length = 12, width = 10, weight;
    

    int volume = height * length * width;

    printf("Dimensions: %d*%d*%d\n", length, width, height);
    printf("Volume (cubic inches) : %d\n", volume);
    printf("Dimensional Weight (pounds): %d\n", (volume + 165) / 166);
    return 0;
}
