#include <stdio.h>

int const N = 10;

int main (void)
{
    //array initialization
    int numbers[N];
    numbers[0] = 1;

    //array populator and printer
    for (int i = 0; i < N; i++)
    {
        numbers[i + 1] = numbers[i] * 2;
        printf ("%i\n",numbers[i]);
    }
}
