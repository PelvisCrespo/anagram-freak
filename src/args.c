#include <getopt.h>
#include <stddef.h>
#include "args.h"

bool parse_args(int argc, char *argv[], Options *opts)
{
    static const struct option long_options[] = {
        { "case-sensitive", no_argument, NULL, 's' },
        { "dont-show-repeat", no_argument, NULL, 'r'  },
        { NULL, 0, NULL, 0 }                 /* listenin sonu */
    };
    opts->case_sensitive = false;            /* varsayılan */
    opts->dont_show_repeat = false;
    opts->input = NULL;

    int c;
    while ((c = getopt_long(argc, argv, "sr", long_options, NULL)) != -1) {
        switch (c) {
        case 's': opts->case_sensitive = true; break;
        case 'r': opts->dont_show_repeat = true; break;
        default:  return false;              /* bilinmeyen flag */
        }
    }
    if (argc - optind != 1)                  /* tek metin kalmalı */
        return false;
    opts->input = argv[optind];
    return true;
}
