#include <stdio.h>
#include "tokenize.h"
#include "anagram.h"

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "kullanim: %s \"kelime1, kelime2, ...\"\n", argv[0]);
        return 1;
    }
    
    
    const char *cursor = argv[1];     /* parmak metnin başında */
    Token token;

    Entry entries[100];               /* şimdilik sabit sınır */
    size_t count = 0;

    while (count < 100 && next_token(&cursor, &token)) {
        if (!entry_init(&entries[count], token.start, token.len)) {
            fprintf(stderr, "bellek ayrilamadi\n");
            break;                    /* alttaki free yine çalışır */
        }
        count++;
    }

    for (size_t i = 0; i < count; i++)
        printf("%s -> %s\n", entries[i].word, entries[i].key);

    for (size_t i = 0; i < count; i++)
        entry_free(&entries[i]);
    

    return 0;
}
