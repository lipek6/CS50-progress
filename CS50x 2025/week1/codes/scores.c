#include <cs50.h>
#include <stdio.h>

float average (int length, int array[]);



int main (void)
{
    int N = get_int ("How many scores do you have? ");

    int scores [N];
    for (int i = 0; i < N; i++)
    {
        scores [i] = get_int ("Score: ");
    }
    printf ("Your average score is: %.2f\n", average (N, scores));
}

float average (int length, int array[])
{
    int sum = 0;
    for (int i = 0; i < length; i++)
    {
        sum += array[i];
    }
    return sum / (float) length;
}
