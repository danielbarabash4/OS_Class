#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define LINELEN (80)

int lencmp(const char *str1, const char *str2);
int lexcmp(const char *str1, const char *str2);
char *mygets(char *buf, int len);
int mygeti();

int main(int argc, char *argv[])
{
    int (*cmpfunc[])(const char *, const char *) = {lexcmp, lencmp};
    char *cmpstr[] = {"lexcmp", "lencmp"};
    int veclen = sizeof(cmpstr) / sizeof(char *);
    char str1[LINELEN + 1];
    char str2[LINELEN + 1];
    int index;

    while (1)
    {
        printf("Please enter first string:\n");
        if (mygets(str1, LINELEN) == NULL)
            break;
        printf("Please enter second string:\n");
        if (mygets(str2, LINELEN) == NULL)
            break;
        do
        {
            printf("Please choose:\n");
            for (int i = 0; i < veclen; i++)
                printf("%d - %s\n", i, cmpstr[i]);
            index = mygeti();
        } while ((index < 0) || (index >= veclen));
        printf("%s(%s, %s) == %d\n", cmpstr[index], str1, str2, cmpfunc[index](str1, str2));
        fflush(stdout);
    }
    return 0;
}

int lencmp(const char *str1, const char *str2)
{
    int val;
    val = strlen(str1) - strlen(str2);
    if (val < 0)
        return 1;
    if (val > 0)
        return 2;
    return 0;
}

int lexcmp(const char *str1, const char *str2)
{
    int val;

    val = strcmp(str1, str2);
    if (val < 0)
        return 1;
    if (val > 0)
        return 2;
    return 0;
}

char *mygets(char *buf, int len)
{
    char *retval;

    retval = fgets(buf, len, stdin);
    buf[len] = '\0';
    if (buf[strlen(buf) - 1] == 10) /* trim \r */
        buf[strlen(buf) - 1] = '\0';
    else if (retval)
        while (getchar() != '\n')
            ; /* get to eol */

    return retval;
}

int mygeti()
{
    int ch;
    int retval = 0;

    while (isspace(ch = getchar()))
        ;
    while (isdigit(ch))
    {
        retval = retval * 10 + ch - '0';
        ch = getchar();
    }
    while (ch != '\n')
        ch = getchar();
    return retval;
}
