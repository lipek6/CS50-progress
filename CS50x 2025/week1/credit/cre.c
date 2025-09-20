#include <cs50.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char *reverse (char *card);
bool check_valid(int card);
int length;

int main (void)
{
    // Get input and fint the length of the card
    char *card = get_string("Number: ");
    length = strlen(card);

    // Reverse the card to make operations easier
    char *reversed_card = reverse(card);
    if(reversed_card == NULL)
    {
        return 1;
    }

    // Turn the card(string) into an integer to make calculations
    int integer_reversed_card = atoi(reversed_card);
    printf("%s\n", reversed_card);
    free(reversed_card);

    // Check if the card is valid
    if(check_valid(integer_reversed_card) == false)
    {
        printf("INVALID\n");
        return 0;
    }
    else
    {
        printf("VALID\n");
    }
}

//free reversed card

// Reverses the card
char *reverse (char *card)
{
    char *reversed_card = malloc(sizeof(card));
    if (reversed_card == NULL)
    {
        printf("Error");
        return NULL;
    }
    strcpy(reversed_card, card);
    int j = length - 1;
    for (int i = 0; i < length; i++)
    {
        reversed_card[i] = card[j];
        j--;
    }
    return reversed_card;
}

// Check if the card is valid
bool check_valid(int card)
{
    int sum = 0;

    for(int i = 1; i < (length - 1); i += 2)
    {
        int temp_1 = card / (pow(10, length - i - 1));
        temp_1 = temp_1 % 10;
        temp_1 = temp_1 * 2;
        temp_1 = (temp_1 % 10) + (temp_1 / 10);
        sum += temp_1;
        printf("temp_1 = %i\n", temp_1);
    }

    if (length % 2 == 0)
    {
        sum += card % 10;
    }

    for(int i = 0; i < (length - 1); i += 2)
    {
        int temp_2 = card / (pow(10, length - i - 1));
        temp_2 = temp_2 % 10;
        sum += temp_2;
        printf("temp_2 = %i\n", temp_2);
    }

    if (length % 2 != 0)
    {
        sum += card % 10;
    }

    printf("sum = %i\n", sum);

    if(sum % 10 == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}


//reversed_card += atoi(reversed_card[i]) * 2;
//sum_1 = reversed_card / 10 + reversed_card % 10;





















//int v16, v15, v14, v13, v12, v11, v10, v9, v8, v7, v6, v5, v4, v3, v2, v1;
//
//int main(void)
//{
//    long number;
//    // ask number of the card
//    do
//    {
//        number = get_long("Number: ");
//    } // Greatest number possible
//    while (number <= 0 || number > 9999999999999999);
//
//    // digit positions
//    long digit1A = (number / (long) pow(10, 14)) % 10;
//    long digit2A = (number / (long) pow(10, 13)) % 10;
//    long digit1M = (number / (long) pow(10, 15)) % 10;
//    long digit2M = (number / (long) pow(10, 14)) % 10;
//    long digit1V13 = (number / (long) pow(10, 12)) % 10;
//    long digit1V14 = (number / (long) pow(10, 13)) % 10;
//    long digit1V15 = (number / (long) pow(10, 14)) % 10;
//    long digit1V16 = (number / (long) pow(10, 15)) % 10;
//
//    // print American express
//    if (digit1A == 3 && (digit2A == 4 || digit2A == 7))
//    {
//        printf("AMEX\n");
//    }
//    else if (digit1M == 5 && (digit2M >= 1 && digit2M <= 5)) // print MasterCard
//    {
//        printf("MASTERCARD\n");
//    }
//    else if (digit1V13 == 4 || digit1V14 == 4 || digit1V15 == 4 || digit1V16 == 4) // print Visa
//    {
//        printf("VISA\n");
//    }
//    else
//    {
//        printf("INVALID\n");
//    }
//    // Mastercard                                        //Visa 16dig        //visa 14dig
//    if ((digit1M == 5 && (digit2M >= 1 && digit2M <= 5)) ||
//        (digit1V16 == 4 || (digit1V14 == 4)))
//    {
//        v15 = ((number / 10) % 10) * 2;
//        v13 = (((number / 10) / 100) % 10) * 2;
//        v11 = ((((number / 10) / 100) / 100) % 10) * 2;
//        v9 = (((((number / 10) / 100) / 100) / 100) % 10) * 2;
//        v7 = ((((((number / 10) / 100) / 100) / 100) / 100) % 10) * 2;
//        v5 = (((((((number / 10) / 100) / 100) / 100) / 100) / 100) % 10) * 2;
//        v3 = ((((((((number / 10) / 100) / 100) / 100) / 100) / 100) / 100) % 10) * 2;
//        v1 = (((((((((number / 10) / 100) / 100) / 100) / 100) / 100) / 100) / 100) % 10) * 2;
//
//        v15 = ((v15 / 10) % 10) + (v15 % 10);
//        v13 = ((v13 / 10) % 10) + (v13 % 10);
//        v11 = ((v11 / 10) % 10) + (v11 % 10);
//        v9 = ((v9 / 10) %10) + (v9 % 10);
//        v7 = ((v7 / 10) %10) + (v7 % 10);
//        v5 = ((v5 / 10) %10) + (v5 % 10);
//        v3 = ((v3 / 10) %10) + (v3 % 10);
//        v1 = ((v1 / 10) %10) + (v1 % 10);
//
//        int sum1 = v15 + v13 + v11 + v9 + v7 + v5 + v3 + v1;
//        v16 = number % 10;
//        v14 = (number / 10000) % 10;
//        v12 = (number / 1000000) % 10;
//        v10 = (number / 100000000) % 10;
//        v8 = (number / 10000000000) % 10;
//        v6 = (number / 1000000000000) % 10;
//        v4 = (number / 100000000000000) % 10;
//        v2 = (number / 10000000000000000) % 10;
//        int sum2 = v16 + v14 + v12 + v10 + v8 + v6 + v4 + v2;
//        int result = (sum1 + sum2) % 10;
//
//        if (result == 0)
//        {
//            printf("VALID\n");
//        }
//        else
//        {
//            printf("INVALID\n");
//        }
//    }
//    // America express                                    //Visa15dig //Visa13dig
//    else if ((digit1A == 3 && (digit2A == 4 || digit2A == 7)) ||
//             ((digit1V15 == 4 ) ||
//              (digit1V13 == 4 )))
//    {
//        v14 = ((number / 100) % 10) * 2;
//        v12 = ((number / 10000) % 10) * 2;
//        v10 = ((number / 1000000) % 10) * 2;
//        v8 = ((number / 100000000) % 10) * 2;
//        v6 = ((number / 10000000000) % 10) * 2;
//        v4 = ((number / 1000000000000) % 10) * 2;
//        v2 = ((number / 100000000000000) % 10) * 2;
//
//        v14 = (v14 / 10) + (v14 % 10);
//        v12 = (v12 / 10) + (v12 % 10);
//        v10 = (v10 / 10) + (v10 % 10);
//        v8 = (v8 / 10) + (v8 % 10);
//        v6 = (v6 / 10) + (v6 % 10);
//        v4 = (v4 / 10) + (v4 % 10);
//        v2 = (v2 / 10) + (v2 % 10);
//        int sum1 = v14 + v12 + v10 + v8 + v6 + v4 + v2;
//
//        v15 = ((number / 10) % 10);
//        v13 = (((number / 10) / 100) % 10);
//        v11 = ((((number / 10) / 100) / 100) % 10);
//        v9 = (((((number / 10) / 100) / 100) / 100) % 10);
//        v7 = ((((((number / 10) / 100) / 100) / 100) / 100) % 10);
//        v5 = (((((((number / 10) / 100) / 100) / 100) / 100) / 100) % 10);
//        v3 = ((((((((number / 10) / 100) / 100) / 100) / 100) / 100) / 100) % 10);
//        v1 = (((((((((number / 10) / 100) / 100) / 100) / 100) / 100) / 100) / 100) % 10);
//        int sum2 = v15 + v13 + v11 + v9 + v7 + v5 + v3 + v1;
//
//        int result = (sum1 + sum2) % 10;
//        if (result == 0)
//        {
//            printf("VALID\n");
//        }
//        else
//        {
//            printf("INVALID\n");
//        }
//    }
//}
//
