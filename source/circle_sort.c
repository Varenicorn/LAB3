#include "sort.h"

void circle_sort(Container *c, Comparator cmp) {
    size_t n = container_size(c);
    if (n < 2) return;
    size_t lo = 0, hi = (size_t)n - 1;
    while (lo < hi) {
        int swapped = 0;
        for (size_t i = lo; i < hi; i++) {
            if (cmp(container_get(c, i), container_get(c, i + 1)) > 0) {
                container_swap(c, i, i + 1);
                swapped = 1;
            }
        }
        hi--;
        for (long i = hi; i > lo; i--) {
            if (cmp(container_get(c, i - 1), container_get(c, i)) > 0) {
                container_swap(c, i - 1, i);
                swapped = 1;
            }
        }
        lo++;
        if (!swapped) break;
    }
}