#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int cat(int fd) {

    char buf[4096];
    ssize_t n, w;

    while (1) {

        n = read(fd, buf, sizeof(buf));
        if (n == -1)
            return -1;
        else if (n == 0)
            break;

        ssize_t total = 0;
        while (total < n) {
            w = write(1, buf + total, n - total);
            if (w == -1)
                return -1;
            else
                total += w;
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {

    if (argc <= 1) {
        if (cat(STDIN_FILENO) == -1) {
            perror("Error: failed to cat stdin");
            return 1;
        }
    }

    for (int i = 1; i < argc; ++i) {

        char *filepath = argv[i];

        int fd = open(filepath, O_RDONLY);

        if (fd == -1) {
            perror("Error: failed to open file");
            return 2;
        }

        int err = cat(fd);
        if (err == -1) {
            perror("Error: failed to cat file");
            close(fd);
            return 3;
        }

        close(fd);
    }

    return 0;
}
