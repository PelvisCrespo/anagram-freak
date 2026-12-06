#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tokenize.h"


static bool is_word_char(char c)
{
    return isalnum((unsigned char)c);
}


/* Mevcut tokenizer */
bool next_token(const char **cursor, Token *token)
{
    const char *p = *cursor;

    while (*p != '\0' && !is_word_char(*p))
        p++;

    if (*p == '\0') {
        *cursor = p;
        return false;
    }

    token->start = p;

    while (*p != '\0' && is_word_char(*p))
        p++;

    token->len = (size_t)(p - token->start);
    *cursor = p;

    return true;
}


/* .txt uzantısını kontrol eder ve gerekirse ekler */
static char *file_path_normalizer(const char *input)
{
    size_t len = strlen(input);

    bool has_txt = len >= 4 &&
                   strcmp(input + len - 4, ".txt") == 0;

    size_t extra = has_txt ? 0 : 4;

    char *path = malloc(len + extra + 1);

    if (path == NULL)
        return NULL;

    memcpy(path, input, len);

    if (has_txt) {
        path[len] = '\0';
    } else {
        memcpy(path + len, ".txt", 5);
    }

    return path;
}


/* Dosyanın tamamını belleğe okur */
static char *read_file(const char *path)
{
    FILE *file = fopen(path, "rb");

    if (file == NULL) {
        perror(path);
        return NULL;
    }

    /* Dosyanın sonuna git */
    if (fseek(file, 0, SEEK_END) != 0) {
        fprintf(stderr, "Dosya sonuna gidilemedi: %s\n", path);
        fclose(file);
        return NULL;
    }

    /* Dosya boyutunu öğren */
    long file_size = ftell(file);

    if (file_size < 0) {
        fprintf(stderr, "Dosya boyutu alinamadi: %s\n", path);
        fclose(file);
        return NULL;
    }

    /* Dosyanın başına dön */
    if (fseek(file, 0, SEEK_SET) != 0) {
        fprintf(stderr, "Dosya basina donulemedi: %s\n", path);
        fclose(file);
        return NULL;
    }

    /* Bellek ayır */
    char *buffer = malloc((size_t)file_size + 1);

    if (buffer == NULL) {
        fprintf(stderr, "Bellek ayrilamadi\n");
        fclose(file);
        return NULL;
    }

    /* Dosyayı oku */
    size_t bytes_read = fread(buffer, 1, (size_t)file_size, file);

    if (bytes_read != (size_t)file_size) {
        fprintf(stderr, "Dosya okunamadi: %s\n", path);
        free(buffer);
        fclose(file);
        return NULL;
    }

    /* C string haline getir */
    buffer[bytes_read] = '\0';

    fclose(file);

    return buffer;
}


/* Ana tokenize fonksiyonu */
bool start_tokenize(const Options *opts, WordList *list)
{
    if (opts == NULL || list == NULL || opts->input == NULL)
        return false;

    char *file_contents = NULL;
    const char *input = opts->input;

    /* File input */
    if (opts->input_file) {

        char *path = file_path_normalizer(opts->input);

        if (path == NULL) {
            fprintf(stderr, "Bellek ayrilamadi\n");
            return false;
        }

        file_contents = read_file(path);

        free(path);

        if (file_contents == NULL)
            return false;

        input = file_contents;
    }

    /* String ve file input burada birleşiyor */

    const char *cursor = input;
    Token token;

    while (next_token(&cursor, &token)) {

        if (!wordlist_add(
                list,
                token.start,
                token.len,
                opts->case_sensitive
            )) {

            fprintf(stderr, "Bellek ayrilamadi\n");

            free(file_contents);
            return false;
        }
    }

    free(file_contents);

    return true;
}
