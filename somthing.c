#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>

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

    int fd1[2], fd2[2];

    if (pipe(fd1) == -1 || pipe(fd2) == -1)
    {
        perror("pipe failed");
        return 1;
    }

    pid_t firstProcess = fork();

    if (firstProcess < 0)
    {
        perror("fork failed");
        return 1;
    }
    else if (firstProcess == 0)
    {
        dup2(p2c0[0], STDIN_FILENO);
        dup2(c2p[1], STDOUT_FILENO);
    }
}