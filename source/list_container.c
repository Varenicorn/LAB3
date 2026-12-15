#include "list_container.h"
#include <stdlib.h>
#include <string.h>

static const ContainerOps list_ops;

Container* list_container_create(void) {
    Container *c = malloc(sizeof(Container));
    ListImpl *impl = calloc(1, sizeof(ListImpl));
    if (!c || !impl) { free(c); free(impl); return NULL; }
    c->impl = impl;
    c->ops  = &list_ops;
    return c;
}

size_t list_size(const Container *c) {
    return ((ListImpl*)c->impl)->size;
}

ListNode* list_begin(const Container *c) { return ((ListImpl*)c->impl)->head; }
ListNode* list_end(const Container *c)   { return NULL; }
ListNode* list_next(ListNode *n)         { return n ? n->next : NULL; }
ListNode* list_prev(ListNode *n)         { return n ? n->prev : NULL; }

Publication* list_get(Container *c, size_t idx) {
    ListImpl *l = c->impl;
    if (idx >= l->size) return NULL;
    ListNode *cur = l->head;
    for (size_t i = 0; i < idx; i++) cur = cur->next;
    return &cur->data;
}

void list_push_back(Container *c, Publication p) {
    ListImpl *l = c->impl;
    ListNode *n = malloc(sizeof(ListNode));
    n->data = p; n->next = NULL; n->prev = l->tail;
    if (l->tail) l->tail->next = n; else l->head = n;
    l->tail = n;
    l->size++;
}

void list_push_front(Container *c, Publication p) {
    ListImpl *l = c->impl;
    ListNode *n = malloc(sizeof(ListNode));
    n->data = p; n->prev = NULL; n->next = l->head;
    if (l->head) l->head->prev = n; else l->tail = n;
    l->head = n;
    l->size++;
}

void list_insert(Container *c, size_t idx, Publication p) {
    ListImpl *l = c->impl;
    if (idx == 0)          { list_push_front(c, p); return; }
    if (idx >= l->size)    { list_push_back(c, p);  return; }
    ListNode *cur = l->head;
    for (size_t i = 0; i < idx; i++) cur = cur->next;
    ListNode *n = malloc(sizeof(ListNode));
    n->data = p;
    n->prev = cur->prev;
    n->next = cur;
    cur->prev->next = n;
    cur->prev = n;
    l->size++;
}

void list_remove(Container *c, size_t idx) {
    ListImpl *l = c->impl;
    if (idx >= l->size) return;
    ListNode *cur = l->head;
    for (size_t i = 0; i < idx; i++) cur = cur->next;
    if (cur->prev) cur->prev->next = cur->next; else l->head = cur->next;
    if (cur->next) cur->next->prev = cur->prev; else l->tail = cur->prev;
    publication_free(&cur->data);
    free(cur);
    l->size--;
}

void list_remove_front(Container *c) { list_remove(c, 0); }
void list_remove_back(Container *c) {
    ListImpl *l = c->impl;
    if (l->size) list_remove(c, l->size - 1);
}

void list_swap(Container *c, size_t i, size_t j) {
    if (i == j) return;
    ListImpl *l = c->impl;
    if (i >= l->size || j >= l->size) return;
    ListNode *a = l->head, *b = l->head;
    for (size_t k = 0; k < i; k++) a = a->next;
    for (size_t k = 0; k < j; k++) b = b->next;
    Publication tmp = a->data;
    a->data = b->data;
    b->data = tmp;
}

void list_clear(Container *c) {
    ListImpl *l = c->impl;
    ListNode *cur = l->head;
    while (cur) {
        ListNode *nx = cur->next;
        publication_free(&cur->data);
        free(cur);
        cur = nx;
    }
    l->head = l->tail = NULL;
    l->size = 0;
}

void list_destroy(Container *c) {
    if (!c) return;
    list_clear(c);
    free(c->impl);
    free(c);
}

Container* list_from_array(Publication *arr, size_t n) {
    Container *c = list_container_create();
    for (size_t i = 0; i < n; i++) list_push_back(c, publication_copy(&arr[i]));
    return c;
}

Publication* list_to_array(const Container *c) {
    size_t n = list_size(c);
    Publication *arr = malloc(sizeof(Publication) * (n ? n : 1));
    ListNode *cur = list_begin(c);
    for (size_t i = 0; i < n; i++, cur = list_next(cur))
        arr[i] = publication_copy(&cur->data);
    return arr;
}

static const ContainerOps list_ops = {
    .size = list_size,
    .get = list_get,
    .swap = list_swap,
    .push_back = list_push_back,
    .clear = list_clear,
    .destroy = list_destroy,
};