/*
 * Question: Q21. LRU page replacement (demand paging)
 * Asked in slips: 9, 20
 * Description: Each frame stores the time of last use; the frame with the
 *   smallest time is replaced. Hits = total references - faults.
 *
 * Compile and run:
 *   gcc lru.c -o lru
 *   ./lru
 */

/* Q21: LRU page replacement   (Slips 9, 20)
   Reference string: 12, 15, 12, 18, 6, 8, 11, 12, 19, 12, 6, 8, 12, 15, 19, 8 */
#include <stdio.h>

int main() {
    int pages[16] = {12, 15, 12, 18, 6, 8, 11, 12, 19, 12, 6, 8, 12, 15, 19, 8};
    int n = 16, frames[5], last[5], f, i, j;
    int found, pos, time = 0, faults = 0, hits = 0;

    printf("Enter number of frames: ");
    scanf("%d", &f);

    for (i = 0; i < f; i++) {
        frames[i] = -1;
        last[i] = 0;
    }

    printf("\nPage\tFrames\n");
    for (i = 0; i < n; i++) {
        found = 0;
        time++;
        for (j = 0; j < f; j++)
            if (frames[j] == pages[i]) {
                found = 1;
                last[j] = time;         // page used now
                hits++;
            }

        if (found == 0) {
            pos = 0;                    // frame with oldest last-use time
            for (j = 1; j < f; j++)
                if (last[j] < last[pos])
                    pos = j;
            frames[pos] = pages[i];
            last[pos] = time;
            faults++;
        }

        printf("%d\t", pages[i]);
        for (j = 0; j < f; j++) {
            if (frames[j] == -1) printf("- ");
            else                 printf("%d ", frames[j]);
        }
        printf("\n");
    }

    printf("\nTotal page faults = %d\n", faults);
    printf("Total page hits   = %d\n", hits);
    return 0;
}

/*
 * Sample input:
 *   3
 *
 * Output:
 *   Enter number of frames: 
 *   Page	Frames
 *   12	12 - - 
 *   15	12 15 - 
 *   12	12 15 - 
 *   18	12 15 18 
 *   6	12 6 18 
 *   8	8 6 18 
 *   11	8 6 11 
 *   12	8 12 11 
 *   19	19 12 11 
 *   12	19 12 11 
 *   6	19 12 6 
 *   8	8 12 6 
 *   12	8 12 6 
 *   15	8 12 15 
 *   19	19 12 15 
 *   8	19 8 15 
 *
 *   Total page faults = 13
 *   Total page hits   = 3
 */
