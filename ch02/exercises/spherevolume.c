#include <stdio.h>

#define SCALER (4.0f / 3.0f)
#define PI (22.0f / 7.0f)

int main(void)
{
    float radius;
    printf("Enter the radius of the sphere: ");
    scanf("%f", &radius);
    
    float volume = SCALER * PI * radius * radius * radius;

    printf("The volume of a %f-meter sphere is %f meters cube.\n", radius, volume);

    return 0;
}
