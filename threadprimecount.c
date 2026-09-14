#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <getopt.h>
#include <pthread.h>

void parseargs(char *argv[], int argc, int *lval, int *uval, int *nval, int *tval);
int isprime(int n);
void *worker(void *arg);

int lval;
int uval;
int total;
char *flagarr = NULL;
int next_num;
pthread_mutex_t next_num_lock = PTHREAD_MUTEX_INITIALIZER;

int main(int argc, char **argv)
{
    int nval = 10;
    int tval = 4;
    int num;
    int count = 0;
    int printed = 0;
    int i;

    lval = 1;
    uval = 100;

    parseargs(argv, argc, &lval, &uval, &nval, &tval);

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
    if (tval < 1)
    {
        fprintf(stderr, "Number of threads must be at least 1\n");
        exit(1);
    }

    total = uval - lval + 1;

    flagarr = (char *)malloc(total * sizeof(char));
    if (flagarr == NULL)
        exit(1);

    next_num = lval;

    // Warm up the isprime cache single-threaded, up to the point where
    // no thread will ever need to grow it again. This lets every thread
    // afterwards only read the cache (no writes), so no lock is needed
    // around isprime() itself.
    isprime(uval);

    pthread_t *threads = (pthread_t *)malloc(tval * sizeof(pthread_t));
    if (threads == NULL)
        exit(1);

    for (i = 0; i < tval; i++)
    {
        if (pthread_create(&threads[i], NULL, worker, NULL) != 0)
        {
            perror("pthread_create");
            exit(1);
        }
    }

    for (i = 0; i < tval; i++)
        pthread_join(threads[i], NULL);

    free(threads);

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

    free(flagarr);
    pthread_mutex_destroy(&next_num_lock);
    return 0;
}

void *worker(void *arg)
{
    int num;

    while (1)
    {
        pthread_mutex_lock(&next_num_lock);
        num = next_num;
        if (num <= uval)
            next_num++;
        pthread_mutex_unlock(&next_num_lock);

        if (num > uval)
            break;

        flagarr[num - lval] = isprime(num) ? 1 : 0;
    }

    return NULL;
}

void parseargs(char *argv[], int argc, int *lval, int *uval, int *nval, int *tval)
{
    int ch;

    opterr = 0;
    while ((ch = getopt(argc, argv, "l:u:n:t:")) != -1)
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
        case 't':
            *tval = atoi(optarg);
            break;
        case '?':
            if ((optopt == 'l') || (optopt == 'u') || (optopt == 'n') || (optopt == 't'))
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