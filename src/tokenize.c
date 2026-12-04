#include <ctype.h>      /* isalnum */
#include "tokenize.h"

static bool is_word_char(char c)
{
    return isalnum((unsigned char)c);
}

bool next_token(const char **cursor, Token *token)
{
    const char *p = *cursor;              /* parmağımız */

    while (*p != '\0' && !is_word_char(*p))
        p++;                              /* ayraçları geç */

    if (*p == '\0') {                     /* metin bitti */
        *cursor = p;
        return false;
    }

    token->start = p;                     /* kelime başı */
    while (*p != '\0' && is_word_char(*p))
        p++;

    token->len = (size_t)(p - token->start);
    *cursor = p;                          /* kaldığın yeri kaydet */
    return true;
}
