#include <stdio.h>

static char c[50];
int input = 0;

void E(), EPRIME();

int main()
{
    printf("Enter a String (end with $): ");
    scanf("%s", c);

    E();

    if (c[input] == '$')
        printf("Valid String\n");
    else
        printf("Invalid String\n");

    return 0;
}

void E()
{
    if (c[input] == 'i')
    {
        input++;
        EPRIME();
    }
}

void EPRIME()
{
    if (c[input] == '+')
    {
        input++;

        if (c[input] == 'i')
            input++;

        EPRIME();
    }
    else
        return;
}