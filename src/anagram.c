#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "anagram.h"

bool entry_init(Entry *e, const char *start, size_t len)
{
    e->word = malloc(len + 1);        /* +1: '\0' için */
    e->key = malloc(len + 1);
    if (e->word == NULL || e->key == NULL) {
        entry_free(e);
        return false;
    }
    memcpy(e->word, start, len);      /* len byte kopyala */
    e->word[len] = '\0';
    make_key(start, len, e->key);
    return true;
}

void entry_free(Entry *e)
{
    free(e->word);                    /* free(NULL) sorun çıkarmaz */
    free(e->key);
}

static int compare_chars(const void *a, const void *b)
{
    return *(const char *)a - *(const char *)b;
}

void make_key(const char *word, size_t len, char *key)
{
    for (size_t i = 0; i < len; i++)          /* küçült ve kopyala */
        key[i] = (char)tolower((unsigned char)word[i]);
    key[len] = '\0';                          /* stringi bitir */

    qsort(key, len, sizeof(char), compare_chars);
}
