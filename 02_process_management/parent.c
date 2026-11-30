/*
 * Question: Q9a. fork() + execve(): parent program
 * Asked in slips: 13, 19
 * Description: The sorted array and key are passed as command-line arguments
 *   through execve(). Compile BOTH files; the parent runs ./q09_search.
 *
 * Compile and run:
 *   gcc parent.c -o parent
 *   gcc search.c -o q09_search
 *   ./parent
 */

/* Q9 (parent): sort array, fork, child runs ./q09_search using execve()
   Compile both:  gcc q09_parent.c -o q09_parent
                  gcc q09_search.c -o q09_search    (Slips 13, 19) */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int a[20], n, i, j, t, key;
    char *args[30];
    char buf[30][10];
    char *env[] = { NULL };

    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter the elements: ");
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);
    printf("Enter key to search: ");
    scanf("%d", &key);

    // sort in ascending order
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1]) {
                t = a[j]; a[j] = a[j + 1]; a[j + 1] = t;
            }

    // arguments for child: program name, key, sorted array
    args[0] = "./q09_search";
    sprintf(buf[0], "%d", key);
    args[1] = buf[0];
    for (i = 0; i < n; i++) {
        sprintf(buf[i + 1], "%d", a[i]);
        args[i + 2] = buf[i + 1];
    }
    args[n + 2] = NULL;

    if (fork() == 0) {
        execve("./q09_search", args, env);
        printf("execve failed\n");
    } else {
        wait(NULL);
    }
    return 0;
}

/*
 * Sample input:
 *   6
 *   40 10 30 20 50 60
 *   30
 *
 * Output:
 *   Sorted array: 10 20 30 40 50 60 
 *   Key 30 found at position 3
 *   Enter number of elements: Enter the elements: Enter key to search:
 */
