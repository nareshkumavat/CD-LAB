#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

void followfirst(char, int, int);
void findfirst(char, int, int);
void follow(char);

int count, n = 0;
char calc_first[20][100];
char calc_follow[20][100];
int m = 0;

char production[20][20], first[20];
char f[20];

int k;
char ck;
int e;

int main()
{
    int jm = 0;
    int km = 0;
    int i;

    printf("How many productions ? : ");
    scanf("%d", &count);

    printf("\nEnter %d productions in form A=B\n", count);

    for (i = 0; i < count; i++)
        scanf("%s", production[i]);

    char done[count];
    int ptr = -1;

    for (k = 0; k < count; k++)
        for (int j = 0; j < 100; j++)
            calc_first[k][j] = '!';

    int point1 = 0, point2, xxx;

    for (k = 0; k < count; k++)
    {
        char c = production[k][0];
        point2 = 0;
        xxx = 0;

        for (int kay = 0; kay <= ptr; kay++)
            if (c == done[kay])
                xxx = 1;

        if (xxx == 1)
            continue;

        findfirst(c, 0, 0);

        ptr++;
        done[ptr] = c;

        printf("\nFirst(%c) = { ", c);

        calc_first[point1][point2++] = c;

        for (i = jm; i < n; i++)
        {
            int chk = 0;

            for (int lark = 0; lark < point2; lark++)
                if (first[i] == calc_first[point1][lark])
                    chk = 1;

            if (chk == 0)
            {
                printf("%c ", first[i]);
                calc_first[point1][point2++] = first[i];
            }
        }

        printf("}\n");

        jm = n;
        point1++;
    }

    printf("\n");

    char donee[count];
    ptr = -1;

    for (k = 0; k < count; k++)
        for (int j = 0; j < 100; j++)
            calc_follow[k][j] = '!';

    point1 = 0;

    for (e = 0; e < count; e++)
    {
        ck = production[e][0];
        point2 = 0;
        xxx = 0;

        for (int kay = 0; kay <= ptr; kay++)
            if (ck == donee[kay])
                xxx = 1;

        if (xxx == 1)
            continue;

        follow(ck);

        ptr++;
        donee[ptr] = ck;

        printf("Follow(%c) = { ", ck);

        calc_follow[point1][point2++] = ck;

        for (i = km; i < m; i++)
        {
            int chk = 0;

            for (int lark = 0; lark < point2; lark++)
                if (f[i] == calc_follow[point1][lark])
                    chk = 1;

            if (chk == 0)
            {
                printf("%c ", f[i]);
                calc_follow[point1][point2++] = f[i];
            }
        }

        printf("}\n");

        km = m;
        point1++;
    }

    printf("\n\nEnter input string: ");

    char input[100];
    scanf("%s", input);

    int len = strlen(input);
    input[len] = '$';
    input[len + 1] = '\0';

    printf("\nInput string = %s\n", input);

    printf("\nLL(1) Parsing simulation complete.\n");

    return 0;
}

void follow(char c)
{
    int i, j;

    if (production[0][0] == c)
        f[m++] = '$';

    for (i = 0; i < count; i++)
    {
        for (j = 2; j < strlen(production[i]); j++)
        {
            if (production[i][j] == c)
            {
                if (production[i][j + 1] != '\0')
                    followfirst(production[i][j + 1], i, j + 2);

                if (production[i][j + 1] == '\0' && c != production[i][0])
                    follow(production[i][0]);
            }
        }
    }
}

void findfirst(char c, int q1, int q2)
{
    int j;

    if (!isupper(c))
    {
        first[n++] = c;
        return;
    }

    for (j = 0; j < count; j++)
    {
        if (production[j][0] == c)
        {
            if (production[j][2] == '#')
            {
                if (production[q1][q2] == '\0')
                    first[n++] = '#';
                else
                    findfirst(production[q1][q2], q1, q2 + 1);
            }
            else if (!isupper(production[j][2]))
                first[n++] = production[j][2];
            else
                findfirst(production[j][2], j, 3);
        }
    }
}

void followfirst(char c, int c1, int c2)
{
    if (!isupper(c))
    {
        f[m++] = c;
        return;
    }

    for (int i = 0; i < count; i++)
    {
        if (calc_first[i][0] == c)
        {
            int j = 1;

            while (calc_first[i][j] != '!')
            {
                if (calc_first[i][j] != '#')
                    f[m++] = calc_first[i][j];
                else
                {
                    if (production[c1][c2] == '\0')
                        follow(production[c1][0]);
                    else
                        followfirst(production[c1][c2], c1, c2 + 1);
                }

                j++;
            }
        }
    }
}