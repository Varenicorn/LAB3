#pragma once
#include "publication.h"
typedef int (*Comparator)(const Publication*, const Publication*);
int cmp_asc(const Publication *a, const Publication *b);
int cmp_desc(const Publication *a, const Publication *b);