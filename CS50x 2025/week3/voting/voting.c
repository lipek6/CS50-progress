#include <cs50.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#define MAX 9

typedef struct
{
    string name;
    int votes;
}
candidate;






int main (int argc, string argv[])
{
    int numberofcandidates = (argc - 1);
    candidate candidates[numberofcandidates];

    for (int i = 0; i < numberofcandidates; i++)
    {
        candidates[i].name = argv[i+1];
        candidates[i].votes = 0;

    }

    int numberofvoters = get_int("Number of voters: ");



    for (int i = 0; i < numberofvoters; i++)
    {
        string voteoption = get_string ("vote:");

        for (int j = 0; j < numberofcandidates; j++)
        {
            if (strcmp(voteoption, candidates[j].name) == 0)
            {
                candidates[j].votes++;
            }
        }
    }
    int highest_numberofvotes = 0;
    for (int i = 0; i < numberofcandidates; i++)
    {
        if (candidates[i].votes > highest_numberofvotes)
        {
            highest_numberofvotes = candidates[i].votes;
        }
    }
    for (int i = 0; i < numberofcandidates; i++)
    {
        if (candidates[i].votes == highest_numberofvotes)
        {
            printf("%s\n", candidates[i].name);
        }
    }
}
