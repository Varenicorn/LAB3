#pragma once
#include "container.h"
#include "publication.h"

typedef struct ListNode {
    Publication data;
    struct ListNode *prev, *next;
} ListNode;

typedef struct {
    ListNode *head, *tail;
    size_t    size;
} ListImpl;

Container* list_container_create(void);

size_t      list_size(const Container *c);
Publication* list_get(Container *c, size_t idx);
void list_swap(Container *c, size_t i, size_t j);
void list_push_back(Container *c, Publication p);
void list_push_front(Container *c, Publication p);
void list_insert(Container *c, size_t idx, Publication p);
void list_remove(Container *c, size_t idx);
void list_remove_front(Container *c);
void list_remove_back(Container *c);
ListNode* list_begin(const Container *c);
ListNode* list_end(const Container *c);
ListNode* list_next(ListNode *n);
ListNode* list_prev(ListNode *n);
void list_clear(Container *c);
void list_destroy(Container *c);

Container*  list_from_array(Publication *arr, size_t n);
Publication* list_to_array(const Container *c);
