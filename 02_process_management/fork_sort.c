/*
 * Question: Q8. fork(): parent sorts 1st half, child sorts 2nd half, parent merges
 * Asked in slips: 2
 * Description: Parent and child have separate memory, so the child sends its
 *   sorted half to the parent through a pipe. The parent then merges the two
 *   sorted halves.
 *
 * Compile and run:
 *   gcc fork_sort.c -o fork_sort
 *   ./fork_sort
 */

/* Q8: fork(): parent sorts 1st half, child sorts 2nd half, parent merges   (Slip 2)
   The child sends its sorted half to the parent through a pipe. */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int a[10] = {25, 3, 11, 78, 45, 9, 14, 2, 16, 30};
    int c[10], fd[2];
    int i, j, k, t, pid;

    pipe(fd);
    pid = fork();

    if (pid == 0) {
        // child: bubble sort second half (index 5 to 9)
        for (i = 5; i < 9; i++)
            for (j = 5; j < 14 - i; j++)
                if (a[j] > a[j + 1]) {
                    t = a[j]; a[j] = a[j + 1]; a[j + 1] = t;
                }
        write(fd[1], &a[5], 5 * sizeof(int));   // send sorted half to parent
        exit(0);
    } else {
        // parent: bubble sort first half (index 0 to 4)
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4 - i; j++)
                if (a[j] > a[j + 1]) {
                    t = a[j]; a[j] = a[j + 1]; a[j + 1] = t;
                }
        wait(NULL);
        read(fd[0], &a[5], 5 * sizeof(int));    // get sorted second half

        // merge the two sorted halves into c[]
        i = 0; j = 5; k = 0;
        while (i < 5 && j < 10) {
            if (a[i] < a[j]) c[k++] = a[i++];
            else             c[k++] = a[j++];
        }
        while (i < 5)  c[k++] = a[i++];
        while (j < 10) c[k++] = a[j++];

        printf("Sorted array: ");
        for (i = 0; i < 10; i++) printf("%d ", c[i]);
        printf("\n");
    }
    return 0;
}

/*
 * Sample run Output:
 *   Sorted array: 2 3 9 11 14 16 25 30 45 78
 */
