/*
 * Question: Q6. Orphan process
 * Asked in slips: 9
 * Description: Parent exits first; the child is adopted by init/systemd, so
 *   getppid() changes to 1 (on some systems a user-level systemd PID).
 *
 * Compile and run:
 *   gcc orphan.c -o orphan
 *   ./orphan
 */

/* Q6: Orphan process   (Slip 9) */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int pid;

    pid = fork();
    if (pid == 0) {
        printf("Child: PID = %d, Parent PID = %d\n", getpid(), getppid());
        fflush(stdout);
        sleep(4);                   // parent exits during this time
        printf("Child: PID = %d, New Parent PID = %d\n", getpid(), getppid());
    } else {
        sleep(2);
        printf("Parent exiting after 2 seconds\n");
        exit(0);
    }
    return 0;
}

/*
 * Sample run Output:
 *   Child: PID = 228, Parent PID = 227
 *   Parent exiting after 2 seconds
 *   Child: PID = 228, New Parent PID = 1
 */
