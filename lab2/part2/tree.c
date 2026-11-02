#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct tree {
    int val;
    struct tree *left;
    struct tree *right;
};

struct tree *tree_balance(int n) {
    if (n == 0) return NULL;               

    int nl = n / 2;                        
    int nr = n - nl - 1;                   

    struct tree *q = malloc(sizeof(struct tree));
    if (q == NULL) exit(1);               
    q->val = rand() % 100 - 50;            
    q->left = tree_balance(nl);
    q->right = tree_balance(nr);
    return q;
}

void print_tree(struct tree *t, int h) {
    if (t == NULL) return;
    print_tree(t->left, h + 1);
    for (int i = 0; i < h; i++) printf("    ");
    printf("%d\n", t->val);
    print_tree(t->right, h + 1);
}

void to_array(struct tree *t, int *arr, int *idx) {
    if (t == NULL) return;
    to_array(t->left, arr, idx);
    arr[(*idx)++] = t->val;
    to_array(t->right, arr, idx);
}

int cmp(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

int unique(int *arr, int n) {
    if (n == 0) return 0;
    int k = 1;
    for (int i = 1; i < n; i++)
        if (arr[i] != arr[k - 1])
            arr[k++] = arr[i];
    return k;
}

struct tree *create_node(int val) {
    struct tree *node = malloc(sizeof(struct tree));
    if (node == NULL) exit(1);
    node->val = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

struct tree *build(int *arr, int lo, int hi) {
    if (lo > hi) return NULL;
    int mid = (lo + hi) / 2;
    struct tree *node = create_node(arr[mid]);
    node->left = build(arr, lo, mid - 1);
    node->right = build(arr, mid + 1, hi);
    return node;
}

void free_tree(struct tree *t) {
    if (t == NULL) return;
    free_tree(t->left);
    free_tree(t->right);
    free(t);
}

int main(void) {
    srand(time(NULL));

    int n, m;
    printf("Enter n (size of the first tree): ");
    scanf("%d", &n);
    printf("Enter m (size of the second tree): ");
    scanf("%d", &m);
    if (n < 0 || m < 0) return 1;

    struct tree *root1 = tree_balance(n);
    struct tree *root2 = tree_balance(m);

    printf("\nFirst tree:\n");
    print_tree(root1, 0);
    printf("\nSecond tree:\n");
    print_tree(root2, 0);

    int *all = malloc((n + m + 1) * sizeof(int));
    if (all == NULL) return 1;
    int idx = 0;
    to_array(root1, all, &idx);
    to_array(root2, all, &idx);

    qsort(all, n + m, sizeof(int), cmp);
    int total = unique(all, n + m);
    struct tree *root3 = build(all, 0, total - 1);

    printf("\nMerged balanced search tree (%d nodes):\n", total);
    print_tree(root3, 0);

    free(all);
    free_tree(root1);
    free_tree(root2);
    free_tree(root3);
    return 0;
}