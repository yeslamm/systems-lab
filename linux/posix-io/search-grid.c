#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main() {
    char buff[1024];
    int size = 10;

    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            buff[i * (size * 2 + 1) + (j * 2)] = '#';
            buff[i * (size * 2 + 1) + (j * 2) + 1] = ' ';
        }
        buff[i * (size * 2 + 1) + (size * 2)] = '\n';
    }

    srand(time(NULL));
    int row = rand() % size;
    int col = rand() % size;

    buff[row * (size * 2 + 1) + (col * 2)] = '@';

    const char *file = "./grid.txt";
    int fd = open(file, O_TRUNC | O_CREAT | O_RDWR, 0644);
    if (fd == -1) {
        perror("Error: failed to open file");
        return 1;
    }

    int w = write(fd, buff, size * (size * 2 + 1));
    if (w == -1) {
        perror("Error: failed to write to file");
        close(fd);
        return 2;
    }

    int l = lseek(fd, 0, SEEK_SET);
    if (l == -1) {
        perror("Error: failed to seek file offset 0");
        close(fd);
        return 3;
    }

    int n = 0;
    int found_row = 0;
    int found_col = 0;

    while ((n = read(fd, buff, sizeof(buff))) > 0) {
        for (int i = 0; i < n; ++i) {
            switch (buff[i]) {
            case '#':
                found_col++;
                break;
            case ' ':
                break;
            case '\n':
                found_col = 0;
                found_row++;
                break;
            case '@':
                printf("\n`@` at row:%d col: %d\n\n", found_row, found_col);
                close(fd);
                return 0;
            }
        }
    }

    close(fd);
    return 0;
}
