#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <string.h>

typedef struct {
    long offset;
    int length;
} LineInfo;

static const char *g_filename = NULL;// имя файла и дискриптор 
static int g_fd = -1;

void alarm_handler(int sig) {//обработчик сигнала
    (void)sig;
    const char *msg = "\n[TIMEOUT] Time is up! Printing full file content...\n";
    write(STDOUT_FILENO, msg, strlen(msg));

    int fd = open(g_filename, O_RDONLY);//открываю заново, чтение блоками и вывод 
    if (fd != -1) {
        char buf[4096];
        ssize_t n;
        while ((n = read(fd, buf, sizeof(buf))) > 0) {
            write(STDOUT_FILENO, buf, n);
        }
        close(fd);
    }
    _exit(EXIT_SUCCESS);
}

int main(int argc, char *argv[]) {//проверка, открытие 
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    g_filename = argv[1];
    int fd = open(g_filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    g_fd = fd;

    LineInfo *table = NULL;//построение таблицы 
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

    printf("--- Debug: Line Table ---\n");//вывод таблицы 
    for (int i = 0; i < num_lines; i++) {
        printf("Line %d: Offset = %ld, Length = %d\n",
               i + 1, table[i].offset, table[i].length);
    }
    printf("-------------------------\n");

    signal(SIGALRM, alarm_handler);//установка обработчика

    int line_num;//при глашение
    while (1) {
        printf("Enter line number (0 to quit, 5 sec timeout): ");
        fflush(stdout);

        alarm(5);//таймер
        int res = scanf("%d", &line_num);
        alarm(0);

        if (res != 1) {//проверка число нет
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }
        if (line_num == 0) break;
        if (line_num < 1 || line_num > num_lines) {
            printf("Invalid line number. Try 1..%d\n", num_lines);
            continue;
        }

        LineInfo li = table[line_num - 1];//смещение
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
    //make clean && make
    //./line_lookup_alarm test.txt

    close(fd);
    free(table);
    return 0;
}
