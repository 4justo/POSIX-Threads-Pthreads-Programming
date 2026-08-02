
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define ITEMS 10

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;
int count = 0;

pthread_mutex_t mutex;
sem_t empty;
sem_t full;

/* Display current buffer */
void displayBuffer()
{
    printf("Buffer: [ ");

    for (int i = 0; i < BUFFER_SIZE; i++)
    {
        if (buffer[i] == 0)
            printf("_ ");
        else
            printf("%d ", buffer[i]);
    }

    printf("]\n");
}

/* Producer Thread */
void *producer(void *arg)
{
    for (int i = 1; i <= ITEMS; i++)
    {
        sem_wait(&empty);

        pthread_mutex_lock(&mutex);

        buffer[in] = i;
        in = (in + 1) % BUFFER_SIZE;
        count++;

        printf("\n[Producer Thread]\n");
        printf("Produced Product : %d\n", i);
        printf("Buffer Status    : %d/%d\n", count, BUFFER_SIZE);
        displayBuffer();

        pthread_mutex_unlock(&mutex);

        sem_post(&full);

        sleep(1);
    }

    pthread_exit(NULL);
}

/* Consumer Thread */
void *consumer(void *arg)
{
    for (int i = 1; i <= ITEMS; i++)
    {
        sem_wait(&full);

        pthread_mutex_lock(&mutex);

        int item = buffer[out];
        buffer[out] = 0;
        out = (out + 1) % BUFFER_SIZE;
        count--;

        printf("\n[Consumer Thread]\n");
        printf("Consumed Product : %d\n", item);
        printf("Buffer Status    : %d/%d\n", count, BUFFER_SIZE);
        displayBuffer();

        pthread_mutex_unlock(&mutex);

        sem_post(&empty);

        sleep(2);
    }

    pthread_exit(NULL);
}

int main()
{
    pthread_t producerThread;
    pthread_t consumerThread;

    pthread_mutex_init(&mutex, NULL);

    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    pthread_create(&producerThread, NULL, producer, NULL);
    pthread_create(&consumerThread, NULL, consumer, NULL);

    pthread_join(producerThread, NULL);
    pthread_join(consumerThread, NULL);

    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    printf("\nAll products processed successfully.\n");

    return 0;
}