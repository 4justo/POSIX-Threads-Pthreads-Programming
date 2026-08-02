#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_DEPARTMENTS 4

/* Shared variables */
int completedDepartments = 0;

pthread_mutex_t mutex;
pthread_cond_t condition;

/* Department names */
char *departments[NUM_DEPARTMENTS] = {
    "Computer Science",
    "Information Technology",
    "Electrical Engineering",
    "Mechanical Engineering"
};

/* Department thread */
void *departmentThread(void *arg)
{
    int id = *(int *)arg;

    printf("\n[%s Department]\n", departments[id]);
    printf("Processing students' marks...\n");

    /* Simulate processing time */
    sleep(id + 1);

    printf("%s Department has completed processing.\n",
           departments[id]);

    pthread_mutex_lock(&mutex);

    completedDepartments++;

    /* Notify reporting thread */
    pthread_cond_signal(&condition);

    pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}

/* Reporting thread */
void *reportThread(void *arg)
{
    pthread_mutex_lock(&mutex);

    while (completedDepartments < NUM_DEPARTMENTS)
    {
        pthread_cond_wait(&condition, &mutex);
    }

    printf("\n=========================================\n");
    printf("FINAL UNIVERSITY CLASS REPORT GENERATED\n");
    printf("=========================================\n");
    printf("All departments have submitted marks.\n");
    printf("The final examination report is ready.\n");

    pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}

int main()
{
    pthread_t departmentsThread[NUM_DEPARTMENTS];
    pthread_t report;

    int ids[NUM_DEPARTMENTS];

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&condition, NULL);

    /* Create reporting thread first */
    pthread_create(&report, NULL, reportThread, NULL);

    /* Create department threads */
    for (int i = 0; i < NUM_DEPARTMENTS; i++)
    {
        ids[i] = i;

        pthread_create(&departmentsThread[i],
                       NULL,
                       departmentThread,
                       &ids[i]);
    }

    /* Wait for departments */
    for (int i = 0; i < NUM_DEPARTMENTS; i++)
    {
        pthread_join(departmentsThread[i], NULL);
    }

    /* Wake reporting thread in case it is waiting */
    pthread_mutex_lock(&mutex);
    pthread_cond_signal(&condition);
    pthread_mutex_unlock(&mutex);

    pthread_join(report, NULL);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&condition);

    return 0;
}