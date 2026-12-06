#ifndef TOKENIZE_H
#define TOKENIZE_H

#include <stdbool.h>   /* bool, true, false */
#include <stddef.h>    /* size_t */
#include <anagram.h>
#include <args.h>

typedef struct {
    const char *start;  /* kelimenin ilk harfinin adresi */
    size_t len;         /* kelime kaç karakter */
} Token;

bool start_tokenize(const Options *opts, WordList *list);

#endif
