#ifndef ANAGRAM_H
#define ANAGRAM_H

#include <stddef.h>
#include <stdbool.h>

/* key en az len + 1 karakterlik olmalı */
void make_key(const char *word, size_t len, char *key);

typedef struct{
	char *word;
	char *key;
} Entry;

bool entry_init(Entry *e, const char *start, size_t len);
void entry_free(Entry *e);

#endif
