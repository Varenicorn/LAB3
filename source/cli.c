#include "cli.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void usage(const char *p) {
    fprintf(stderr,
        "Usage:\n"
        "%s -g N [-o out.csv] [--container=list|vlist]\n"
        "%s -s [-i in.csv] [-o out.csv] [-t A|D] [--container=list|vlist]\n"
        "%s -P [-i in.csv] [-o out.txt] [--container=list|vlist]\n", p, p, p);
}

bool cli_parse(int argc, char **argv, Options *opt) {
    memset(opt, 0, sizeof(*opt));
    opt->sort_type  = TYPE_ASC;
    opt->cont_type  = CONT_LIST;

    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        if      (!strcmp(a, "-g") || !strcmp(a, "--generate")) {
            if (++i >= argc) { usage(argv[0]); return false; }
            opt->mode = MODE_GENERATE;
            opt->generate_n = atol(argv[i]);
        } else if (!strcmp(a, "-s") || !strcmp(a, "--sort")) {
            opt->mode = MODE_SORT;
        } else if (!strcmp(a, "-P") || !strcmp(a, "-print") || !strcmp(a, "--print")) {
            opt->mode = MODE_PRINT;
        } else if (!strcmp(a, "-o") || !strcmp(a, "--out")) {
            if (++i >= argc) { usage(argv[0]); return false; }
            strncpy(opt->out_file, argv[i], sizeof(opt->out_file)-1);
            opt->has_out = true;
        } else if (!strncmp(a, "--out=", 6)) {
            strncpy(opt->out_file, a+6, sizeof(opt->out_file)-1);
            opt->has_out = true;
        } else if (!strcmp(a, "-i") || !strcmp(a, "--in")) {
            if (++i >= argc) { usage(argv[0]); return false; }
            strncpy(opt->in_file, argv[i], sizeof(opt->in_file)-1);
            opt->has_in = true;
        } else if (!strncmp(a, "--in=", 5)) {
            strncpy(opt->in_file, a+5, sizeof(opt->in_file)-1);
            opt->has_in = true;
        } else if (!strcmp(a, "-t") || !strcmp(a, "--type")) {
            if (++i >= argc) { usage(argv[0]); return false; }
            opt->sort_type = (argv[i][0] == 'D' || argv[i][0] == 'd') ? TYPE_DESC : TYPE_ASC;
        } else if (!strncmp(a, "--type=", 7)) {
            opt->sort_type = (a[7] == 'D' || a[7] == 'd') ? TYPE_DESC : TYPE_ASC;
        } else if (!strncmp(a, "--container=", 12)) {
            opt->cont_type = !strcmp(a+12, "vlist") ? CONT_VLIST : CONT_LIST;
        } else {
            fprintf(stderr, "Unknown arg: %s\n", a);
            usage(argv[0]); return false;
        }
    }
    return opt->mode != MODE_NONE;
}