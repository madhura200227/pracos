/*
 * Question: Q4. O_CREAT | O_WRONLY | O_TRUNC -> TYBSC.txt
 * Asked in slips: 5
 * Description: O_TRUNC empties the file if it already exists, so the program
 *   can be re-run safely.
 *
 * Compile and run:
 *   gcc tybsc.c -o tybsc
 *   ./tybsc
 */

/* Q4: O_CREAT | O_WRONLY | O_TRUNC -> TYBSC.txt   (Slip 5) */
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd;

    fd = open("TYBSC.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666);
    if (fd < 0) {
        printf("Error: file not opened\n");
        return 1;
    }

    write(fd, "Welcome to TYBSC Computer Science",
          strlen("Welcome to TYBSC Computer Science"));
    close(fd);

    printf("Success: file created and string written\n");
    return 0;
}

/*
 * Sample run Output:
 *   Success: file created and string written
 *
 *   $ cat TYBSC.txt
 *   Welcome to TYBSC Computer Science
 */
