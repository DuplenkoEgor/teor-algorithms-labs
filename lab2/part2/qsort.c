#include <stdio.h>
#include <stdlib.h>

// Comparison function for integers
int compare_ints(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

// Comparison function for doubles
int compare_doubles(const void *a, const void *b) {
    return (*(double*)a - *(double*)b);
}

// qsort function
void qsort(void *base, size_t nmemb, size_t size, int (*compar)(const void *, const void *)) {
    if (nmemb <= 1) {
        return;
    }

    char *array = (char *)base;
    char *pivot = array + (nmemb / 2) * size;
    char *left = array;
    char *right = array + (nmemb - 1) * size;

    while (left <= right) {
        while (compar(left, pivot) < 0) {
            left += size;
        }
        while (compar(right, pivot) > 0) {
            right -= size;
        }
        if (left <= right) {
            // Swap elements
            for (size_t i = 0; i < size; i++) {
                char temp = left[i];
                left[i] = right[i];
                right[i] = temp;
            }
            left += size;
            right -= size;
        }
    }

    // Recursively sort the left and right subarrays
    qsort(array, (right - array) / size + 1, size, compar);
    qsort(left, (array + nmemb * size - left) / size, size, compar);
}

int main() {
    int arr[] = {3, 6, 8, 10, 1, 2, 1};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    qsort(arr, n, sizeof(int), compare_ints);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
