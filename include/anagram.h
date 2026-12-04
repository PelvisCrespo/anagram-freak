#ifndef ANAGRAM_H
#define ANAGRAM_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    char *word;
    char *key;
    size_t order;      /* kaçıncı sırada girildi */
} Entry;

typedef struct {
    Entry *items;
    size_t count;
    size_t capacity;
} WordList;

void wordlist_init(WordList *list);
bool wordlist_add(WordList *list, const char *start, size_t len);
void wordlist_free(WordList *list);

#endif
