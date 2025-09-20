#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int result = 0;
string plain;
int check_key(int argumentc2, string argumentv1);
string prompt_plaintext(void);
int print_ciphertext(string p, int k);

int main(int argc, string argv[])
{
    check_key(argc, argv[1]);
    if (result != 1)
    {
        prompt_plaintext();
        int rotation = atoi(argv[1]);
        print_ciphertext(plain, rotation);
        return 0;
    }
    else
    {
        return 1;
    }
}

int check_key(int argumentc2, string argumentv1)
{
    if (argumentc2 != 2)
    {
        printf("Usage: ./caesar key\n");
        return result = 1;
    }

    for (int i = 0, length = strlen(argumentv1); i < length; i++)
    {
        if (argumentv1[i] < '0' || argumentv1[i] > '9')
        {
            printf("Usage: ./caesar key\n");
            return result = 1;
        }
    }
    return 0;
}

string prompt_plaintext(void)
{
    plain = get_string("plaintext:  ");
    return plain;
}

int print_ciphertext(string p, int k)
{
    string c = p;
    printf("ciphertext: ");

    if (k > 25)
    {
        k = k % 26;
    }

    for (int i = 0, length = strlen(p); i < length; i++)
    {
        if ((p[i] >= 'a' && p[i] <= 'z') || (p[i] >= 'A' && p[i] <= 'Z'))
        {
            if (p[i] >= 'a' && p[i] <= 'z')
            {
                c[i] = (p[i] - 'a' + k) % 26 + 'a';
            }
            else
            {
                c[i] = (p[i] - 'A' + k) % 26 + 'A';
            }
            printf("%c", c[i]);
        }
        else
        {
            printf("%c", p[i]);
        }
    }
    printf("\n");
    return 0;
}
