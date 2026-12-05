#ifndef ANAGRAM_H
#define ANAGRAM_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    char *word;
    char *key;
    size_t order;      /* kaçıncı sırada girildi */
    size_t count;
} Entry;

typedef struct {
    Entry *items;
    size_t count;
    size_t capacity;
} WordList;

void wordlist_init(WordList *list);
bool wordlist_add(WordList *list, const char *start, size_t len, bool case_sensitive);
void wordlist_free(WordList *list);

void wordlist_sort(WordList *list);
size_t wordlist_group_end(const WordList *list, size_t start);

#endif
