#define _POSIX_C_SOURCE 200809L
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>     /* strncasecmp */
#include "anagram.h"

static int compare_chars(const void *a, const void *b)
{
    return *(const char *)a - *(const char *)b;
}

static void make_key(const char *word, size_t len, char *key, bool case_sensitive)
{
    for (size_t i = 0; i < len; i++)
        key[i] = case_sensitive ? word[i] : (char)tolower((unsigned char)word[i]);
    key[len] = '\0';
    qsort(key, len, sizeof(char), compare_chars);
}

void wordlist_init(WordList *list)
{
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

bool wordlist_add(WordList *list, const char *start, size_t len, bool case_sensitive)
{
	for(size_t i = 0; i <list->count; i++){
		if(len == strlen(list->items[i].word)){
            int diff = case_sensitive
                ? memcmp(list->items[i].word, start, len)
                : strncasecmp(list->items[i].word, start, len);
            
            if(diff == 0){
            
			list->items[i].count++;
			return true;
            }
        }
	}
    


    if (list->count == list->capacity) {            /* yer kalmadı */
        size_t new_cap = list->capacity ? list->capacity * 2 : 8;
        Entry *tmp = realloc(list->items, new_cap * sizeof *tmp);
        if (tmp == NULL)
            return false;                           /* eski liste duruyor */
        list->items = tmp;
        list->capacity = new_cap;
    }

    char *word = malloc(len + 1);
    char *key = malloc(len + 1);
    if (word == NULL || key == NULL) {
        free(word);
        free(key);
        return false;
    }
    memcpy(word, start, len);
    word[len] = '\0';

    if(!case_sensitive){
        for (size_t i = 0; i < len; i++)
            word[i] = (char)tolower((unsigned char)word[i]);
    }

    make_key(start, len, key, case_sensitive);

    list->items[list->count] = (Entry){ word, key, list->count, 1 };
    list->count++;
    return true;
}

void wordlist_free(WordList *list)
{
    for (size_t i = 0; i < list->count; i++) {
        free(list->items[i].word);
        free(list->items[i].key);
    }
    free(list->items);
    wordlist_init(list);
}

static int compare_entries(const void *a, const void *b)
{
    const Entry *x = a;
    const Entry *y = b;

    int result = strcmp(x->key, y->key);   /* önce anahtar */
    if (result != 0)
        return result;

    return (x->order > y->order) - (x->order < y->order);  /* sonra sıra */
}

void wordlist_sort(WordList *list)
{
    if (list->count > 1)
        qsort(list->items, list->count, sizeof *list->items, compare_entries);
}

size_t wordlist_group_end(const WordList *list, size_t start)
{
    size_t end = start + 1;
    while (end < list->count &&
           strcmp(list->items[start].key, list->items[end].key) == 0)
        end++;
    return end;     /* grubun bittiği yerin bir sonrası */
}

