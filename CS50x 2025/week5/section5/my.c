#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <cs50.h>

typedef struct node
{
    char* phrase;
    struct node *next;
}node;

bool unload(node *list);


int main (void)
{
    node *list = NULL;
    node *n = NULL;
    int size= get_int("How big do you want your list to be? ");

    for (int i = 0; i < size; i++)
    {
        n = malloc(sizeof(node));
        if (n == NULL)
        {
            return 1;
        }

        n->phrase = get_string("New phrase: ");
        n->next = list;
        list = n;
        printf("%s\n", n->phrase);
    }

    if(unload(list) == false)
    {
        printf("Error freeing the list.\n");
        return 1;
    }
    printf("List freed.\n");
    return 0;

}

bool unload(node *list)
{
    node *ptr = list;
    while(ptr != NULL)
    {
        ptr = list->next;
        free(list);
        list = ptr;
    }
    if (ptr == NULL)
    {
        return true;
    }
    return false;



}

