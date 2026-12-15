
#include <stdio.h>
#include "container.h"
#include "publication.h"
#include "cli.h"

void publication_to_csv(FILE *f, const Publication *p);
bool publication_from_csv(const char *line, Publication *out);

void print_table_header(FILE *f);
void print_table_row(FILE *f, const Publication *p);

void save_container_csv(const Container *c, const char *filename);
Container* load_container_csv(const char *filename, ContType type);
void print_container_table(const Container *c, FILE *f);

char* read_csv_field(const char **cursor, char *buf, size_t bufsize);