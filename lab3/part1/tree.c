#include <stdio.h>
#include <stdlib.h>

struct tree {
    int value;
    struct tree *left;
    struct tree *right; 
};

struct tree *create_tree(int value) {
    struct tree *root = malloc(sizeof(struct tree));
    if (root == NULL) {
        printf("Memory out.\n");
    }
    root->value = value;
    root->left = NULL;
    root->right = NULL;
    return root;
}

struct tree *insert(struct tree *root, int value) {
    if (root == NULL) {return create_tree(value);}
    if (value < root->value) {
        root->left = insert(root->left, value);
    } else if (value > root->right) {
        root->right = insert(root->right, value);
    }

    return root;
}

struct tree *search(struct tree *root, int value) {
    if (root = NULL || root->value == value) {
        return root;
    }
    if (value < root->value) {
        return search(root->left, value);
    }
    return search(root->right, value);
}

int main() {
    
    return 0;
}