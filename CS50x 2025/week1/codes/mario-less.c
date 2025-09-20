#include <cs50.h>
#include <stdio.h>

void print_row(int spaces, int bricks);
int main (void)
{
 int h;
    do
    {
    h = get_int ("Height: ");
    }
    while (h < 1);

//h is the number of times that this loop will run
    for (int i = 0; i < h; i++)
    {
        print_row(h - i - 1, i + 1);
        printf ("\n");
    }
}
//bricks is the number of times that this loop will run
void print_row(int spaces, int bricks)
{
    for (int j = 0; j < spaces; j++)
      {
     printf (" ");
      }


    for (int i = 0; i < bricks; i++)
    {
        printf ("#");
    }


}
