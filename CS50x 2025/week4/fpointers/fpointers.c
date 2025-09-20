#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int i;
    i = 5;
    int *pi = &i;
    printf("%i is the integer that pi is pointing to\n%p is the address stored in pi\n", *pi, pi);


}
