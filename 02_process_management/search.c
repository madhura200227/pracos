/*
 * Question: Q9b. fork() + execve(): child program (binary / linear search)
 * Asked in slips: 13 (binary), 19 (linear)
 * Description: Slip 13 uses the binary search block; for Slip 19 replace it
 *   with the linear search block shown in the comment.
 *
 * Compile and run:
 *   gcc parent.c -o parent
 *   gcc search.c -o q09_search
 *   ./parent   (started by parent)
 */

/* Q9 (child program): argv[1] = key, argv[2...] = sorted array
   Slip 13: binary search (below).  Slip 19: linear search (comment at the end). */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int a[20], n, key, i, low, high, mid, pos = -1;

    key = atoi(argv[1]);
    n = argc - 2;
    for (i = 0; i < n; i++)
        a[i] = atoi(argv[i + 2]);

    printf("Sorted array: ");
    for (i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");

    // binary search
    low = 0;
    high = n - 1;
    while (low <= high) {
        mid = (low + high) / 2;
        if (a[mid] == key) { pos = mid; break; }
        else if (key > a[mid]) low = mid + 1;
        else high = mid - 1;
    }

    if (pos == -1)
        printf("Key %d not found\n", key);
    else
        printf("Key %d found at position %d\n", key, pos + 1);

    /* Linear search (Slip 19): replace the binary search block with
       for (i = 0; i < n; i++)
           if (a[i] == key) { pos = i; break; }                      */
    return 0;
}
