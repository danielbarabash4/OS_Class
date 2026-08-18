#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define LINELEN (80)

char *mygets(char *buf, int len);

int main(int argc, char *argv[])
{
    char str1[LINELEN + 1];
    char str2[LINELEN + 1];

    if (argc != 2)
    {
        return -1;
    }

    while (1)
    {
        if (mygets(str1, LINELEN) == NULL)
            break;
        if (mygets(str2, LINELEN) == NULL)
            break;

        char *myargs[4];
        myargs[0] = argv[1];
        myargs[1] = str1;
        myargs[2] = str2;
        myargs[3] = NULL;

        int rc = fork();

        if (rc < 0)
        {
            exit(-2);
        }
        else if (rc == 0)
        {
            execvp(myargs[0], myargs);
            exit(1);
        }
        else
        {
            int res;
            int wc = wait(&res);
            res = (char)((res / 256) & 255);

            printf("%d\n", res);
        }
    }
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