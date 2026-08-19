/*
 * file_copy_syscall.c
 *
 * Demonstrates file copying using Linux system calls:
 * open(), read(), write(), close()
 *
 * Compile:
 * gcc -Wall -o file_copy_syscalls file_copy_syscall.c
 *
 * Run:
 * ./file_copy_syscalls source.txt destination.txt
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <source_file> <destination_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *src_path = argv[1];
    const char *dst_path = argv[2];

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read, bytes_written;
    long total_bytes_copied = 0;

    /* Open source file */
    int src_fd = open(src_path, O_RDONLY);
    if (src_fd < 0)
    {
        perror("Error opening source file");
        return EXIT_FAILURE;
    }

    printf("Source file '%s' opened successfully.\n", src_path);

    /* Open/Create destination file */
    int dst_fd = open(dst_path,
                      O_WRONLY | O_CREAT | O_TRUNC,
                      0644);

    if (dst_fd < 0)
    {
        perror("Error opening destination file");
        close(src_fd);
        return EXIT_FAILURE;
    }

    printf("Destination file '%s' opened successfully.\n", dst_path);

    /* Copy data */
    while ((bytes_read = read(src_fd, buffer, BUFFER_SIZE)) > 0)
    {
        bytes_written = write(dst_fd, buffer, bytes_read);

        if (bytes_written < 0)
        {
            perror("Write failed");
            close(src_fd);
            close(dst_fd);
            return EXIT_FAILURE;
        }

        total_bytes_copied += bytes_written;
    }

    if (bytes_read < 0)
    {
        perror("Read failed");
        close(src_fd);
        close(dst_fd);
        return EXIT_FAILURE;
    }

    /* Close source file */
    if (close(src_fd) < 0)
    {
        perror("Error closing source file");
        return EXIT_FAILURE;
    }

    /* Close destination file */
    if (close(dst_fd) < 0)
    {
        perror("Error closing destination file");
        return EXIT_FAILURE;
    }

    printf("\nCopy completed successfully.\n");
    printf("Total bytes copied: %ld\n", total_bytes_copied);

    return 0;
}
