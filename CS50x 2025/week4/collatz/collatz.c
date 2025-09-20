#include<cs50.h>
#include<stdio.h>
int collatz (int number);

int main (void)
{
    int number = get_int("number: ");
    int result = collatz(number);
    printf("Result: %i\n", result);
}

int collatz (int number)
{
    if(number == 1)
        return 1;
    if(number % 2 == 0)
        return collatz(number/2);
    else
        return collatz((3*number) + 1);
}
