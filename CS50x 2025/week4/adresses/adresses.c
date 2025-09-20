#include <cs50.h>
#include <stdio.h>
int main (void)
{
    char *s = get_string("s: ");
    char *t = get_string("t: ");
    int counter = 0;
    
    for (int i = 0; i < 5; i++)
    {

        if (*(s + i) != *(t + i))
        {
            counter++;
        }
    }

    if (counter == 0)
    {
        printf("Same\n");
    }
    else
    {
        printf("Different\n");
    }
}
