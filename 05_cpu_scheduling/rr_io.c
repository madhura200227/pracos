/*
 * Question: Q18. Round Robin with I/O wait and random burst
 * Asked in slips: 10, 16
 * Description: Each process: CPU burst 1 (input) -> I/O wait of 2 units -> CPU
 *   burst 2 (random 1-8). WT = TAT - total CPU - I/O. The random burst changes
 *   on every run.
 *
 * Compile and run:
 *   gcc rr_io.c -o rr_io
 *   ./rr_io
 */

/* Q18: Round Robin with I/O wait and random next burst   (Slips 10, 16)
   Every process: CPU burst 1 (input) -> I/O wait of 2 units -> CPU burst 2 (random 1-8) -> end.
   Turnaround = completion - arrival; Waiting = turnaround - burst1 - burst2 - 2 (I/O) */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n, i, tq, now = 0, finished = 0, run, ran;
    int at[10], b1[10], b2[10], rem[10], stage[10], ready[10], done[10], ct[10];
    int sp[200], ss[200], se[200], g = 0;  // gantt: process (0 = idle), start, end
    float totwt = 0, tottat = 0;

    srand(time(NULL));
    printf("Enter number of processes: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter arrival time and first CPU burst of P%d: ", i + 1);
        scanf("%d %d", &at[i], &b1[i]);
        b2[i]    = rand() % 8 + 1;         // next CPU burst (random)
        rem[i]   = b1[i];
        stage[i] = 0;
        ready[i] = at[i];
        done[i]  = 0;
    }
    printf("Enter time quantum: ");
    scanf("%d", &tq);

    while (finished < n) {
        ran = 0;
        for (i = 0; i < n; i++) {
            if (done[i] == 0 && ready[i] <= now) {
                if (rem[i] < tq) run = rem[i];
                else             run = tq;
                sp[g] = i + 1; ss[g] = now; se[g] = now + run; g++;
                now = now + run;
                rem[i] = rem[i] - run;
                ran = 1;
                if (rem[i] == 0) {
                    if (stage[i] == 0) {    // first burst over -> I/O wait of 2
                        stage[i] = 1;
                        rem[i]   = b2[i];
                        ready[i] = now + 2;
                    } else {                // second burst over -> finished
                        done[i] = 1;
                        ct[i]   = now;
                        finished++;
                    }
                }
            }
        }
        if (ran == 0) {                     // nobody ready: CPU idle for 1 unit
            if (g > 0 && sp[g - 1] == 0) se[g - 1]++;
            else { sp[g] = 0; ss[g] = now; se[g] = now + 1; g++; }
            now++;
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
 *   4
 *
 * Output:
 *   Enter number of processes: Enter arrival time and first CPU burst of P1: Enter arrival time and first CPU burst of P2: Enter arrival time and first CPU burst of P3: Enter time quantum: 
 *   Gantt Chart:
 *   |  P1  |  P2  |  P3  |  P1  |  P2  |  P3  |  P1  |  P2  |  P3  |  P1  |
 *   0      4      7      11     12     16     20     24     26     27     31
 *
 *   Process  AT  CPU1  CPU2  Turnaround  Waiting
 *   P1        0     5     8         31       16
 *   P2        1     3     6         25       14
 *   P3        2     8     1         25       14
 *
 *   Average waiting time    = 14.67
 *   Average turnaround time = 27.00
 */
