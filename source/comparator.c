#include "comparator.h"
int cmp_asc(const Publication *a, const Publication *b)  { return publication_cmp(a, b); }
int cmp_desc(const Publication *a, const Publication *b) { return -publication_cmp(a, b); }