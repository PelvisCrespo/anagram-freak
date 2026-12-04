#include <stdio.h>
#include "anagram.h"
#include "tokenize.h"

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "kullanim: %s \"kelime1, kelime2, ...\"\n", argv[0]);
        return 1;
    }

    const char *cursor = argv[1];     /* metinde neredeyiz */
    Token token;                      /* bulunan kelimenin yeri */
    WordList list;                    /* sakladığımız kelimeler */
    wordlist_init(&list);             /* boş liste */

    while (next_token(&cursor, &token)) {
        if (!wordlist_add(&list, token.start, token.len)) {
            fprintf(stderr, "bellek ayrilamadi\n");
            wordlist_free(&list);
            return 1;
        }
    }

    wordlist_sort(&list);

    size_t start = 0;
    while (start < list.count) {
        size_t end = wordlist_group_end(&list, start);

        printf(end - start > 1 ? "grup:" : "no-match:");
        for (size_t i = start; i < end; i++)
            printf(" %s", list.items[i].word);
        printf("\n");

        start = end;
    }


    wordlist_free(&list);
    return 0;
}
