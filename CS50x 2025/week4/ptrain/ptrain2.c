#include <stdio.h>
#include <stdlib.h>

int main (void)
{
    FILE *input = fopen("funny.txt", "r");
    char *buffer = malloc(sizeof(*input));
    fread(buffer, 1, sizeof(*input), input);
    printf("%s", buffer);
    free(buffer);
}
