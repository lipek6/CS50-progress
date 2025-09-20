#include<cs50.h>
#include<stdio.h>
#include<stdlib.h>
int factorial (int number);

int main (int argc, string argv[])
{
    int number = atoi(argv[1]);
    int result = factorial(number);
    printf("%i\n", result);
}

int factorial (int number)
{
    if (number == 0)
    {
        return 1;
    }
    else
    {
        return number*factorial(number - 1);
    }
}
