#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int is_jpgheader(int BUFFER_0, int BUFFER_1, int BUFFER_2, int BUFFER_3);

int main(int argc, char *argv[])
{
    const int chunk = 512;

    // CHECKING POSSIBLE PROBLEMS:
    // Check if the comand line argument is valid
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    // Open the file
    FILE *Rcard = fopen(argv[1], "r");

    // Check if it was possible to open the file
    if (Rcard == NULL)
    {
        printf("File not found\n");
        return 1;
    }
    // END OF POSSIBLE INITIAL PROBLEMS CHECKING

    // Create a buffer to store the open file in reading mode
    uint8_t BUFFER[chunk];
    int counter = 0;
    int image_counter = -1;

    char *filename = malloc(sizeof("%03i.jpg"));
    if (filename == NULL)
    {
        printf("Memory problem\n");
        return 1;
    }
    FILE *image = NULL;

    while (fread(BUFFER, 1, 512, Rcard) == chunk)
    {
        int result = is_jpgheader(BUFFER[0], BUFFER[1], BUFFER[2], BUFFER[3]);

        // If it is the start of a new image
        if (result == 1 && counter == 1)
        {
            fclose(image);
            counter = 0;
        }

        // If it is the middle or last chunks of the image
        if (counter == 1)
        {
            fwrite(BUFFER, 512, 1, image);
        }

        // If is the start of a new image
        if (result == 1 && counter == 0)
        {
            image_counter++;
            sprintf(filename, "%03i.jpg", image_counter);
            image = fopen(filename, "w");
            fwrite(BUFFER, 512, 1, image);
            counter = 1;
        }
    }

    // free the memory allocated and colse the files opened
    free(filename);
    fclose(Rcard);
    fclose(image);
}

int is_jpgheader(int BUFFER_0, int BUFFER_1, int BUFFER_2, int BUFFER_3)
{
    if ((BUFFER_0 == 0xff && BUFFER_1 == 0xd8) && (BUFFER_2 == 0xff && (BUFFER_3 & 0xf0) == 0xe0))
    {
        return 1;
    }
    return 0;
}
