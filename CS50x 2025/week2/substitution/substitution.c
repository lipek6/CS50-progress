#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int result;
int get_key(int argumentc, string argumentv);
int print_cypher(string plain, string key);

int main(int argc, string argv[])
{
    get_key(argc, argv[1]);
    if (result == 1)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }
    else
    {
        string plaintext = get_string("plaintext:  ");
        print_cypher(plaintext, argv[1]);
        return 0;
    }
}

int print_cypher(string plain, string key)
{
    printf("ciphertext: ");
    for (int i = 0, length = strlen(plain); i < length; i++)
    {
        // indexing the ish character of the plaintext to the jsh character of the key. That occurs
        // by comparing a char with all the 26 key chars until find a math.
        for (int j = 0, length2 = strlen(key); j < length2; j++)
        {
            // x is a variable that will permit us to compare the plain text with the key.
            int x = j;
            // The "plain[i] - 'A'" is because we want each char to be on its alphabetical order.
            // this way we can compare it with the key.
            if (plain[i] - 'A' == x)
            {
                printf("%c", toupper(key[j]));
            }
            else if (isalpha(plain[i]) && plain[i] - 'a' == x)
            {
                printf("%c", tolower(key[j]));
            }
        }
        // if it isn't a alphabetical char, just print the plaintext char.
        if (!isalpha(plain[i]))
        {
            printf("%c", plain[i]);
        }
    }
    printf("\n");
    return 0;
}

// function that gets the comand line argument and check if it's valid.
int get_key(int argumentc, string argumentv)
{
    // checks if there is only one key and if there is the exactly number of characters in the key.
    if (argumentc != 2 || strlen(argumentv) != 26)
    {
        return result = 1;
    }
    // checks if there is only alphabetical chars in the input.
    for (int i = 0; i < 26; i++)
    {
        if (!isalpha(argumentv[i]))
        {
            return result = 1;
        }
        // checks if there are two chars equal.
        for (int j = (i + 1); j < 26; j++)
        { // check if two chars are equal
            if ((argumentv[i] == argumentv[j]) ||
                ((argumentv[i] + 32 == argumentv[j]) || (argumentv[i] == argumentv[j] + 32)))
            {
                return result = 1;
            }
        }
        // if everything is alrigth
    }
    return 0;
}
