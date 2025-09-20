#include <stdio.h>
#include <stdlib.h>
#include <cs50.h>

typedef struct node
{
    int number;
    struct node *next;
} node;

int main(void)
{
    node *list = NULL;
    node *n = NULL;

    for(int i = 0; i < 3; i++)
    {
        n = malloc(sizeof(node));
        if (n == NULL)
        {

            while(n !=NULL)
            {
                node *next = n->next;
                free(n);
                n = next;
            }
            return 1;
        }
        int last_number = n->number;
        n->number = get_int("Number: ");
        n->next = NULL;

        //If list is empty
        if (list == NULL)
        {
            list = n;
        }


        //If list has number already

        //If new number is less than the last number
        if(n->number < last_number)
        {
            n->next = NULL;
            n->next = list;
            list = n;
        }
        if (n->number > last_number)
        {
            for(node *ptr = list; ptr != NULL; ptr = ptr->next)
            {
                //If at end of list
                if (ptr->next == NULL)
                {
                    ptr->next = n;
                    break;
                }
            }
        }


    }

    for (node *ptr = list; ptr != NULL; ptr = ptr->next)
    {
        printf("%i\n", ptr->number);
    }

    node *ptr = list;
    while(ptr !=NULL)
    {
        node *next = ptr->next;
        free(ptr);
        ptr = next;
    }


    return 0;
}


