// bmp280_user.c
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

int fd = -1;

void handle_sigint(int sig)
{
    if (fd >= 0)
        close(fd);

    printf("\nExiting cleanly...\n");
    exit(0);
}

int main(void)
{
    char buf[1025];
    ssize_t n;

    signal(SIGINT, handle_sigint);

    // Open device file
    fd = open("/dev/integrated_driver", O_RDONLY);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Optional: open log file

    system("clear");

    while (1) {
        // Read from device
        n = read(fd, buf, sizeof(buf) - 1);
        if (n < 0) {
            perror("read");
            close(fd);
        }

        buf[n] = '\0';  // null terminate string

        // Print to terminal
        printf("%s\n\n", buf);
        fflush(stdout);
        sleep(1); // 1s delay between reads
    }

    // Cleanup
    close(fd);

    return EXIT_SUCCESS;
}

