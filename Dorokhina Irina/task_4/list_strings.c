#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char *data;
    struct Node *next;
};

void append(struct Node **head, const char *str) {//строка в конец списка
    struct Node *node = malloc(sizeof(struct Node));//память под узел
    if (!node) { perror("malloc node"); exit(1); }

    node->data = malloc(strlen(str) + 1);//память под строку 
    if (!node->data) { perror("malloc data"); free(node); exit(1); }
    strcpy(node->data, str);//копируем
    node->next = NULL;

    if (*head == NULL) {
        *head = node;
    } else {
        struct Node *cur = *head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }
}

void print_list(struct Node *head) {//вывод строк
    struct Node *cur = head;
    while (cur) {
        printf("%s\n", cur->data);
        cur = cur->next;
    }
}

void free_list(struct Node *head) {//освобождаем память
    while (head) {
        struct Node *next = head->next;
        free(head->data);
        free(head);
        head = next;
    }
}

int main(void) {
    char buffer[1024];
    struct Node *head = NULL;

    while (1) {
        if (!fgets(buffer, sizeof(buffer), stdin)) break;

        size_t len = strlen(buffer);//\n
        if (len > 0 && buffer[len - 1] == '\n')
            buffer[len - 1] = '\0';

        if (buffer[0] == '.') break;

        append(&head, buffer);
    }

    printf("--- Your lines ---\n");
    print_list(head);
    free_list(head);
    return 0;
}
//cd ~/MyOSTest/"Dorokhina Irina"
//cd task_4
//make clean && make
//./list_strings
