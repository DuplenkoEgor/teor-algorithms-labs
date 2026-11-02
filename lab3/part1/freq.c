#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 64

typedef struct node {
    char name[NAME_LEN];
    int orders;
    long total_qty;
    struct node *left;
    struct node *right;
} node;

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

node *tree_find(node *root, const char *name) {
    while (root != NULL) {
        int cmp = strcmp(name, root->name);
        if (cmp == 0) {
            return root;
        }
        root = cmp < 0 ? root->left : root->right;
    }
    return NULL;
}

int tree_add(node **root, const char *name, int qty) {
    node **link = root;
    while (*link != NULL) {
        int cmp = strcmp(name, (*link)->name);
        if (cmp == 0) {
            (*link)->orders++;
            (*link)->total_qty += qty;
            return 1;
        }
        link = cmp < 0 ? &(*link)->left : &(*link)->right;
    }
    node *n = malloc(sizeof(node));
    if (n == NULL) {
        return 0;
    }
    snprintf(n->name, NAME_LEN, "%s", name);
    n->orders = 1;
    n->total_qty = qty;
    n->left = NULL;
    n->right = NULL;
    *link = n;
    return 1;
}

void tree_print(node *root) {
    if (root == NULL) {
        return;
    }
    tree_print(root->left);
    printf("%-30s | замовлень: %d | одиниць: %ld\n", root->name, root->orders, root->total_qty);
    tree_print(root->right);
}

void tree_free(node *root) {
    if (root == NULL) {
        return;
    }
    tree_free(root->left);
    tree_free(root->right);
    free(root);
}

void add_order(node **shops, node **products) {
    char shop[NAME_LEN];
    char product[NAME_LEN];
    int qty;

    printf("Назва супермаркету: ");
    read_line(shop, NAME_LEN);
    printf("Назва продукту: ");
    read_line(product, NAME_LEN);
    printf("Кількість: ");
    qty = read_int();

    if (shop[0] == '\0' || product[0] == '\0') {
        printf("Назви не можуть бути порожніми\n");
        return;
    }
    if (qty <= 0) {
        printf("Кількість має бути додатним числом\n");
        return;
    }
    if (!tree_add(shops, shop, qty) || !tree_add(products, product, qty)) {
        printf("Недостатньо пам'яті\n");
        return;
    }
    printf("Замовлення додано\n");
}

void query_shop(node *shops) {
    char shop[NAME_LEN];
    printf("Назва супермаркету: ");
    read_line(shop, NAME_LEN);
    node *n = tree_find(shops, shop);
    if (n == NULL) {
        printf("Замовлень для супермаркету \"%s\" не знайдено\n", shop);
        return;
    }
    printf("Супермаркет \"%s\": замовлень - %d, замовлено одиниць товару - %ld\n", n->name, n->orders, n->total_qty);
}

void query_product(node *products) {
    char product[NAME_LEN];
    printf("Назва продукту: ");
    read_line(product, NAME_LEN);
    node *n = tree_find(products, product);
    if (n == NULL) {
        printf("Замовлень продукту \"%s\" не знайдено\n", product);
        return;
    }
    printf("Продукт \"%s\" по всіх супермаркетах: замовлень - %d, загальна кількість - %ld\n", n->name, n->orders, n->total_qty);
}

void show(node *root) {
    if (root == NULL) {
        printf("Словник порожній\n");
        return;
    }
    tree_print(root);
}

int main(void) {
    node *shops = NULL;
    node *products = NULL;
    int choice;

    do {
        printf("\n--- Найшвидший: меню ---\n");
        printf("Додати замовлення (1)\n");
        printf("Кількість замовлень за супермаркетом (2)\n");
        printf("Загальна кількість продукту по всіх супермаркетах (3)\n");
        printf("Показати словник супермаркетів (4)\n");
        printf("Показати словник продуктів (5)\n");
        printf("Вихід (0)\n");
        printf("Ваш вибір: ");

        choice = read_int();

        switch (choice) {
            case 1:
                add_order(&shops, &products);
                break;
            case 2:
                query_shop(shops);
                break;
            case 3:
                query_product(products);
                break;
            case 4:
                show(shops);
                break;
            case 5:
                show(products);
                break;
            case 0:
                break;
            default:
                printf("Невірний вибір\n");
        }
    } while (choice != 0);

    tree_free(shops);
    tree_free(products);
    return 0;
}   