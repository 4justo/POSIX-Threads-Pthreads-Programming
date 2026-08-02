
#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 5

void *workerTask(void *arg)
{
    int taskNumber = *(int *)arg;

    
    printf("Thread ID   : %lu\n", (unsigned long)pthread_self());
    printf("Task Number : %d\n", taskNumber);
    printf("Message     : Task %d has started execution.\n", taskNumber);

    pthread_exit(NULL);
}

int main()
{
    pthread_t threads[NUM_THREADS];
    int taskNumbers[NUM_THREADS];

    printf("Creating Worker Threads...\n\n");

    for (int i = 0; i < NUM_THREADS; i++)
    {
        taskNumbers[i] = i + 1;

        pthread_create(&threads[i],
                       NULL,
                       workerTask,
                       &taskNumbers[i]);
    }

    /* Small delay so threads finish before program exits */
    pthread_exit(NULL);
}