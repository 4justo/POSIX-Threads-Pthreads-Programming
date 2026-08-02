
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_CATEGORIES 4

/* Inventory structure */
typedef struct
{
    char category[30];
    int stock;
} Inventory;

/* Shared inventory */
Inventory inventory[NUM_CATEGORIES] =
{
    {"Electronics", 120},
    {"Groceries", 300},
    {"Clothing", 180},
    {"Stationery", 250}
};

pthread_mutex_t mutex;

int totalUpdates = 0;

/* Worker thread */
void *updateInventory(void *arg)
{
    int index = *(int *)arg;

    printf("\n====================================\n");
    printf("Category : %s\n", inventory[index].category);
    printf("Updating inventory...\n");

    sleep(index + 1);

    pthread_mutex_lock(&mutex);

    inventory[index].stock += 25;
    totalUpdates++;

    printf("Updated Stock Level : %d\n",
           inventory[index].stock);

    pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}

int main()
{
    pthread_t threads[NUM_CATEGORIES];
    int ids[NUM_CATEGORIES];

    pthread_mutex_init(&mutex, NULL);

    printf("SUPERMARKET INVENTORY MANAGEMENT SYSTEM\n");

    /* Create worker threads */
    for(int i = 0; i < NUM_CATEGORIES; i++)
    {
        ids[i] = i;

        pthread_create(&threads[i],
                       NULL,
                       updateInventory,
                       &ids[i]);
    }

    /* Wait for all worker threads */
    for(int i = 0; i < NUM_CATEGORIES; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("\n=========================================\n");
    printf("FINAL INVENTORY SUMMARY\n");
    printf("=========================================\n");

    for(int i = 0; i < NUM_CATEGORIES; i++)
    {
        printf("%-15s : %d items\n",
               inventory[i].category,
               inventory[i].stock);
    }

    printf("\nTotal Stock Updates : %d\n",
           totalUpdates);

    printf("Inventory synchronization completed successfully.\n");

    pthread_mutex_destroy(&mutex);

    return 0;
}