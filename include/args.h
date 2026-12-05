#ifndef ARGS_H
#define ARGS_H
#include <stdbool.h>

typedef struct {
    
    bool case_sensitive;
    bool dont_show_repeat;

    const char *input;
} Options;

bool parse_args(int argc, char *argv[], Options *opts);

#endif
