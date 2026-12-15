#pragma once
#include <stdbool.h>

typedef struct {
    char *title;
    char *first_authors_surname;
    char *initials;
    char *name_of_journal;
    int release_year;
    int volume;
    bool included_in_RISQ;
    int pages;
    int number_of_quotes;
} Publication;

Publication publication_create(const char *title, const char *first_authors_surname,
                               const char *initials, const char *name_of_journal,
                               int release_year, int volume, bool included_in_RISQ,
                               int pages, int number_of_quotes);
Publication publication_copy(const Publication *p);
void publication_free(Publication *p);
void publication_print(const Publication *p);
int publication_cmp(const Publication *a, const Publication *b);


