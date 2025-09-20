// Implements a dictionary's functionality

#include "dictionary.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// Number of words into the dictionary
unsigned int number_of_words = 0;

// TODO: Choose number of buckets in hash table
const unsigned int N = 70;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    node *ptr;

    ptr = table[hash(word)];
    while (ptr != NULL)
    {
        if (strcasecmp(ptr->word, word) == 0)
        {
            return true;
        }
        ptr = ptr->next;
    }
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    int result0 = toupper(word[0]) - 'A';
    int result1 = toupper(word[1]) - 'A';

    if (result1 < 0)
    {
        return (result0);
    }
    return (result0 + result1) % N;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO
    // Open the dictionary
    FILE *Read_dictionary = fopen(dictionary, "r");
    if (Read_dictionary == NULL)
    {
        printf("Failed load of the dictionary.\n");
        return false;
    }

    // Read each word of the dictionary
    char BUFFER[LENGTH + 1];

    while (fscanf(Read_dictionary, "%s", BUFFER) != EOF)
    {
        node *n = malloc(sizeof(node));
        if (n == NULL)
        {
            fclose(Read_dictionary);
            printf("Failed load of the dictionary.\n");
            return false;
        }

        strcpy(n->word, BUFFER);
        n->next = NULL;

        // Hash each readed word of the dictionary
        int hash_code = hash(n->word);
        n->next = table[hash_code];
        table[hash_code] = n;

        // Update the number of words into the dictionary
        number_of_words++;
    }
    // close the dictionary
    fclose(Read_dictionary);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return number_of_words;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    node *cleaner1;

    for (int i = 0; i < N; i++)
    {
        cleaner1 = table[i];
        while (cleaner1 != NULL)
        {
            table[i] = cleaner1->next;
            free(cleaner1);
            cleaner1 = table[i];
        }
    }
    return true;
}
