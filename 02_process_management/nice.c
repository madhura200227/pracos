/*
 * Question: Q7. nice() system call
 * Asked in slips: 10
 * Description: Lower nice value = higher priority. Only root can lower the
 *   value, so run with sudo; without sudo nice(-5) fails with "Operation not
 *   permitted" (the program prints this).
 *
 * Compile and run:
 *   gcc nice.c -o nice
 *   sudo ./nice
 */

/* Q7: nice() system call   (Slip 10)
   Run with sudo, because only root can lower the nice value:  sudo ./q07 */
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>

int main() {
    int pid;

    pid = fork();
    if (pid == 0) {
        nice(-5);                   // increase priority of child
        printf("Child : PID = %d, priority = %d\n", getpid(), getpriority(PRIO_PROCESS, 0));
    } else {
        printf("Parent: PID = %d, priority = %d\n", getpid(), getpriority(PRIO_PROCESS, 0));
        wait(NULL);
    }
    return 0;
}

/*
 * Sample run Output:
 *   Child : PID = 231, priority = -5
 *   Parent: PID = 230, priority = 0
 */
