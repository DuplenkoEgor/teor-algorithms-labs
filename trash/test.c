#include <stdio.h>


void fake_change_pointer(int *f) {
    f = NULL;
}

void real_change_pointer(int **f) {
    *f = NULL;
}


int main() {
    int x = 5;
    int *pont = &x;

    fake_change_pointer(pont);
    printf("после tryChange:  %p\n", (void *)pont);

    real_change_pointer(&pont);
    printf("после realChange: %p\n", (void *)pont);
      
    return 0;
}