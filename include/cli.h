#pragma once
#include <stdbool.h>

typedef enum { MODE_NONE, MODE_GENERATE, MODE_SORT, MODE_PRINT } Mode;
typedef enum { TYPE_ASC, TYPE_DESC } SortType;
typedef enum { CONT_LIST, CONT_VLIST } ContType;

typedef struct {
    Mode mode;
    long generate_n;
    char in_file[256];
    char out_file[256];
    bool has_in, has_out;
    SortType sort_type;
    ContType cont_type;
} Options;

bool cli_parse(int argc, char **argv, Options *opt);