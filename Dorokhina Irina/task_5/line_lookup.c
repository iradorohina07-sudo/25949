#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

typedef struct {
    long offset;
    int length;
} LineInfo;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    LineInfo *table = NULL;
    int num_lines = 0, capacity = 0;
    char ch;
    long pos = 0, line_start = 0;

    while (read(fd, &ch, 1) == 1) {
        if (ch == '\n') {
            if (num_lines == capacity) {
                capacity = capacity ? capacity * 2 : 16;
                table = realloc(table, capacity * sizeof(LineInfo));
            }
            table[num_lines].offset = line_start;
            table[num_lines].length = pos - line_start;
            num_lines++;
            line_start = pos + 1;
        }
        pos++;
    }

    if (line_start < pos) {
        if (num_lines == capacity) {
            capacity = capacity ? capacity * 2 : 16;
            table = realloc(table, capacity * sizeof(LineInfo));
        }
        table[num_lines].offset = line_start;
        table[num_lines].length = pos - line_start;
        num_lines++;
    }

    printf("--- Debug: Line Table ---\n");
    for (int i = 0; i < num_lines; i++) {
        printf("Line %d: Offset = %ld, Length = %d\n", i + 1, table[i].offset, table[i].length);
    }
    printf("-------------------------\n");

    int line_num;
    while (1) {
        printf("Enter line number (0 to quit): ");
        if (scanf("%d", &line_num) != 1) break;
        if (line_num == 0) break;
        if (line_num < 1 || line_num > num_lines) {
            printf("Invalid line number. Try 1..%d\n", num_lines);
            continue;
        }

        LineInfo li = table[line_num - 1];
        if (lseek(fd, li.offset, SEEK_SET) == -1) {
            perror("lseek");
            continue;
        }

        char *buf = malloc(li.length + 1);
        if (!buf) { perror("malloc"); break; }
        ssize_t n = read(fd, buf, li.length);
        if (n < 0) { perror("read"); free(buf); continue; }
        buf[n] = '\0';
        printf("%s\n", buf);
        free(buf);
    }

    close(fd);
    free(table);
    return 0;
}
