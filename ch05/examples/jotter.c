#include <stdio.h>

int main(void)
{
    int i, j, k, max;
    if (i > j)
        {
            if (i > k)
            {
                max = i;
            }    
            else
            {
                max = k;
            }        
        }
    else
    {
        if (j > k)
        {
            max = j;
        }
        else
        {
            max = k;
        }
    }  

    int n;

    if (n < 0)
        {
            printf("n is less than 0\n");
        }
    else if (n == 0)
        {
        printf("n is equal to 0\n");
        }
    else
        {
        printf("n is greater than 0\n");
        }

    return 0;
}
