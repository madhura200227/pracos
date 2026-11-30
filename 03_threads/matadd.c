/*
 * Question: Q12. 3x3 matrix addition with 3 threads
 * Asked in slips: 6
 * Description: One thread per row; threads write to different rows of C, so no
 *   race condition.
 *
 * Compile and run:
 *   gcc matadd.c -o matadd -pthread
 *   ./matadd
 */

/* Q12: add two 3x3 matrices using 3 threads (one per row)   (Slip 6)
   Compile: gcc q12_matadd.c -o q12 -pthread */
#include <stdio.h>
#include <pthread.h>

int a[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
int b[3][3] = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};
int c[3][3];

void *addrow(void *arg) {
    int r = (long)arg;
    int j;
    for (j = 0; j < 3; j++)
        c[r][j] = a[r][j] + b[r][j];
    return NULL;
}

int main() {
    pthread_t t[3];
    int i, j;

    for (i = 0; i < 3; i++)
        pthread_create(&t[i], NULL, addrow, (void *)(long)i);
    for (i = 0; i < 3; i++)
        pthread_join(t[i], NULL);

    printf("Resultant matrix:\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++)
            printf("%4d", c[i][j]);
        printf("\n");
    }
    return 0;
}

/*
 * Sample input:
 *   1 2 3 4 5 6 7 8 9
 *   9 8 7 6 5 4 3 2 1
 *
 * Output:
 *   Resultant matrix:
 *     10  10  10
 *     10  10  10
 *     10  10  10
 */
