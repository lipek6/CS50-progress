//Chorando por não saber usar arrays ;()

#include <cs50.h>
#include <stdio.h>

void numbers (float *x, float *y);

int main (void)
{
      //MAIN MENU; opt means the option choose by the user in the MAIN MENU
    int opt = get_int (" WELCOME TO LIPE'S CALCULATOR:\n Press 1 to add or subtract;\n Press 2 to multiply;\n Press 3 to divide;\n");

    float x, y;
    numbers(&x, &y);

    if (opt == 1)
    {
        //number 1 and 2 that will be added
    numbers(&x, &y);
        // Print the result of the sum
        printf ("%.2f\n", x + y);
    }

     else if (opt == 2)
     {
        //number 1 and 2 that will be multiplied

        // Print the result of the multiplication

     }
}




void numbers (float *x, float *y)
{
     // Prompt user for the first number
        *x = get_float ("first number: ");

        // Prompt user for the second number
        *y = get_float ("second number: ");
}
