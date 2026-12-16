#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "publication.h"

void test_io_all(void) {
    Publication p = publication_create("T", "A", "B", "J", 2020, 5, true, 100, 42);
    FILE *f = fopen("/tmp/p.csv", "w");
    publication_to_csv(f, &p);
    fclose(f);

    char line[1024] = "T,A,B,J,2020,5,1,100,42\n";
    Publication q;
    assert(publication_from_csv(line, &q));
    assert(strcmp(q.title, "T") == 0);
    assert(q.release_year == 2020 && q.included_in_RISQ);
    publication_free(&p);
    publication_free(&q);
}

int main(void) { test_io_all(); puts("io OK"); return 0; }