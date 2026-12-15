#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cli.h"
#include "container.h"
#include "list_container.h"
#include "vlist_container.h"
#include "generator.h"
#include "sort.h"
#include "io.h"
#include "comparator.h"

static Container* make_container(ContType t) {
    return (t == CONT_VLIST) ? vlist_create() : list_container_create();
}

int main(int argc, char **argv) {
    Options opt;
    if (!cli_parse(argc, argv, &opt)) {
        fprintf(stderr, "Bad arguments\n");
        return 1;
    }

    Container *c = make_container(opt.cont_type);
    if (!c) { fprintf(stderr, "OOM\n"); return 1; }

    if (opt.mode == MODE_GENERATE) {
    long n = opt.generate_n;
    if (n <= 0) { fprintf(stderr, "N must be > 0\n"); return 1; }
    if (!generate_via_llm(c, (size_t)n)) {
        generate_bank(c, (size_t)n);
    }
    save_container_csv(c, opt.has_out ? opt.out_file : NULL);
    container_destroy(c);
    return 0;
}

    if (opt.mode == MODE_SORT) {
        Container *loaded = load_container_csv(opt.has_in ? opt.in_file : NULL, opt.cont_type);
        container_destroy(c);
        c = loaded;
        if (!c) return 1;
        Comparator cmp = (opt.sort_type == TYPE_DESC) ? cmp_desc : cmp_asc;
        bubble_sort(c, cmp);
        save_container_csv(c, opt.has_out ? opt.out_file : NULL);
        container_destroy(c);
        return 0;
    }

    if (opt.mode == MODE_PRINT) {
        Container *loaded = load_container_csv(opt.has_in ? opt.in_file : NULL, opt.cont_type);
        container_destroy(c);
        c = loaded;
        if (!c) return 1;
        FILE *f = opt.has_out ? fopen(opt.out_file, "w") : stdout;
        if (!f) { perror("fopen"); return 1; }
        print_container_table(c, f);
        if (f != stdout) fclose(f);
        container_destroy(c);
        return 0;
    }

    container_destroy(c);
    return 0;
}