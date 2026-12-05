#include <stdio.h>

#define TWENTYBILL_SCALAR 20
#define TENBILL_SCALAR 10
#define FIVEBILL_SCALAR 5
#define ONEBILL_SCALAR 1
int main(void)
{
    int dollar_amount;
    printf("Enter a dollar amount: ");
    scanf("%d", &dollar_amount);
    int twenty_bill_total = dollar_amount / TWENTYBILL_SCALAR;
    printf("$20 bills: %d\n", twenty_bill_total);
    int remainder = dollar_amount - (twenty_bill_total * TWENTYBILL_SCALAR);
    int ten_bill_total = remainder / TENBILL_SCALAR;
    printf("$10 bills: %d\n", ten_bill_total);
    remainder = (remainder - (ten_bill_total * TENBILL_SCALAR));
    int five_bill_total = remainder / FIVEBILL_SCALAR;
    printf(" $5 bills: %d\n", five_bill_total);
    remainder = remainder - (five_bill_total * FIVEBILL_SCALAR);
    int one_bill_total = remainder / ONEBILL_SCALAR;
    printf(" $1 bills: %d\n", one_bill_total);



    return 0;
}
