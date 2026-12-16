#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "list_container.h"
#include "vlist_container.h"
#include "sort.h"
#include "comparator.h"

static Publication mk(const char *t) {
    return publication_create(t, "A", "B", "J", 2000, 1, false, 10, 5);
}

static int is_sorted(Container *c) {
    for (size_t i = 1; i < container_size(c); i++)
        if (publication_cmp(container_get(c, i-1), container_get(c, i)) > 0)
            return 0;
    return 1;
}

void test_sort_all(void) {
    Container *c = list_container_create();
    list_push_back(c, mk("D"));
    list_push_back(c, mk("A"));
    list_push_back(c, mk("C"));
    list_push_back(c, mk("B"));
    bubble_sort(c, cmp_asc);
    assert(is_sorted(c));
    bubble_sort(c, cmp_desc);
    assert(strcmp(list_get(c, 0)->title, "D") == 0);
    list_destroy(c);

    c = vlist_create();
    const char *arr[] = {"E","B","D","A","C"};
    for (int i = 0; i < 5; i++) vlist_push_back(c, mk(arr[i]));
    circle_sort(c, cmp_asc);
    assert(is_sorted(c));
    vlist_destroy(c);
}

int main(void) { test_sort_all(); puts("sort OK"); return 0; }