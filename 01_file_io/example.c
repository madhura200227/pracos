/*
 * Question: Q3. read() system call on example.txt
 * Asked in slips: 8, 15
 * Description: Create example.txt first (echo "hello" > example.txt). read()
 *   returns the number of bytes read, 0 at end of file, -1 on error.
 *
 * Compile and run:
 *   gcc example.c -o example
 *   ./example
 */

/* Q3: read() system call on example.txt   (Slips 8, 15)
   Create example.txt first:  echo "hello" > example.txt */
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    char buf[100];
    int fd, n;

    fd = open("example.txt", O_RDONLY);
    if (fd < 0) {
        perror("open failed");
        return 1;
    }

    n = read(fd, buf, 99);
    buf[n] = '\0';
    printf("%s", buf);

    close(fd);
    printf("\nFile closed successfully\n");
    return 0;
}

/*
 * Sample run Output:
 *   Hello from example.txt
 *   This file is read using read() system call
 *
 *   File closed successfully
 */
