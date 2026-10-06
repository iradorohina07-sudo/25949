#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

void print_ids(const char *label) {
    printf("=== %s ===\n", label);
    printf("Real UID:      %d\n", getuid());
    printf("Effective UID: %d\n", geteuid());
}

int try_open(const char *path) {
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        perror("fopen failed");
        return -1;
    }
    printf("fopen OK: %s\n", path);
    fclose(f);
    return 0;
}

int main(void) {
    print_ids("Before setuid");
    printf("\n-- Trying to open data.txt (before drop) --\n");
    try_open("data.txt");

    printf("\n-- Dropping privileges: setuid(getuid()) --\n");
    if (setuid(getuid()) == -1) {
        perror("setuid failed");
        return EXIT_FAILURE;
    }

    printf("\n");
    print_ids("After setuid");
    printf("\n-- Trying to open data.txt (after drop) --\n");
    try_open("data.txt");

    return 0;
}
