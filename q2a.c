#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_DEPOSITS 10000
#define DEPOSIT_AMOUNT 1000

long long balance = 0;   // Shared bank balance

void *deposit(void *arg)
{
    for (int i = 0; i < NUM_DEPOSITS; i++)
    {
        balance += DEPOSIT_AMOUNT;
    }

    pthread_exit(NULL);
}

int main()
{
    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, deposit, NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("\nExpected Balance : %d\n",
           NUM_THREADS * NUM_DEPOSITS * DEPOSIT_AMOUNT);

    printf("Actual Balance   : %lld\n", balance);

    return 0;
}