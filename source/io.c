#include "io.h"
#include <stdlib.h>
#include <string.h>
#include "vlist_container.h"
#include "cli.c"
char* read_csv_field(const char **cursor, char *buf, size_t bufsize) {
    const char *p = *cursor;
    size_t i = 0;
    if (*p == '"') {
        p++;
        while (*p && !(*p == '"' && (p[1] != '"'))) {
            if (*p == '"' && p[1] == '"') { p++; }
            if (i + 1 < bufsize) buf[i++] = *p;
            p++;
        }
        if (*p == '"') p++;
        if (*p == ',') p++;
    } else {
        while (*p && *p != ',' && *p != '\n' && *p != '\r') {
            if (i + 1 < bufsize) buf[i++] = *p;
            p++;
        }
        if (*p == ',') p++;
    }
    buf[i] = '\0';
    *cursor = p;
    return buf;
}

void publication_to_csv(FILE *f, const Publication *p) {
    fprintf(f, "\"%s\",\"%s\",\"%s\",\"%s\",%d,%d,%s,%d,%d\n",
        p->title, p->first_authors_surname, p->initials, p->name_of_journal,
        p->release_year, p->volume, p->included_in_RISQ ? "1" : "0",
        p->pages, p->number_of_quotes);
}

bool publication_from_csv(const char *line, Publication *out) {
    char buf[512];
    const char *cur = line;
    char f[9][512];
    for (int i = 0; i < 9; i++) {
        read_csv_field(&cur, buf, sizeof(buf));
        strncpy(f[i], buf, 511);
        f[i][511] = '\0';
    }
    *out = publication_create(f[0], f[1], f[2], f[3],
                              atoi(f[4]), atoi(f[5]), atoi(f[6]) != 0,
                              atoi(f[7]), atoi(f[8]));
    return true;
}

void print_table_header(FILE *f) {
    fprintf(f, "%-40s %-20s %-6s %-25s %4s %4s %-3s %4s %5s\n",
        "Title", "Author", "Init", "Journal", "Year", "Vol", "RINC", "Pp", "Cit");
    for (int i = 0; i < 130; i++) fputc('-', f);
    fputc('\n', f);
}

void print_table_row(FILE *f, const Publication *p) {
    fprintf(f, "%-40s %-20s %-6s %-25s %4d %4d %-3s %4d %5d\n",
        p->title, p->first_authors_surname, p->initials, p->name_of_journal,
        p->release_year, p->volume, p->included_in_RISQ ? "YES" : "NO",
        p->pages, p->number_of_quotes);
}

void print_container_table(const Container *c, FILE *f) {
    print_table_header(f);
    for (size_t i = 0; i < container_size(c); i++) {
        print_table_row(f, container_get((Container*)c, i));
    }
}

void save_container_csv(const Container *c, const char *filename) {
    FILE *f = filename ? fopen(filename, "w") : stdout;
    if (!f) { perror("fopen"); return; }
    if (filename) fprintf(f, "Title,Author,Initials,Journal,Year,Volume,RINC,Pages,Citations\n");
    for (size_t i = 0; i < container_size(c); i++)
        publication_to_csv(f, container_get((Container*)c, i));
    if (filename) fclose(f);
}

Container* load_container_csv(const char *filename, ContType type) {
    FILE *f = filename ? fopen(filename, "r") : stdin;
    if (!f) { perror("fopen"); return NULL; }
    Container *c = (type == CONT_VLIST) ? vlist_create() : list_container_create();
    char line[4096];
    bool first = true;
    while (fgets(line, sizeof(line), f)) {
        if (first && filename) { first = false; continue; } // skip header
        if (!first) first = false;
        Publication p;
        if (publication_from_csv(line, &p)) {
            container_push_back(c, p);
        }
    }
    if (filename) fclose(f);
    return c;
}