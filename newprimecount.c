#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <getopt.h>
#include <sys/mman.h>
#include <sys/wait.h>

void parseargs(char *argv[], int argc, int *lval, int *uval, int *nval, int *pval);
int isprime(int n);

int main(int argc, char **argv)
{
    int lval = 1;
    int uval = 100;
    int nval = 10;
    int pval = 4;
    char *flagarr = NULL;
    int num;
    int total;
    int count = 0;
    int printed = 0;
    int i;

    parseargs(argv, argc, &lval, &uval, &nval, &pval);

    if (uval < lval)
    {
        fprintf(stderr, "Upper bound should not be smaller then lower bound\n");
        exit(1);
    }
    if (lval < 2)
    {
        lval = 2;
        uval = (uval > 1) ? uval : 1;
    }
    if (pval < 1)
    {
        fprintf(stderr, "Number of processes must be at least 1\n");
        exit(1);
    }

    total = uval - lval + 1;

    flagarr = (char *)mmap(NULL, total * sizeof(char),
                            PROT_READ | PROT_WRITE,
                            MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (flagarr == MAP_FAILED)
    {
        perror("mmap");
        exit(1);
    }

    for (i = 0; i < pval; i++)
    {
        pid_t pid = fork();

        if (pid < 0)
        {
            perror("fork");
            exit(1);
        }
        else if (pid == 0)
        {
            int idx;
            for (idx = i; idx < total; idx += pval)
            {
                num = lval + idx;
                flagarr[idx] = isprime(num) ? 1 : 0;
            }
            exit(0);
        }
    }

    for (i = 0; i < pval; i++)
        wait(NULL);

    for (num = lval; num <= uval; num++)
        if (flagarr[num - lval])
            count++;

    printf("Found %d primes%c\n", count, count ? ':' : '.');
    for (num = lval; num <= uval && printed < nval; num++)
        if (flagarr[num - lval])
        {
            printed++;
            int more = (printed < nval) && (printed < count);
            printf("%d%c", num, more ? ',' : '\n');
        }

    munmap(flagarr, total * sizeof(char));
    return 0;
}

void parseargs(char *argv[], int argc, int *lval, int *uval, int *nval, int *pval)
{
    int ch;

    opterr = 0;
    while ((ch = getopt(argc, argv, "l:u:n:p:")) != -1)
        switch (ch)
        {
        case 'l':
            *lval = atoi(optarg);
            break;
        case 'u':
            *uval = atoi(optarg);
            break;
        case 'n':
            *nval = atoi(optarg);
            break;
        case 'p':
            *pval = atoi(optarg);
            break;
        case '?':
            if ((optopt == 'l') || (optopt == 'u') || (optopt == 'n') || (optopt == 'p'))
                fprintf(stderr, "Option -%c requires an argument.\n", optopt);
            else if (isprint(optopt))
                fprintf(stderr, "Unknown option `-%c'.\n", optopt);
            else
                fprintf(stderr, "Unknown option character `\\x%x'.\n", optopt);
            exit(1);
        default:
            exit(1);
        }
}

int isprime(int n)
{
    static int *primes = NULL;
    static int size = 0;
    static int maxprime;
    int root;
    int i;

    if (primes == NULL)
    {
        primes = (int *)malloc(2 * sizeof(int));
        if (primes == NULL)
            exit(1);
        size = 2;
        primes[0] = 2;
        primes[1] = 3;
        maxprime = 3;
    }

    root = (int)(sqrt(n));

    while (root > maxprime)
        for (i = maxprime + 2;; i += 2)
            if (isprime(i))
            {
                size++;
                primes = (int *)realloc(primes, size * sizeof(int));
                if (primes == NULL)
                    exit(1);
                primes[size - 1] = i;
                maxprime = i;
                break;
            }

    if (n <= 0)
        return -1;
    if (n == 1)
        return 0;

    for (i = 0; ((i < size) && (root >= primes[i])); i++)
        if ((n % primes[i]) == 0)
            return 0;
    return 1;
}