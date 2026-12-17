#include "vlist_container.h"
#include <stdlib.h>

static const ContainerOps vlist_ops;

Container* vlist_create() {
    Container *c = malloc(sizeof(Container));
    VListImpl *v = calloc(1, sizeof(VListImpl));
    if (!c || !v) { free(c); free(v); return NULL; }
    c->impl = v;
    c->ops = &vlist_ops;
    return c;
}

size_t vlist_size(const Container *c) { return ((VListImpl*)c->impl)->size; }

static void vlist_ensure(VListImpl *v, size_t need) {
    if (need <= v->capacity) return;
    size_t cap = v->capacity ? v->capacity : 4;
    while (cap < need) cap *= 2;
    Publication *nb = realloc(v->blocks, cap * VLIST_BLOCK_SIZE * sizeof(Publication));
    if (!nb) return;
    v->blocks   = nb;
    v->capacity = cap;
}

Publication* vlist_get(Container *c, size_t idx) {
    VListImpl *v = c->impl;
    if (idx >= v->size) return NULL;
    return &v->blocks[idx];
}

void vlist_push_back(Container *c, Publication p) {
    VListImpl *v = c->impl;
    size_t blk = v->size / VLIST_BLOCK_SIZE + 1;
    vlist_ensure(v, blk);
    v->blocks[v->size] = p;
    v->size++;
}

void vlist_swap(Container *c, size_t i, size_t j) {
    VListImpl *v = c->impl;
    if (i >= v->size || j >= v->size) return;
    Publication tmp = v->blocks[i];
    v->blocks[i] = v->blocks[j];
    v->blocks[j] = tmp;
}

void vlist_clear(Container *c) {
    VListImpl *v = c->impl;
    for (size_t i = 0; i < v->size; i++) publication_free(&v->blocks[i]);
    v->size = 0;
}

void vlist_destroy(Container *c) {
    if (!c) return;
    vlist_clear(c);
    free(((VListImpl*)c->impl)->blocks);
    free(c->impl);
    free(c);
}

Container* vlist_from_array(Publication *arr, size_t n) {
    Container *c = vlist_create();
    if (!c) return NULL;
    for (size_t i = 0; i < n; i++)
        vlist_push_back(c, publication_copy(&arr[i]));
    return c;
}

Publication* vlist_to_array(const Container *c) {
    size_t n = vlist_size(c);
    Publication *arr = malloc(sizeof(Publication) * (n ? n : 1));
    if (!arr) return NULL;
    VListImpl *v = c->impl;
    for (size_t i = 0; i < n; i++)
        arr[i] = publication_copy(&v->blocks[i]);
    return arr;
}

static const ContainerOps vlist_ops = {
    .size = vlist_size,
    .get = vlist_get,
    .swap = vlist_swap,
    .push_back = vlist_push_back,
    .clear = vlist_clear,
    .destroy = vlist_destroy,
};