#ifndef ANAGRAM_H
#define ANAGRAM_H

#include <stddef.h>

/* key en az len + 1 karakterlik olmalı */
void make_key(const char *word, size_t len, char *key);

#endif
