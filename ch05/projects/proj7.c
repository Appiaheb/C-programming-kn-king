//compares 4 entered integers and tells the maximum and the minimum
#include<stdio.h>

int main(void)
{
    int a, b, c, d, max_ab, min_ab, max_cd,
    min_cd, max, min;
    printf("Enter four integers: ");
    scanf("%d %d %d %d", &a, &b, &c, &d);

    if (b > a) {max_ab = b; min_ab = a;}
    else{max_ab = a;min_ab = b;} 
    if (d > c) {max_cd = d; min_cd = c;}
    else{max_cd = c; min_cd = d;}
    if(max_ab > max_cd){max = max_ab;}
    else{max = max_cd;}
    if(min_ab > min_cd){min = min_cd;}
    else{min = min_ab;}

    printf("Largest: %d\nSmallest: %d\n", max, min);

    return 0;

}



    // int a, b, c, d, max, min = 0;
    // printf("Enter four integers: ");
    // scanf("%d %d %d %d", &a, &b, &c, &d);

    // max = min = a;
    // if (b > max)
    // {
    //     max = b;
    // }
    // else if(b < min)
    // {
    //     min = b;
    // }

    // if (c > max)
    // {
    //     max = c;
    // }
    // else if(c < min)
    // {
    //     min = c;
    // }

    // if (d > max)
    // {
    //     max = d;
    // }
    // else if(d < min)
    // {
    //     min = d;
    // }