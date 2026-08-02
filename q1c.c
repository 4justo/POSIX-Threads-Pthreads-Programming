#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

/* Worker thread function */
void *workerTask(void *arg)
{
    /* Receive the task number from the main thread */
    int taskNumber = *(int *)arg;

    printf("-------------------------------------\n");
    printf("Thread ID   : %lu\n", (unsigned long)pthread_self());
    printf("Task Number : %d\n", taskNumber);
    printf("Message     : Task %d has started execution.\n", taskNumber);

    pthread_exit(NULL);
}

int main()
{
    pthread_t threads[NUM_THREADS];

    /* Array containing task numbers */
    int taskNumbers[NUM_THREADS];

    printf("Creating Worker Threads...\n\n");

    /* Create worker threads */
    for (int i = 0; i < NUM_THREADS; i++)
    {
        taskNumbers[i] = i + 1;

        pthread_create(&threads[i],
                       NULL,
                       workerTask,
                       &taskNumbers[i]);
    }

    /* Wait for all worker threads */
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("\n=============================================\n");
    printf("All scheduled tasks have completed successfully.\n");


    return 0;
}