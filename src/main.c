#include <stdio.h>

#include "anagram.h"
#include "args.h"
#include "output.h"
#include "tokenize.h"

int main(int argc, char *argv[])
{
    Options opts;

    if (!parse_args(argc, argv, &opts)) {
        fprintf(stderr,
            "kullanim: %s [-s, --case-sensitive] "
            "[-r, --show-repeat] [-f, --file FILE] \"words...\"\n",
            argv[0]);

        return 1;
    }

    WordList list;
    wordlist_init(&list);

    if (!start_tokenize(&opts, &list)) {
        wordlist_free(&list);
        return 1;
    }

    wordlist_sort(&list);

    print_groups(&list, opts.show_repeat);

    wordlist_free(&list);

    return 0;
}
