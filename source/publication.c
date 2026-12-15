#include "publication.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *memory_manager(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    char *r = malloc(n);
    if (r) memcpy(r, s, n);
    return r;
}

Publication publication_create(const char *title, const char *first_authors_surname,
                               const char *initials, const char *name_of_journal,
                               int release_year, int volume, bool included_in_RISQ,
                               int pages, int number_of_quotes) {
    Publication p;
    p.title = memory_manager(title);
    p.first_authors_surname = memory_manager(first_authors_surname);
    p.initials = memory_manager(initials);
    p.name_of_journal = memory_manager(name_of_journal);
    p.release_year = release_year;
    p.volume = volume;
    p.included_in_RISQ = included_in_RISQ;
    p.pages = pages;
    p.number_of_quotes = number_of_quotes;
    return p;
}

Publication publication_copy(const Publication *p) {
    return publication_create(p->title, p->first_authors_surname, p->initials,
                              p->name_of_journal, p->release_year, p->volume, p->included_in_RISQ,
                              p->pages, p->number_of_quotes);
}

void publication_free(Publication *p) {
    if (!p) return;
    free(p->title);        p->title = NULL;
    free(p->first_authors_surname); p->first_authors_surname = NULL;
    free(p->initials);     p->initials = NULL;
    free(p->name_of_journal);      p->name_of_journal = NULL;
}

void publication_print(const Publication *p) {
    printf("%-40s %-20s %-6s %-25s %4d %4d %-3s %4d %5d\n",
           p->title ? p->title : "",
           p->first_authors_surname ? p->first_authors_surname : "",
           p->initials ? p->initials : "",
           p->name_of_journal ? p->name_of_journal : "",
           p->release_year, p->volume,
           p->included_in_RISQ ? "YES" : "NO",
           p->pages, p->number_of_quotes);
}

int publication_cmp(const Publication *a, const Publication *b) {
    int c = strcmp(a->title, b->title);
    if (c) return c;
    c = strcmp(a->first_authors_surname, b->first_authors_surname);
    if (c) return c;
    if (a->release_year < b->release_year) return -1;
    if (a->release_year > b->release_year) return  1;
    return 0;
}
