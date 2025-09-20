#include <cs50.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct trie
{
    char university[20];
    struct trie *paths[10];

}trie;


int main (void)
{
    trie *root = malloc(sizeof(trie));
    free(root);

}
