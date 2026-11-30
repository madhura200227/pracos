/*
 * Question: Q11. Row-wise sum of MxN matrix using M threads
 * Asked in slips: 11, 14, 19
 * Description: Each thread gets its row number and writes its result to its
 *   own element of rowsum[], so no mutex is needed.
 *
 * Compile and run:
 *   gcc rowsum.c -o rowsum -pthread
 *   ./rowsum
 */

/* Q11: row-wise sum of MxN matrix, one thread per row   (Slips 11, 14, 19)
   Compile: gcc q11_rowsum.c -o q11 -pthread */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

int a[10][10], sum[10];
int M, N;

void *rowsum(void *arg) {
    int r = (long)arg;              // row number given to this thread
    int j;
    sum[r] = 0;
    for (j = 0; j < N; j++)
        sum[r] = sum[r] + a[r][j];
    return NULL;
}

int main() {
    pthread_t t[10];
    int i, j;

    printf("Enter M and N: ");
    scanf("%d %d", &M, &N);

    srand(time(NULL));
    for (i = 0; i < M; i++)
        for (j = 0; j < N; j++)
            a[i][j] = rand() % 20 + 1;      // 1 to 20

    printf("Matrix:\n");
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++)
            printf("%4d", a[i][j]);
        printf("\n");
    }

    for (i = 0; i < M; i++)
        pthread_create(&t[i], NULL, rowsum, (void *)(long)i);
    for (i = 0; i < M; i++)
        pthread_join(t[i], NULL);

    for (i = 0; i < M; i++)
        printf("Sum of row %d = %d\n", i + 1, sum[i]);
    return 0;
}

/*
 * Sample input:
 *   3 4
 *
 * Output:
 *   Enter M and N: Matrix:
 *      4   2   9  19
 *     11   5   2   1
 *     18   2   1   7
 *   Sum of row 1 = 34
 *   Sum of row 2 = 19
 *   Sum of row 3 = 28
 */
