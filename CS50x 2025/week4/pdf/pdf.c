#include <cs50.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("please provide only one filename\n");
        return 1;
    }

    FILE *input = fopen(argv[1], "r");

    if (input == NULL)
    {
        printf("File problem\n");
        return 2;
    }


    uint8_t buffer[4];

    uint8_t signature[] = {0x25, 0x50, 0x44, 0x46};

    fread(buffer, sizeof(uint8_t), 4, input);

    for (int i = 0; i < 4; i++)
    {
        if(signature[i] != buffer[i])
        {
            printf("This is not a pdf!\n");
            fclose(input);
            return 0;
        }
    }
    printf("Succes!\n");

    fclose(input);

    return 0;

}
