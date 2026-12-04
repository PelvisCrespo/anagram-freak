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

    while (next_token(&cursor, &token)){
	    char key[256];                 /* geçici 256 kutu */
	    if (token.len >= sizeof key) {
           	 fprintf(stderr, "kelime cok uzun\n");
            	return 1;
        	}
	    make_key(token.start, token.len, key);
	    printf("%.*s -> %s\n", (int)token.len, token.start, key);
    }

    return 0;
}
