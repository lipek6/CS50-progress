#include <cs50.h>
#include <stdio.h>

int main (void)
{
    string word = get_string ("Turn into uppercase/lowercase: ");

    int length = 0;
    int i = 0;

    while (word[i] != '\0')
    {
        i++;
       length = i;
    }



    int j = 0;

    //turns into UPPERCASE
    if (word[j] >= 'a' && word[j] <= 'z')
    {
        while (j < length)
        {
            word[j] = (int) word[j] - ('a' - 'A');
            printf ("%c", word[j]);
            j++;
        }
    }
    //turns into lowercase
    if (word[j] >= 'A' && word[j] <= 'Z')
    {
       while (j < length)
       {
            word[j] = (int) word[j] + ('a' - 'A');
            printf ("%c", word[j]);
            j++;
       }
    }
    printf ("\n");
}
