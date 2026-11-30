/*
 * Question: Q17. Round Robin, TQ = 4
 * Asked in slips: 4
 * Description: All processes arrive at time 0. TAT = CT, WT = TAT - BT.
 *
 * Compile and run:
 *   gcc rr_simple.c -o rr_simple
 *   ./rr_simple
 */

/* Q17: Round Robin scheduling, Time Quantum = 4 ms   (Slip 4)
   All processes arrive at time 0. */
#include <stdio.h>

int main() {
    int n, i, time = 0, done = 0, tq = 4, run;
    int bt[10], rem[10], ct[10];
    int sp[50], ss[50], se[50], g = 0;   // gantt: process, start, end

    printf("Enter number of processes: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter burst time of P%d: ", i + 1);
        scanf("%d", &bt[i]);
        rem[i] = bt[i];
    }

    while (done < n) {
        for (i = 0; i < n; i++) {
            if (rem[i] > 0) {
                if (rem[i] < tq) run = rem[i];
                else             run = tq;
                sp[g] = i + 1;
                ss[g] = time;
                time  = time + run;
                se[g] = time;
                g++;
                rem[i] = rem[i] - run;
                if (rem[i] == 0) {
                    ct[i] = time;
                    done++;
                }
            }
        }
    }

    printf("\nGantt Chart:\n|");
    for (i = 0; i < g; i++)
        printf("  P%d  |", sp[i]);
    printf("\n");
    for (i = 0; i < g; i++)
        printf("%-7d", ss[i]);
    printf("%d\n", se[g - 1]);

    printf("\nProcess  BT  Turnaround  Waiting\n");
    float totwt = 0, tottat = 0;
    for (i = 0; i < n; i++) {
        int tat = ct[i];                // arrival time is 0
        int wt  = tat - bt[i];
        printf("P%d      %3d %8d %9d\n", i + 1, bt[i], tat, wt);
        totwt  += wt;
        tottat += tat;
    }
    printf("\nAverage waiting time    = %.2f\n", totwt / n);
    printf("Average turnaround time = %.2f\n", tottat / n);
    return 0;
}

/*
 * Sample input:
 *   4
 *   10 5 8 6
 *
 * Output:
 *   Enter number of processes: Enter burst time of P1: Enter burst time of P2: Enter burst time of P3: Enter burst time of P4: 
 *   Gantt Chart:
 *   |  P1  |  P2  |  P3  |  P4  |  P1  |  P2  |  P3  |  P4  |  P1  |
 *   0      4      8      12     16     20     21     25     27     29
 *
 *   Process  BT  Turnaround  Waiting
 *   P1       10       29        19
 *   P2        5       21        16
 *   P3        8       25        17
 *   P4        6       27        21
 *
 *   Average waiting time    = 18.25
 *   Average turnaround time = 25.50
 */
