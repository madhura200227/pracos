/*
 * Question: Q14. Shared array protected by a mutex
 * Asked in slips: 7, 18
 * Description: Three threads with IDs 1, 2, 3 each add their ID to all 5
 *   elements, so every element ends at 1+2+3 = 6. The mutex lets only one
 *   thread update the array at a time.
 *
 * Compile and run:
 *   gcc mutex_array.c -o mutex_array -pthread
 *   ./mutex_array
 */

/* Q14: shared array of 5 integers protected by a mutex   (Slips 7, 18)
   Compile: gcc q14_mutex_array.c -o q14 -pthread */
#include <stdio.h>
#include <pthread.h>

int arr[5] = {0, 0, 0, 0, 0};
pthread_mutex_t lock;

void *add(void *arg) {
    int id = (long)arg;
    int i;
    pthread_mutex_lock(&lock);
    for (i = 0; i < 5; i++)
        arr[i] = arr[i] + id;
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main() {
    pthread_t t[3];
    int i;

    pthread_mutex_init(&lock, NULL);

    for (i = 0; i < 3; i++)
        pthread_create(&t[i], NULL, add, (void *)(long)(i + 1));   // IDs 1, 2, 3
    for (i = 0; i < 3; i++)
        pthread_join(t[i], NULL);

    printf("Final array: ");
    for (i = 0; i < 5; i++)
        printf("%d ", arr[i]);      // 1 + 2 + 3 = 6 in every element
    printf("\n");
    return 0;
}

/*
 * Sample run Output:
 *   Final array: 6 6 6 6 6
 */
