#include <stdio.h>
#include <stdlib.h>

int main (void)
{
    printf("value: ");
    int value;
    scanf("%i", &value);
    int *pointer = &value;
    printf("%i\n", (*pointer * 2));

}
