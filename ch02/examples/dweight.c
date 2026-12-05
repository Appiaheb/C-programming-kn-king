//Computes the dimensional weight of a 12'' * 10'' * 8'' box

#include <stdio.h> 
int main(void)
{
    int height, length, width, weight;
    
    height = 8;
    length = 12;
    width = 10;
    int volume = height * length * width;
    weight = (volume + 165) / 166;

    printf("Dimensions: %d*%d*%d\n", length, width, height);
    printf("Volume (cubic inches) : %d\n", volume);
    printf("Dimensional Weight (pounds): %d\n", weight);
    return 0;
}
