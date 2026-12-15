#include "sort.h"

void bubble_sort(Container *c, Comparator cmp) {
    size_t n = container_size(c);
    if (n < 2) return;
    for (size_t i = 0; i + 1 < n; i++) {
        int swapped = 0;
        for (size_t j = 0; j + 1 < n - i; j++) {
            Publication *a = container_get(c, j);
            Publication *b = container_get(c, j + 1);
            if (cmp(a, b) > 0) {
                container_swap(c, j, j + 1);
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}