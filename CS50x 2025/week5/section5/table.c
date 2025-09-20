#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cs50.h>
#include <ctype.h>

typedef struct node
{
    char* phrase;
    struct node *next;
}node;
int hash(string phrase);
node *table[26];

int main(void)
{
    for(int i = 0; i < 3; i++)
    {
        char *phrase = get_string("New phrase: ");

        int bucket = hash(phrase);
        printf("%s is in the bucket %i\n", phrase, bucket);


    }

}


int hash(string phrase)
{
    //Check first char of the phrase
    return toupper(phrase[0]) - 'A';
}
