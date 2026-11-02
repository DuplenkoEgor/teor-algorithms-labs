#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 64

typedef struct chanel {
    char chanel_name[NAME_LEN];
    char program_name[NAME_LEN];
    int time;
    struct chanel *next;
} chanel;

int basket_quantity = 7;
chanel **table = NULL;

void read_line(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    size_t len = strcspn(buf, "\n");
    if (buf[len] == '\n') {
        buf[len] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
}

int read_int(void) {
    char line[32];
    read_line(line, sizeof(line));
    return atoi(line);
}

int get_hash(const char *name, int size) {
    int sum = 0;
    for (int i = 0; name[i] != '\0'; i++) {
        sum += (unsigned char)name[i];
    }
    return sum % size;
}

chanel *find(const char *name) {
    chanel *cur = table[get_hash(name, basket_quantity)];
    while (cur != NULL) {
        if (strcmp(cur->chanel_name, name) == 0) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

void insert(const char *ch_name, const char *prog_name, int user_time) {
    if (find(ch_name) != NULL) {
        printf("Channel already exists\n");
        return;
    }
    chanel *new_chanel = malloc(sizeof(chanel));
    if (new_chanel == NULL) {
        printf("Out of memory\n");
        return;
    }
    snprintf(new_chanel->chanel_name, NAME_LEN, "%s", ch_name);
    snprintf(new_chanel->program_name, NAME_LEN, "%s", prog_name);
    new_chanel->time = user_time;

    int id = get_hash(ch_name, basket_quantity);
    new_chanel->next = table[id];
    table[id] = new_chanel;
    printf("Added to bucket %d\n", id);
}

void edit_elem(const char *ch_name, const char *prog_name, int user_time) {
    chanel *c = find(ch_name);
    if (c == NULL) {
        printf("Not found\n");
        return;
    }
    snprintf(c->program_name, NAME_LEN, "%s", prog_name);
    c->time = user_time;
    printf("Updated\n");
}

void del_elem(const char *ch_name) {
    int id = get_hash(ch_name, basket_quantity);
    chanel *cur = table[id];
    chanel *prev = NULL;
    while (cur != NULL) {
        if (strcmp(cur->chanel_name, ch_name) == 0) {
            if (prev == NULL) {
                table[id] = cur->next;
            } else {
                prev->next = cur->next;
            }
            free(cur);
            printf("Deleted\n");
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    printf("Not found\n");
}

void print_table(void) {
    for (int i = 0; i < basket_quantity; i++) {
        printf("[%d]: ", i);
        chanel *cur = table[i];
        while (cur != NULL) {
            printf("%s | %s | %d  ->  ", cur->chanel_name, cur->program_name, cur->time);
            cur = cur->next;
        }
        printf("NULL\n");
    }
}

void rehash(int new_size) {
    if (new_size <= 0) {
        printf("Invalid size\n");
        return;
    }
    chanel **new_table = calloc(new_size, sizeof(chanel *));
    if (new_table == NULL) {
        printf("Out of memory\n");
        return;
    }

    for (int i = 0; i < basket_quantity; i++) {
        chanel *cur = table[i];
        while (cur != NULL) {
            chanel *next = cur->next;
            int id = get_hash(cur->chanel_name, new_size);
            cur->next = new_table[id];
            new_table[id] = cur;
            cur = next;
        }
    }

    free(table);
    table = new_table;
    basket_quantity = new_size;
    printf("Rehashed, buckets: %d\n", basket_quantity);
}

void free_table(void) {
    for (int i = 0; i < basket_quantity; i++) {
        chanel *cur = table[i];
        while (cur != NULL) {
            chanel *next = cur->next;
            free(cur);
            cur = next;
        }
    }
    free(table);
    table = NULL;
}

int main(void) {
    table = calloc(basket_quantity, sizeof(chanel *));
    if (table == NULL) {
        return 1;
    }

    int choise;
    do {
        printf("--- MENU ---\n");
        printf("Add channel (1)\n");
        printf("Edit channel (2)\n");
        printf("Delete channel (3)\n");
        printf("Print table (4)\n");
        printf("Rehash (5)\n");
        printf("Exit (0)\n");

        choise = read_int();

        char ch_name[NAME_LEN];
        char prog_name[NAME_LEN];
        int user_time;
        int new_size;

        switch (choise) {
            case 1:
                printf("Channel name: ");
                read_line(ch_name, NAME_LEN);
                printf("Program name: ");
                read_line(prog_name, NAME_LEN);
                printf("Time: ");
                user_time = read_int();
                insert(ch_name, prog_name, user_time);
                break;
            case 2:
                printf("Channel name: ");
                read_line(ch_name, NAME_LEN);
                printf("New program name: ");
                read_line(prog_name, NAME_LEN);
                printf("New time: ");
                user_time = read_int();
                edit_elem(ch_name, prog_name, user_time);
                break;
            case 3:
                printf("Channel name: ");
                read_line(ch_name, NAME_LEN);
                del_elem(ch_name);
                break;
            case 4:
                print_table();
                break;
            case 5:
                printf("New bucket count: ");
                new_size = read_int();
                rehash(new_size);
                break;
            case 0:
                break;
            default:
                printf("Invalid choise\n");
        }
    } while (choise != 0);

    free_table();
    return 0;
}