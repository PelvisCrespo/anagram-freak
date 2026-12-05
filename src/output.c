#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "output.h"

#define PER_ROW 16
#define COLOR_YELLOW "\033[33m"
#define COLOR_RESET  "\033[0m"


static int terminal_width(void)
{
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0)
        return ws.ws_col;
    return 80;
}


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


static size_t single_column_width(const WordList *list, bool show_repeat){
    
    size_t width = 10;

    for(size_t i = find_group(list, 0, true); i< list->count; i=find_group(list, i + 1, true)){
        size_t len = !show_repeat 
            ? strlen(list->items[i].word) + 0
            : strlen(list->items[i].word) + 8;   /* +2: parantez */
        if (len > width)
            width = len;
    }
    return (int)width;
}


static int column_width(const WordList *list, bool show_repeat, size_t start, size_t end)
{
    size_t width = 10;
    for (size_t i = start; i < end; i++) {
        size_t len = !show_repeat 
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

static void print_word(const Entry *e, int width, bool show_repeat){
    if (e->count <= 1 || !show_repeat) {                 /* tekrar yok veya show_repeat flagi var: düz bas */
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
                        size_t first_number, bool show_repeat)
{
    size_t next[PER_ROW];
    size_t end[PER_ROW];
    size_t widths[PER_ROW];
    size_t single_width = single_column_width(list, show_repeat);
    size_t single = show_single ? find_group(list, 0, true) : list->count;
    char text[32];

    /* 1. satır: başlıklar */
    if (show_single)
        print_cell("no-match", single_width);
    for (size_t c = 0; c < n; c++) {
        snprintf(text, sizeof text, "group %zu", first_number + c);
        next[c] = starts[c];
        end[c] = wordlist_group_end(list, starts[c]);
        widths[c] = column_width(list, show_repeat, next[c], end[c]);
        print_cell(text, widths[c]);
    }
    printf("\n");

    /* 2. satır: anahtarlar */
    if (n > 0) {
        if (show_single)
            print_cell("", single_width);
        for (size_t c = 0; c < n; c++) {
            int used = printf("(%s)", list->items[starts[c]].key);
            printf("%*s", (int)widths[c] + 2 - used, "");   /* boşlukla tamamla */
        }
        printf("\n");
    }

    /* 3. satır: çizgiler */
    if (show_single)
        print_dashes(single_width);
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
                print_word(&list->items[single], single_width, show_repeat);
                single = find_group(list, single + 1, true);
            }else{
                print_cell("", single_width);
            }

        }
        for (size_t c = 0; c < n; c++){
           if(next[c] < end[c]){
                print_word(&list->items[next[c]++], widths[c], show_repeat);
           }else {
                print_cell("", widths[c]);
           }
        }

        printf("\n");
    }
    printf("\n");
}

void print_groups(const WordList *list, bool show_repeat)
{
    int terminal_w = terminal_width();

    bool show_single = find_group(list, 0, true) < list->count;
    size_t i = find_group(list, 0, false);
    size_t number = 1;

    

    while (show_single || i < list->count) {
        size_t starts[PER_ROW];
        size_t n = 0;
        
        int used = show_single ? single_column_width(list, show_repeat) + 2 : 0;

        while (n < PER_ROW && i < list->count) {
            size_t end = wordlist_group_end(list, i);
            int w = column_width(list, show_repeat, i, end);

            if(n > 0 && (used + w + 2) > terminal_w) break;

            used += w + 2;
            starts[n++] = i;
            i = find_group(list, wordlist_group_end(list, i), false);

        }
        print_block(list, show_single, starts, n, number, show_repeat);
        number += n;
        show_single = false;      /* no-match sadece ilk blokta */
    }
}
