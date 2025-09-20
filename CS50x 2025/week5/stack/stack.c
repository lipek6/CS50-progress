#include <ctype.h>
#include <stdio.h>

#define LENGTH 10
typedef struct stack
{
    int data[LENGTH];
    int top;
}stack;

void push (stack *s, int input);
int pop (stack *sptr);


int main (void)
{
    stack s;
    s.top = 0;
    int input;

    for (int i = 0; i < LENGTH; i++)
    {
        printf("What value do you want to put in the stack? ");
        scanf("%i", &input);
        push(&s, input);
        printf("Value strored = %i\nNew top = %i\n", s.data[i], s.top);
    }
    printf("Do you want to remove the last value from the stack? y/n\n");
    char option;
    scanf("%c", &option);

    if(option == 'n')
    {
        printf("Your full stack is:\n");
        for (int i = 0; i < s.top + 1; i++)
        {
            printf("%i\n", s.data[i]);
        }
        return 0;
    }
    else
    {
        while(option == 'y' || s.top >= 0)
        {
            scanf("%c", &option);
            printf("Do you want to remove the last value from the stack? y/n");
            int x = pop(&s);
            printf("\nYou removed %i from the stack\n", x);
        }
        printf("Your full stack is:\n");
        for (int i = 0; i < s.top + 1; i++)
        {
            printf("%i\n", s.data[i]);
        }
        return 0;
    }
}


void push (stack *sptr, int input)
{
    sptr->data[sptr->top] = input;
    sptr->top++;
}

int pop (stack *sptr)
{
    int value_removed = sptr->data[sptr->top];
    sptr->top--;
    return value_removed;
}
