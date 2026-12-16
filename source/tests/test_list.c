#include <assert.h>
#include <stdio.h>
#include "list_container.h"
#include "publication.h"

static Publication mk(const char *t) {
    return publication_create(t, "A", "B", "J", 2000, 1, false, 10, 5);
}

void test_list_all(void) {
    Container *c = list_container_create();
    assert(list_size(c) == 0);
    Publication p1 = mk("Z"), p2 = mk("A"), p3 = mk("M");
    list_push_back(c, p1);
    list_push_back(c, p2);
    list_push_front(c, p3);
    assert(list_size(c) == 3);
    assert(strcmp(list_get(c, 0)->title, "M") == 0);
    assert(strcmp(list_get(c, 1)->title, "Z") == 0);
    assert(strcmp(list_get(c, 2)->title, "A") == 0);

    list_swap(c, 0, 2);
    assert(strcmp(list_get(c, 0)->title, "A") == 0);
    assert(strcmp(list_get(c, 2)->title, "M") == 0);

    list_remove(c, 1);
    assert(list_size(c) == 2);

    ListNode *it = list_begin(c);
    assert(it && strcmp(it->data.title, "A") == 0);
    it = list_next(it);
    assert(it && strcmp(it->data.title, "M") == 0);
    assert(list_next(it) == NULL);

    list_clear(c);
    assert(list_size(c) == 0);
    list_destroy(c);
}

int main(void) { test_list_all(); puts("list OK"); return 0; }