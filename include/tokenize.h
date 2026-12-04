#ifndef TOKENIZE_H
#define TOKENIZE_H

#include <stdbool.h>   /* bool, true, false */
#include <stddef.h>    /* size_t */

typedef struct {
    const char *start;  /* kelimenin ilk harfinin adresi */
    size_t len;         /* kelime kaç karakter */
} Token;

bool next_token(const char **cursor, Token *token);

#endif
