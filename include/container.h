#pragma once
#include <stddef.h>
#include "publication.h"

typedef struct Container Container;

typedef struct Container_operations {
    size_t (*size)(const Container *);
    Publication* (*get)(Container *, size_t);
    void  (*swap)(Container *, size_t, size_t);
    void  (*push_back)(Container *, Publication);
    void  (*clear)(Container *);
    void  (*destroy)(Container *);
} ContainerOps;

struct Container {
    void *impl;
    const ContainerOps *ops;
};

static inline size_t container_size(const Container *c) { return c->ops->size(c); }
static inline Publication* container_get(Container *c, size_t i) { return c->ops->get(c, i); }
static inline void container_swap(Container *c, size_t i, size_t j) { c->ops->swap(c, i, j); }
static inline void container_push_back(Container *c, Publication p) { c->ops->push_back(c, p); }
static inline void container_clear(Container *c) { c->ops->clear(c); }
static inline void container_destroy(Container *c) { c->ops->destroy(c); }
