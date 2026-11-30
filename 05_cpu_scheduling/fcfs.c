/*
 * Question: Q16. FCFS scheduling
 * Asked in slips: 1, 14, 17
 * Description: Enter "arrival burst" for 4 processes in order of arrival. Slips
 *   1 and 14 use AT = {0,1,2,3}, BT = {5,8,2,6}. TAT = CT - AT, WT = TAT - BT.
 *
 * Compile and run:
 *   gcc fcfs.c -o fcfs
 *   ./fcfs
 */

/* Q16: FCFS scheduling   (Slips 1, 14, 17)
   Enter the processes in order of arrival.
   Input for Slips 1 and 14: AT = 0 1 2 3   BT = 5 8 2 6 */
#include <stdio.h>

int main() {
    int n = 4, i, time = 0;
    int at[4], bt[4], st[4], ct[4], tat[4], wt[4];
    float totwt = 0, tottat = 0;

    for (i = 0; i < n; i++) {
        printf("Enter arrival time and burst time of P%d: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
    }

    for (i = 0; i < n; i++) {
        if (time < at[i])           // CPU idle till process arrives
            time = at[i];
        st[i] = time;
        time = time + bt[i];
        ct[i] = time;
        tat[i] = ct[i] - at[i];     // turnaround time
        wt[i]  = tat[i] - bt[i];    // waiting time
        totwt  += wt[i];
        tottat += tat[i];
    }

    printf("\nGantt Chart:\n|");
    for (i = 0; i < n; i++)
        printf("  P%d  |", i + 1);
    printf("\n");
    for (i = 0; i < n; i++)
        printf("%-7d", st[i]);
    printf("%d\n", ct[n - 1]);

    printf("\nProcess  AT  BT  Waiting  Turnaround\n");
    for (i = 0; i < n; i++)
        printf("P%d      %3d %3d %6d %9d\n", i + 1, at[i], bt[i], wt[i], tat[i]);

    printf("\nAverage waiting time    = %.2f\n", totwt / n);
    printf("Average turnaround time = %.2f\n", tottat / n);
    return 0;
}

/*
 * Sample input:
 *   0 5
 *   1 8
 *   2 2
 *   3 6
 *
 * Output:
 *   Enter arrival time and burst time of P1: Enter arrival time and burst time of P2: Enter arrival time and burst time of P3: Enter arrival time and burst time of P4: 
 *   Gantt Chart:
 *   |  P1  |  P2  |  P3  |  P4  |
 *   0      5      13     15     21
 *
 *   Process  AT  BT  Waiting  Turnaround
 *   P1        0   5      0         5
 *   P2        1   8      4        12
 *   P3        2   2     11        13
 *   P4        3   6     12        18
 *
 *   Average waiting time    = 6.75
 *   Average turnaround time = 12.00
 */
