#define ANF_VERSION "1.0"

#include <getopt.h>
#include <stddef.h>
#include "args.h"
#include <stdlib.h>
#include <stdio.h>



static void show_help(void){
    printf(
        "Anagram Freak (anf)\n"
        "Find and group anagrams.\n"
        "\n"
        "USAGE:\n"
        "    anf [OPTIONS] \"WORDS\"\n"
        "    anf [OPTIONS] -f FILE\n"
        "\n"
        "OPTIONS:\n"
        "    -s, --case-sensitive    Enable case-sensitive matching\n"
        "    -r, --show-repeat       Show word repetition count\n"
        "    -f, --file FILE         Read input from a file\n"
        "    -h, --help              Display this help message\n"
        "    -v, --version           Display version information\n"
        "\n"
        "EXAMPLES:\n"
        "    anf \"listen silent enlist\"\n"
        "    anf -sr \"listen silent enlist\"\n"
        "    anf -f words.txt\n"
        "    anf -f words\n"
    );
}

bool parse_args(int argc, char *argv[], Options *opts)
{
    static const struct option long_options[] = {
        { "case-sensitive", no_argument, NULL, 's' },
        { "show-repeat", no_argument, NULL, 'r'  },
        { "file", required_argument, NULL, 'f' },
        { "help", no_argument, NULL, 'h' },
        { "version", no_argument, NULL, 'v' },
        { NULL, 0, NULL, 0 }                 /* listenin sonu */
    };
    opts->case_sensitive = false;            /* varsayılan */
    opts->show_repeat = false;
    opts->input_file = false;
    opts->input = NULL;

    int c;
    while ((c = getopt_long(argc, argv, "srf:hv", long_options, NULL)) != -1) {
        switch (c) {
        case 'h': show_help(); exit(0);
        case 'v': printf("Anagram Freak ( anf ) %s\n", ANF_VERSION); exit(0);
        case 's': opts->case_sensitive = true; break;
        case 'r': opts->show_repeat = true; break;
        case 'f': opts->input_file = true; opts->input = optarg; break;
        default:  return false;              /* bilinmeyen flag */
        }
    }
    if(opts->input_file){
        if(optind != argc)
            return false;
    } else{

    if (argc - optind != 1)                  /* tek metin kalmalı */
        return false;
    opts->input = argv[optind];
    }
    return true;
    
}
