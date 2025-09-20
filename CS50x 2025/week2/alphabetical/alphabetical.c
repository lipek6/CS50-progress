#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main (int argc, string argv[])
{
    string word = argv[1];

    if (argc != 2)
    {
        printf("Please provide one word.\n");
        return 1;
    }
    
    for (int i = 0, length = strlen(word); i < length; i++)
    {
        if (!isalpha(word[i]))
        {
            printf("This is not word.\n");
            return 2;
        }
    }
    for(int i = 0, length = strlen(word) - 1; i < length; i++)
    {
        if (word[i] > word[i + 1])
        {
            printf("NO!\n");
            return 0;
        }
    }
    printf ("YES!\n");
}
