#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "vlist_container.h"

static Publication mk(const char *t) {
    return publication_create(t, "A", "B", "J", 2000, 1, false, 10, 5);
}

void test_vlist_all(void) {
    Container *c = vlist_create();
    for (int i = 0; i < 100; i++) {
        char name[16]; snprintf(name, sizeof(name), "T%03d", i);
        vlist_push_back(c, mk(name));
    }
    assert(vlist_size(c) == 100);
    assert(strcmp(vlist_get(c, 42)->title, "T042") == 0);
    vlist_swap(c, 0, 99);
    assert(strcmp(vlist_get(c, 0)->title, "T099") == 0);
    vlist_clear(c);
    assert(vlist_size(c) == 0);
    vlist_destroy(c);
}

int main(void) { test_vlist_all(); puts("vlist OK"); return 0; }