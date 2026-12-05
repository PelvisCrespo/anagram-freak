#include <stdio.h>
#include <string.h>
#include "output.h"

#define PER_ROW 4
#define COLOR_YELLOW "\033[33m"
#define COLOR_RESET  "\033[0m"


/* i'den başlayarak tek kelimelik (single) veya çok kelimelik grubu bulur */
static size_t find_group(const WordList *list, size_t i, bool single)
{
    while (i < list->count) {
        size_t end = wordlist_group_end(list, i);
        if ((end - i == 1) == single)
            return i;
        i = end;
    }
    return list->count;      /* bulunamadı */
}

static int column_width(const WordList *list, bool dont_show_repeat, size_t start, size_t end)
{
    size_t width = 10;
    for (size_t i = start; i < end; i++) {
        size_t len = dont_show_repeat 
            ? strlen(list->items[i].word) + 2
            : strlen(list->items[i].word) + 8;   /* +2: parantez */
        if (len > width)
            width = len;
    }
    return (int)width;
}

static void print_cell(const char *text, int width)
{
    printf("%-*s  ", width, text);
}

static void print_word(const Entry *e, int width, bool dont_show_repeat){
    if (e->count <= 1 || dont_show_repeat) {                 /* tekrar yok veya dont_show_repeat flagi var: düz bas */
        print_cell(e->word, width);
        return;
    }

    char suffix[32];
    int suffix_len = snprintf(suffix, sizeof suffix, "  x%-3zu",
                              (size_t)e->count);

    int used = printf("%s", e->word);
    printf("%*s", width - used - suffix_len, "");       /* ara boşluk */
    printf(COLOR_YELLOW "%s" COLOR_RESET "  ", suffix); /* ek + sütun arası */
}

static void print_dashes(int width)
{
    for (int i = 0; i < width; i++)
        putchar('-');
    printf("  ");
}

static void print_block(const WordList *list, bool show_single,
                        const size_t *starts, size_t n,
                        size_t first_number, int width, bool dont_show_repeat)
{
    size_t next[PER_ROW];
    size_t end[PER_ROW];
    size_t widths[PER_ROW];
    size_t single = show_single ? find_group(list, 0, true) : list->count;
    char text[32];

    /* 1. satır: başlıklar */
    if (show_single)
        print_cell("no-match", width);
    for (size_t c = 0; c < n; c++) {
        snprintf(text, sizeof text, "group %zu", first_number + c);
        widths[c] = column_width(list, dont_show_repeat, next[c], end[c]);
        print_cell(text, widths[c]);
        next[c] = starts[c];
        end[c] = wordlist_group_end(list, starts[c]);
    }
    printf("\n");

    /* 2. satır: anahtarlar */
    if (n > 0) {
        if (show_single)
            print_cell("", width);
        for (size_t c = 0; c < n; c++) {
            int used = printf("(%s)", list->items[starts[c]].key);
            printf("%*s", (int)widths[c] + 2 - used, "");   /* boşlukla tamamla */
        }
        printf("\n");
    }

    /* 3. satır: çizgiler */
    if (show_single)
        print_dashes(width);
    for (size_t c = 0; c < n; c++)
        print_dashes(widths[c]);
    printf("\n");

    /* kelimeler, satır satır */
    for (;;) {
        bool more = single < list->count;
        for (size_t c = 0; c < n; c++)
            if (next[c] < end[c])
                more = true;
        if (!more)
            break;

        if (show_single) {
            if (single < list->count) {
                print_word(&list->items[single], width, dont_show_repeat);
                single = find_group(list, single + 1, true);
            }else{
                print_cell("", width);
            }

        }
        for (size_t c = 0; c < n; c++){
           if(next[c] < end[c]){
                print_word(&list->items[next[c]++], widths[c], dont_show_repeat);
           }else {
                print_cell("", widths[c]);
           }
        }

        printf("\n");
    }
    printf("\n");
}

void print_groups(const WordList *list, bool dont_show_repeat)
{
    int width = column_width(list, dont_show_repeat, 0, list->count);
    bool show_single = find_group(list, 0, true) < list->count;
    size_t i = find_group(list, 0, false);
    size_t number = 1;

    while (show_single || i < list->count) {
        size_t starts[PER_ROW];
        size_t n = 0;

        while (n < PER_ROW && i < list->count) {
            starts[n++] = i;
            i = find_group(list, wordlist_group_end(list, i), false);
        }
        print_block(list, show_single, starts, n, number, width, dont_show_repeat);
        number += n;
        show_single = false;      /* no-match sadece ilk blokta */
    }
}
