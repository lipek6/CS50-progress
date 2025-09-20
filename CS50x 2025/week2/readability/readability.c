#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int analyze_text(string text);
float calculate_coleman(float w, float l, float s);
void print_result(void);
int letters = 0;
float result = 0;
int sentences = 0;
int words = 1;

int main(void)
{
    // Prompt the user for an input
    string text = get_string("Text: ");

    // Distinguish what are word, what are spaces, what are sentences
    analyze_text(text);

    // Calculate the grade
    calculate_coleman(words, letters, sentences);

    // Print the result
    print_result();
}

int analyze_text(string text)
{
    for (int i = 0, length = strlen(text); i < length; i++)
    {
        if (text[i] == ' ')
        {
            words++;
        }
        if ((text[i] >= 'a' && text[i] <= 'z') || (text[i] >= 'A' && text[i] <= 'Z'))
        {
            letters++;
        }
        if (text[i] == '.' || (text[i] == '?' || text[i] == '!'))
        {
            sentences++;
        }
    }
    return words;
    return letters;
    return sentences;
}
float calculate_coleman(float w, float l, float s)
{
    result = (0.0588 * (100 * (l / w))) - (0.296 * (100 * (s / w))) - 15.8;
    result = round(result);
    return result;
}
void print_result(void)
{
    if (result >= 16)
    {
        printf("Grade 16+\n");
    }
    else if (result <= 1)
    {
        printf("Before Grade 1\n");
    }
    else
    {
        printf("Grade %i\n", (int) result);
    }
}
