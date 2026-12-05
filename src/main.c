#include <stdio.h>
#include "anagram.h"
#include "tokenize.h"
#include "output.h"
#include "args.h"

int main(int argc, char *argv[])
{
    Options opts;
    if (!parse_args(argc, argv, &opts)) {
        fprintf(stderr, "kullanim: %s [-s, --case-sensitive] [-r, --dont-show-repeat] \"words...\"\n", argv[0]);
        return 1;
    }


    const char *cursor = opts.input;     /* metinde neredeyiz */
    Token token;                      /* bulunan kelimenin yeri */
    WordList list;                    /* sakladığımız kelimeler */
    wordlist_init(&list);             /* boş liste */

    while (next_token(&cursor, &token)) {
        if (!wordlist_add(&list, token.start, token.len, opts.case_sensitive)) {
            fprintf(stderr, "bellek ayrilamadi\n");
            wordlist_free(&list);
            return 1;
        }
    }

    wordlist_sort(&list);

    print_groups(&list, opts.dont_show_repeat);

    wordlist_free(&list);
    return 0;
}
