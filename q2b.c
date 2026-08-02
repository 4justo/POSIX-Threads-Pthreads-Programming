#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_DEPOSITS 10000
#define DEPOSIT_AMOUNT 1000

long long balance = 0;

/* Declare mutex */
pthread_mutex_t mutex;

void *deposit(void *arg)
{
    for (int i = 0; i < NUM_DEPOSITS; i++)
    {
        pthread_mutex_lock(&mutex);

        balance += DEPOSIT_AMOUNT;

        pthread_mutex_unlock(&mutex);
    }

    pthread_exit(NULL);
}

int main()
{
    pthread_t threads[NUM_THREADS];

    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, deposit, NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);

    printf("\nExpected Balance : %d\n",
           NUM_THREADS * NUM_DEPOSITS * DEPOSIT_AMOUNT);

    printf("Actual Balance   : %lld\n", balance);

    return 0;
}