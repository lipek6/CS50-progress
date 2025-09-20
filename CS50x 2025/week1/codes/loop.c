#include <cs50.h>
#include <stdio.h>


int main (void)
{
    int opt = get_int ("press 1 for gay or 2 for cheese ");

     if (opt == 1)
    {
        //number of times that the string will be printed
        int n_times = 6;
        int i = 0;
        while (i < n_times)
        {
            printf ("You're gay!\n");
            i++;
        }
    }
    else if (opt == 2)
    {
        for (int i = 0; i < 3; i++)
        {
            printf ("cheese\n");
        }
    }
}
