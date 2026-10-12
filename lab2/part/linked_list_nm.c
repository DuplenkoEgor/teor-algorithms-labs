#include <stdio.h>
#include <stdlib.h>

struct LinkList
{
    double value;
    struct LinkList* next;
};

void printList(struct LinkList* head) {
    struct LinkList* current = head;
    while (current != NULL) {
        printf("%g -> ", current->value);
        current = current->next;
    }
    printf("NULL\n");
}

void pushBack(struct LinkList** head, double num) {
    struct LinkList* node = malloc(sizeof(struct LinkList));
    if (node == NULL) return;
    node->value = num;
    node->next = NULL;

    if (*head == NULL) {         
        *head = node;
        return;
    }

    struct LinkList* current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = node;
}

void swapPairs(struct LinkList* head) {
    struct LinkList* a = head;

    while (a != NULL && a->next != NULL && a->next->next != NULL) {
        struct LinkList* b = a->next;
        struct LinkList* c = b->next;
        struct LinkList* d = c->next;      

        double tmp = a->value;             
        a->value = c->value;
        c->value = tmp;

        if (d != NULL) {
            tmp = b->value;                
            b->value = d->value;
            d->value = tmp;
            a = d->next;
        } else {
            a = NULL;
        }
    }
}

void freeList(struct LinkList* head) {
    while (head != NULL) {
        struct LinkList* next = head->next;
        free(head);
        head = next;
    }
}

int main() {
    int n;
    printf("Enter n: \n");
    scanf("%d", &n);

    struct LinkList* L = NULL;
    for (int i = 0; i < n; i++) {
        double x;
        scanf("%lf", &x);
        pushBack(&L, x);
    }

    printf("Before: ");
    printList(L);

    swapPairs(L);

    printf("After: ");
    printList(L);

    freeList(L);
    return 0;
}