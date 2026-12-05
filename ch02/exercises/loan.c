#include <stdio.h>

int main(void)
{
    float loan, rate, monthly_payment;
    printf("Enter amount of loan: ");
    scanf("%f", &loan);
    printf("Enter interest rate: ");
    scanf("%f", &rate);
    printf("Enter monthly payment: ");
    scanf("%f", &monthly_payment);
    float monthly_rate = (rate / 100.00f) / 12;
    float initial_balance = (loan - monthly_payment) + (loan * monthly_rate);
    printf("Balance remaining after first payment: $%.2f\n", initial_balance);  
    float second_balance = (initial_balance - monthly_payment) + (initial_balance * monthly_rate);
    printf("Balance remaining after second payment: $%.2f\n", second_balance);
    float third_balance = (second_balance - monthly_payment) + (second_balance * monthly_rate);
    printf("Balance remaining after third payment: $%.2f\n", third_balance); 

    
    return 0; 
}
