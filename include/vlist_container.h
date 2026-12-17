#pragma once
#include "container.h"
#define VLIST_BLOCK_SIZE 16

Container*  vlist_from_array(Publication *arr, size_t n);
Publication* vlist_to_array(const Container *c);

typedef struct {
    Publication *blocks;
    size_t capacity;
    size_t size;
} VListImpl;

Container* vlist_create(void);
size_t vlist_size(const Container *c);
Publication* vlist_get(Container *c, size_t idx);
void vlist_swap(Container *c, size_t i, size_t j);
void vlist_push_back(Container *c, Publication p);
void vlist_clear(Container *c);
void vlist_destroy(Container *c);