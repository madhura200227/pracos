/*
 * Question: Q10. Three threads printing in order
 * Asked in slips: 4, 17
 * Description: Each thread is created and joined (pthread_join) before the next
 *   one is created, so the order 1 -> 2 -> 3 never depends on the scheduler.
 *   Main then prints All Threads Completed.
 *
 * Compile and run:
 *   gcc ordered_threads.c -o ordered_threads -pthread
 *   ./ordered_threads
 */

/* Q10: 3 threads printing in order   (Slips 4, 17)
   Each thread is joined before the next is created, so the order is fixed.
   Compile: gcc q10_ordered_threads.c -o q10 -pthread */
#include <stdio.h>
#include <pthread.h>

void *thread1(void *arg) {
    printf("Thread 1 running\n");
    return NULL;
}
void *thread2(void *arg) {
    printf("Thread 2 running\n");
    return NULL;
}
void *thread3(void *arg) {
    printf("Thread 3 running\n");
    return NULL;
}

int main() {
    pthread_t t1, t2, t3;

    pthread_create(&t1, NULL, thread1, NULL);
    pthread_join(t1, NULL);
    pthread_create(&t2, NULL, thread2, NULL);
    pthread_join(t2, NULL);
    pthread_create(&t3, NULL, thread3, NULL);
    pthread_join(t3, NULL);

    printf("All Threads Completed\n");
    return 0;
}

/*
 * Sample run Output:
 *   Thread 1 running
 *   Thread 2 running
 *   Thread 3 running
 *   All Threads Completed
 */
