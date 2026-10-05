#include <stdio.h>

int main() {
    int x = 5;
    int *ptr = &x;
    int **ptrptr = &ptr;

    printf("%d, %p, %p ==== %d\n", x, ptr, **ptrptr);

    return 0;
}