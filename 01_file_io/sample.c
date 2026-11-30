/*
 * Question: Q2. open() / write() / close() on sample.txt
 * Asked in slips: 3, 16
 * Description: Slip 3 = create-or-open (O_CREAT). For Slip 16 (file already
 *   exists) use open("sample.txt", O_WRONLY) - i.e. remove O_CREAT and
 *   O_TRUNC - and create sample.txt first.
 *
 * Compile and run:
 *   gcc sample.c -o sample
 *   ./sample
 */

/* Q2: open(), write(), close() on sample.txt   (Slips 3, 16)
   Slip 16 (file already exists): use  open("sample.txt", O_WRONLY)  instead */
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    char text[100];
    int fd;

    fd = open("sample.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666);
    printf("File opened/created successfully\n");

    printf("Enter a line of text: ");
    fgets(text, 100, stdin);

    write(fd, text, strlen(text));
    printf("Writing completed\n");

    close(fd);
    printf("File closed\n");
    return 0;
}

/*
 * Sample input:
 *   my line of text
 *
 * Output:
 *   File opened/created successfully
 *   Enter a line of text: Writing completed
 *   File closed
 *
 *   $ cat sample.txt
 *   my line of text
 */
