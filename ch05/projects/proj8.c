//finding the nearest flight for early arrival

#include<stdio.h>
int main(void)
{
    int hour, minute;
    printf("Enter a 24-hour time: ");
    scanf("%d :%d", &hour, &minute);

    if (hour < 0||hour >= 24 || minute < 0 || minute >=60)
    {
        printf("Error: Ensure the hour and/or minute you typed is correct!\n");
        return 0;
    }
    int time_in_minutes = hour * 60 + minute;
    
    int depart1= 480 - time_in_minutes;
    if (depart1 < 0){depart1 = depart1 * -1;}
    int depart2= 583 - time_in_minutes;
    if (depart2 < 0){depart2 = depart2 * -1;}
    int depart3= 679 - time_in_minutes;
    if (depart3 < 0){depart3 = depart3 * -1;}
    int depart4= 767 - time_in_minutes;
    if (depart4 < 0){depart4 = depart4 * -1;}
    int depart5= 840 - time_in_minutes;
    if (depart5 < 0){depart5 = depart5 * -1;}
    int depart6= 945 - time_in_minutes;
    if (depart6 < 0){depart6 = depart6 * -1;}
    int depart7= 1140 - time_in_minutes;
    if (depart7 < 0){depart7 = depart7 * -1;}
    int depart8= 1305 - time_in_minutes;
    if (depart8 < 0){depart8 = depart8 * -1;}

    int min = depart1; 
    int flight = 1;
    if (depart2 < min){min = depart2; flight = 2;}
    if (depart3 < min){min = depart3; flight = 3;}
    if (depart4 < min){min = depart4; flight = 4;}
    if (depart5 < min){min = depart5; flight = 5;}
    if (depart6 < min){min = depart6; flight = 6;}
    if (depart7 < min){min = depart7; flight = 7;}
    if (depart8 < min){min = depart8; flight = 8;}

    switch(flight)
    {
        case 1: printf("Closest departure time is 8:00 a.m., arriving at 10:16 a.m.\n"); break;
        case 2: printf("Closest departure time is 9:43 a.m., arriving at 11:52 a.m.\n"); break;
        case 3: printf("Closest departure time is 11:19 a.m., arriving at 1:31 p.m.\n"); break;
        case 4: printf("Closest departure time is 12:47 p.m., arriving at 3:00 p.m.\n"); break;
        case 5: printf("Closest departure time is 2:00 p.m., arriving at 4:08 p.m.\n"); break;
        case 6: printf("Closest departure time is 3:45 p.m., arriving at 5:55 p.m.\n"); break;
        case 7: printf("Closest departure time is 7:00 p.m., arriving at 9:20 p.m.\n"); break;
        case 8: printf("Closest departure time is 9:45 p.m., arriving at 11:58 p.m.\n"); break;
        default: break;
    }

    return 0;

}

