#include <ctype.h>
#include <stdlib.h>
#include "anagram.h"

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
