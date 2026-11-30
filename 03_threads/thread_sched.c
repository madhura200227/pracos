/*
 * Question: Q13. Thread scheduling: # thread vs % thread
 * Asked in slips: 12
 * Description: Change N (the #define) and observe the output.
 *   pthread_setschedparam() raises the priority of thread 2 (needs sudo). To
 *   compare single core and multi core, run: taskset -c 0 ./thread_sched for
 *   one core.
 *
 * Compile and run:
 *   gcc thread_sched.c -o thread_sched -pthread
 *   ./thread_sched
 *   sudo ./thread_sched            (priority of 2nd thread raised)
 *   taskset -c 0 ./thread_sched    (run on a single core)
 */

/* Q13: thread 1 prints #, thread 2 prints %   (Slip 12)
   Compile: gcc q13_thread_sched.c -o q13 -pthread
   Run    : ./q13         (change N below and observe the output)
   Priority of thread 2 is raised with pthread_setschedparam() - this needs sudo. */
#include <stdio.h>
#include <pthread.h>
#include <sched.h>

#define N 50

void *print_hash(void *arg) {
    int i;
    for (i = 0; i < N; i++) {
        printf("#");
        fflush(stdout);
    }
    return NULL;
}

void *print_percent(void *arg) {
    int i;
    for (i = 0; i < N; i++) {
        printf("%%");
        fflush(stdout);
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    struct sched_param p;

    pthread_create(&t1, NULL, print_hash, NULL);
    pthread_create(&t2, NULL, print_percent, NULL);

    p.sched_priority = 50;          // higher priority for thread 2
    if (pthread_setschedparam(t2, SCHED_FIFO, &p) != 0)
        printf("(priority not changed - run with sudo)\n");

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("\n");
    return 0;
}

/*
 * Sample run Output:
 *   $ ./q13 (output differs from run to run)
 *   ##################################################%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
 */
