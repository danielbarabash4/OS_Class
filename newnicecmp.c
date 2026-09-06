#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define LINELEN (80)

char *mygets(char *buf, int len);
int mygeti();

int main(int argc, char *argv[])
{
    char *cmpstr[] = {"lexcmp", "lencmp"};
    int veclen = sizeof(cmpstr) / sizeof(char *);
    char str1[LINELEN + 1];
    char str2[LINELEN + 1];
    int index;
    int res;
    char readbuf[32];

    int p2c0[2], p2c1[2], c2p[2];

    if (pipe(p2c0) == -1 || pipe(p2c1) == -1 || pipe(c2p) == -1)
        return -2;

    pid_t child0 = fork();
    if (child0 < 0)
        return -2;

    if (child0 == 0)
    {
        dup2(p2c0[0], STDIN_FILENO);
        dup2(c2p[1], STDOUT_FILENO);

        close(p2c0[0]); close(p2c0[1]);
        close(p2c1[0]); close(p2c1[1]);
        close(c2p[0]);  close(c2p[1]);

        execl("./loopcmp", "loopcmp", "lexcmp", NULL);
        exit(-2);
    }

    pid_t child1 = fork();
    if (child1 < 0)
        return -2;

    if (child1 == 0)
    {
        dup2(p2c1[0], STDIN_FILENO);
        dup2(c2p[1], STDOUT_FILENO);

        close(p2c0[0]); close(p2c0[1]);
        close(p2c1[0]); close(p2c1[1]);
        close(c2p[0]);  close(c2p[1]);

        execl("./loopcmp", "loopcmp", "lencmp", NULL);
        exit(-2);
    }

    close(p2c0[0]);
    close(p2c1[0]);
    close(c2p[1]);

    while (1)
    {
        printf("Please enter first string:\n");
        if (mygets(str1, LINELEN) == NULL)
            break;
        printf("Please enter second string:\n");
        if (mygets(str2, LINELEN) == NULL)
            break;
        do {
            printf("Please choose:\n");
            for (int i = 0; i < veclen; i++)
                printf("%d - %s\n", i, cmpstr[i]);
            index = mygeti();
        } while ((index < 0) || (index >= veclen));

        int target_in = (index == 0) ? p2c0[1] : p2c1[1];

        char msg[256];
        sprintf(msg, "%s\n%s\n", str1, str2);
        write(target_in, msg, strlen(msg));

        int bytes_read = read(c2p[0], readbuf, sizeof(readbuf) - 1);
        if (bytes_read <= 0)
            break;

        readbuf[bytes_read] = '\0';
        res = atoi(readbuf);

        printf("%s(%s, %s) == %d\n", cmpstr[index], str1, str2, res);
        fflush(stdout);
    }

    close(p2c0[1]);
    close(p2c1[1]);
    close(c2p[0]);

    wait(NULL);
    wait(NULL);

    return 0;
}

char *mygets(char *buf, int len)
{
    char *retval;

    retval = fgets(buf, len, stdin);
    buf[len] = '\0';
    if (buf[strlen(buf) - 1] == 10)
        buf[strlen(buf) - 1] = '\0';
    else if (retval)
        while (getchar() != '\n');

    return retval;
}

int mygeti()
{
    int ch;
    int retval = 0;

    while (isspace(ch = getchar()));
    while (isdigit(ch))
    {
        retval = retval * 10 + ch - '0';
        ch = getchar();
    }
    while (ch != '\n')
        ch = getchar();
    return retval;
}