/*
 * Question: Q19. Non-preemptive SJF with I/O wait and random burst
 * Asked in slips: 8
 * Description: Same model as Q18 but the ready process with the shortest current
 *   CPU burst runs next, and it is never preempted.
 *
 * Compile and run:
 *   gcc sjf_io.c -o sjf_io
 *   ./sjf_io
 */

/* Q19: Non-preemptive SJF with I/O wait and random next burst   (Slip 8)
   Every process: CPU burst 1 (input) -> I/O wait of 2 units -> CPU burst 2 (random 1-8) -> end.
   Turnaround = completion - arrival; Waiting = turnaround - burst1 - burst2 - 2 (I/O) */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n, i, p, now = 0, finished = 0;
    int at[10], b1[10], b2[10], cur[10], stage[10], ready[10], done[10], ct[10];
    int sp[200], ss[200], se[200], g = 0;  // gantt: process (0 = idle), start, end
    float totwt = 0, tottat = 0;

    srand(time(NULL));
    printf("Enter number of processes: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter arrival time and first CPU burst of P%d: ", i + 1);
        scanf("%d %d", &at[i], &b1[i]);
        b2[i]    = rand() % 8 + 1;         // next CPU burst (random)
        cur[i]   = b1[i];
        stage[i] = 0;
        ready[i] = at[i];
        done[i]  = 0;
    }

    while (finished < n) {
        p = -1;                            // ready process with shortest burst
        for (i = 0; i < n; i++)
            if (done[i] == 0 && ready[i] <= now)
                if (p == -1 || cur[i] < cur[p])
                    p = i;

        if (p == -1) {                     // nobody ready: CPU idle for 1 unit
            if (g > 0 && sp[g - 1] == 0) se[g - 1]++;
            else { sp[g] = 0; ss[g] = now; se[g] = now + 1; g++; }
            now++;
            continue;
        }

        sp[g] = p + 1; ss[g] = now; se[g] = now + cur[p]; g++;
        now = now + cur[p];                // runs till the end (non-preemptive)
        if (stage[p] == 0) {               // first burst over -> I/O wait of 2
            stage[p] = 1;
            cur[p]   = b2[p];
            ready[p] = now + 2;
        } else {                           // second burst over -> finished
            done[p] = 1;
            ct[p]   = now;
            finished++;
        }
    }

    printf("\nGantt Chart:\n|");
    for (i = 0; i < g; i++) {
        if (sp[i] == 0) printf(" Idle |");
        else            printf("  P%d  |", sp[i]);
    }
    printf("\n");
    for (i = 0; i < g; i++)
        printf("%-7d", ss[i]);
    printf("%d\n", se[g - 1]);

    printf("\nProcess  AT  CPU1  CPU2  Turnaround  Waiting\n");
    for (i = 0; i < n; i++) {
        int tat = ct[i] - at[i];
        int wt  = tat - b1[i] - b2[i] - 2;
        printf("P%d      %3d %5d %5d %10d %8d\n", i + 1, at[i], b1[i], b2[i], tat, wt);
        totwt  += wt;
        tottat += tat;
    }
    printf("\nAverage waiting time    = %.2f\n", totwt / n);
    printf("Average turnaround time = %.2f\n", tottat / n);
    return 0;
}

/*
 * Sample input:
 *   3
 *   0 5
 *   1 3
 *   2 8
 *
 * Output:
 *   Enter number of processes: Enter arrival time and first CPU burst of P1: Enter arrival time and first CPU burst of P2: Enter arrival time and first CPU burst of P3: 
 *   Gantt Chart:
 *   |  P1  |  P2  |  P1  |  P2  |  P3  | Idle |  P3  |
 *   0      5      8      16     22     30     32     33
 *
 *   Process  AT  CPU1  CPU2  Turnaround  Waiting
 *   P1        0     5     8         16        1
 *   P2        1     3     6         21       10
 *   P3        2     8     1         31       20
 *
 *   Average waiting time    = 10.33
 *   Average turnaround time = 22.67
 */
