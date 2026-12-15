#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <string.h>

typedef struct {
    long offset;
    int length;
} LineInfo;

static char *g_map = NULL;//указатель на отображение и размер файла
static size_t g_size = 0;

void alarm_handler(int sig) {//обработчик печатает файл 
    (void)sig;
    const char *msg = "\n[TIMEOUT] Time is up! Printing full file content...\n";
    write(STDOUT_FILENO, msg, strlen(msg));
    if (g_map && g_size > 0) {
        write(STDOUT_FILENO, g_map, g_size);
    }
    _exit(EXIT_SUCCESS);
}

int main(int argc, char *argv[]) { 
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY); //пусто или нет       
    if (fd == -1) {
        perror("open");
        return 1;
    }

    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("fstat");
        close(fd);
        return 1;
    }

    if (st.st_size == 0) {
        printf("File is empty.\n");
        close(fd);
        return 0;
    }

    g_size = (size_t)st.st_size;//отображаю в память 
    g_map = mmap(NULL, g_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (g_map == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return 1;
    }
    close(fd);

    LineInfo *table = NULL;// построение таблицы 
    int num_lines = 0, capacity = 0;
    long line_start = 0;

    for (size_t i = 0; i < g_size; i++) {
        if (g_map[i] == '\n') {
            if (num_lines == capacity) {
                capacity = capacity ? capacity * 2 : 16;
                table = realloc(table, capacity * sizeof(LineInfo));
            }
            table[num_lines].offset = line_start;
            table[num_lines].length = (int)(i - line_start);
            num_lines++;
            line_start = (long)i + 1;
        }
    }
    if (line_start < (long)g_size) {//\n отдельно 
        if (num_lines == capacity) {
            capacity = capacity ? capacity * 2 : 16;
            table = realloc(table, capacity * sizeof(LineInfo));
        }
        table[num_lines].offset = line_start;
        table[num_lines].length = (int)(g_size - line_start);
        num_lines++;
    }

    printf("--- Debug: Line Table ---\n");// вывод таблицы 
    for (int i = 0; i < num_lines; i++) {
        printf("Line %d: Offset = %ld, Length = %d\n",
               i + 1, table[i].offset, table[i].length);
    }
    printf("-------------------------\n");

    signal(SIGALRM, alarm_handler);

    int line_num;//прглашение
    while (1) {
        printf("Enter line number (0 to quit, 5 sec timeout): ");
        fflush(stdout);

        alarm(5);
        int res = scanf("%d", &line_num);
        alarm(0);

        if (res != 1) {// если ввели не число 
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }
        if (line_num == 0) break;
        if (line_num < 1 || line_num > num_lines) {
            printf("Invalid line number. Try 1..%d\n", num_lines);
            continue;
        }

        LineInfo li = table[line_num - 1];
        fwrite(g_map + li.offset, 1, li.length, stdout);
        fputc('\n', stdout);
    }
    //make clean && make
    //./line_lookup_mmap test.txt
    //./line_lookup_mmap empty.txt

    free(table);
    munmap(g_map, g_size);
    return 0;
}
