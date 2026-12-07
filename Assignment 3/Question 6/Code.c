/* Programmer: Abdul Hayee Kamboh 
Program: First N Ramanujan–Hardy Taxicab Numbers
Roll No: 26K-0026
Section: BSAI-1A */

#include <stdio.h>
#include <stdlib.h>
typedef struct
{
    unsigned long long sum;
    int a, b;
} Pair;

int compare(const void *x, const void *y)
{
    const Pair *p = (const Pair *)x;
    const Pair *q = (const Pair *)y;

    if (p->sum < q->sum) return -1;
    if (p->sum > q->sum) return 1;
    return p->a - q->a;
}

int scan(Pair *pairs, int total, unsigned long long maxSum, int N, int show)
{
    int found = 0;
    int i = 0;

    while (i < total && pairs[i].sum <= maxSum && found < N)
    {
        int j = i;
        while (j < total && pairs[j].sum == pairs[i].sum)
            j++;

        if (j - i >= 2)   
        {
            found++;
            if (show)
            {
                unsigned long long s = pairs[i].sum;
                printf("%d. %llu = %d^3 + %d^3 = %d^3 + %d^3\n", found, s,
                       pairs[i].a, pairs[i].b, pairs[i + 1].a, pairs[i + 1].b);
            }
        }
        i = j;
    }
    return found;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }

    int N = atoi(argv[1]);
    if (N < 1)
    {
        printf("Error: N must be 1 or greater.\n");
        return 1;
    }

    int limit = 20;

    while (1)
    {
        int total = limit * (limit + 1) / 2;
        Pair *pairs = (Pair *)malloc(total * sizeof(Pair));
        if (pairs == NULL)
        {
            printf("Error: out of memory.\n");
            return 1;
        }

        int k = 0;
        for (int a = 1; a <= limit; a++)
        {
            for (int b = a; b <= limit; b++)
            {
                unsigned long long ca = (unsigned long long)a * a * a;
                unsigned long long cb = (unsigned long long)b * b * b;
                pairs[k].sum = ca + cb;
                pairs[k].a = a;
                pairs[k].b = b;
                k++;
            }
        }

        qsort(pairs, total, sizeof(Pair), compare);

        unsigned long long maxSum = (unsigned long long)limit * limit * limit;

        if (scan(pairs, total, maxSum, N, 0) >= N)
        {
            scan(pairs, total, maxSum, N, 1);
            free(pairs);
            break;
        }

        free(pairs);
        limit = limit * 2;   
    }
    return 0;
}
