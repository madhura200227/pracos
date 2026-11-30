/*
 * Question: Q1. Basic I/O + open() to create output.txt
 * Asked in slips: 1, 6, 12, 13, 18
 * Description: fgets() reads a line from stdin; the "Input Received:" prefix is
 *   added with snprintf(); open() with O_CREAT|O_WRONLY and mode 0666 creates
 *   the file; write() stores the message; close() releases the descriptor.
 *
 * Compile and run:
 *   gcc output.c -o output
 *   ./output
 */

/* Q1: stdin/stdout + open() -> output.txt   (Slips 1, 6, 12, 13, 18) */
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    char str[100];
    int fd;

    printf("Enter a string: ");
    fgets(str, 100, stdin);              // read from stdin

    printf("Input Received: %s", str);   // print to stdout

    fd = open("output.txt", O_CREAT | O_WRONLY, 0666);
    write(fd, "File successfully created using system call",
          strlen("File successfully created using system call"));
    close(fd);
    return 0;
}

/*
 * Sample input:
 *   Hello OS
 *
 * Output:
 *   Enter a string: Input Received: Hello OS
 *
 *   $ cat output.txt
 *   File successfully created using system call
 */
