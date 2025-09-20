#include <cs50.h>
#include <stdio.h>
int fibonacci (int number);

int main (void)
{
    int number = get_int("number: ");
    fibonacci(number);
}

int fibonacci (int number)
{
    if (number == 1)
        return 0;
    if (number == 2)
        return 1;
    else
    {
        int result = fibonacci(number - 1) + fibonacci(number - 2);
        printf("%i\n", result);
        return result;
    }
}


//DON'T WORK!!!!!!!!!!!!!!!!!!
