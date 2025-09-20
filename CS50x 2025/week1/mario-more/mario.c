#include <cs50.h>
#include <stdio.h>

void get_height(void);
void print_pyramids2gap(void);
void print_row(int spaces, int bricks);

int h;

int main(void)
{
    get_height();
    print_pyramids2gap();
}

// that code prints the pyramids rows
void print_row(int spaces, int bricks)
{
    for (int i = 0; i < spaces; i++)
    {
        printf(" ");
    }

    for (int i = 0; i < bricks; i++)
    {
        printf("#");
    }
    printf("  ");

    for (int i = 0; i < bricks; i++)
    {
        printf("#");
    }
    printf("\n");
}

// ask the user for the height
void get_height(void)
{
    do
    {
        // height of the pyramids with a gap of two spaces between then
        h = get_int("Height: ");
    }
    while (h < 1 || h > 8);
}

void print_pyramids2gap(void)
{
    // h is the height, but also the number of times that this loop will run
    for (int i = 0; i < h; i++)
    {
        print_row(h - i - 1, i + 1);
    }
}
