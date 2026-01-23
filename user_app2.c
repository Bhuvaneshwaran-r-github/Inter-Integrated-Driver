// bmp280_user.c
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

int fd = -1;

void handle_sigint(int sig)
{
    if (fd >= 0)
        close(fd);

    // Move cursor below output area before exiting
    printf("\033[4;0H\nExiting cleanly...\n");
    exit(0);
}

int main(void)
{
    char buf[1025];
    ssize_t n;

    signal(SIGINT, handle_sigint);

    fd = open("/dev/integrated_driver", O_RDONLY);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    system("clear"); // clear terminal once

    printf("=== Live Sensor Status ===\n\n");

    while (1) {
        n = read(fd, buf, sizeof(buf) - 1);
        if (n < 0) {
            perror("read");
            break;
        }

        buf[n] = '\0';

        // move cursor up 3 lines (to overwrite last output block)
        printf("\033[3A");

        // clear those 3 lines before printing
        printf("\033[K%s", buf);

        // ensure terminal updates instantly
        fflush(stdout);

        sleep(1);
    }

    close(fd);
    return EXIT_SUCCESS;
}

