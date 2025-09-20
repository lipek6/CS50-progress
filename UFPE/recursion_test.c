#include<stdio.h>
int seq (int n);

int main (void)
{
    int n;
    scanf("%i", &n);
    printf("%i", seq(n));
}

int seq (int n)
{
    if (n == 2)
    {
        return 1;
    }
    else if (n == 1)
    {
        return 2;
    }
    else
    {
        return 2*seq(n-1) + seq(n-2);
    }
}
