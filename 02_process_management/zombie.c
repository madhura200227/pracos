/*
 * Question: Q5. Zombie process
 * Asked in slips: 7, 20
 * Description: Child exits but parent has not called wait() yet, so the child
 *   stays in the process table as Z (defunct). In the ps -l output look for Z
 *   in the S column. After wait() the child is reaped. (The sample below shows
 *   only the first and the zombie line of ps -l; on your machine ps -l is short.)
 *
 * Compile and run:
 *   gcc zombie.c -o zombie
 *   ./zombie
 */

/* Q5: Zombie process   (Slips 7, 20) */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pid;

    pid = fork();
    if (pid == 0) {
        printf("Child exiting\n");
        exit(0);                    // child ends at once -> zombie
    } else {
        printf("Parent sleeping for 5 seconds\n");
        fflush(stdout);
        sleep(5);
        system("ps -l");            // look for Z (zombie) in the S column
        wait(NULL);                 // reap the child
        printf("Child has been reaped\n");
    }
    return 0;
}

/*
 * Sample run Output:
 *   Child exiting
 *   Parent sleeping for 5 seconds
 *   F S   UID   PID  PPID  C PRI  NI ADDR SZ WCHAN  TTY          TIME CMD
 *   1 Z     0   223   222  0  80   0 -     0 -      ?        00:00:00 q05
 *   Child has been reaped
 */
