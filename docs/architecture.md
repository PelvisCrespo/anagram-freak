# Architecture

**English** | [Türkçe](architecture.tr.md)

## Data flow

```text
argv -> args -> tokenize -> anagram (add, sort) -> output -> stdout
                 main drives the steps
```

## Modules

| Module | Responsibility | Main functions |
|---|---|---|
| `main.c` | Runs the steps, reports errors | `main` |
| `args.c` | Parses options with `getopt_long` | `parse_args` |
| `tokenize.c` | Finds the next word without copying it | `next_token` |
| `anagram.c` | Stores unique words, builds keys, sorts, finds group bounds | `wordlist_add`, `wordlist_sort`, `wordlist_group_end`, `wordlist_free` |
| `output.c` | Computes column widths and prints the table | `print_groups` |

## Data structures

- `Options`: `case_sensitive`, `show_repeat`, `input`
- `Token`: start pointer and length of a word inside the input
- `Entry`: `word`, `key` (sorted letters), `order`, `count`
- `WordList`: growable array of `Entry`

## How it works

1. A word is a run of ASCII letters and digits.
2. Unless `-s` is given, words and keys are lowercased.
3. A repeated word only increases `count` (linear search).
4. The list is sorted by key, then by insertion order. Neighbours with the same key form a group.
5. Each column is as wide as its own words. Groups are added to a row while they fit the terminal (80 columns if unknown), at most 16 per row.

## Memory ownership

`WordList` owns the array and every `word` and `key`. `wordlist_free` releases them.

## Errors

Modules return `false`; `main` prints the message and exits with 1.

## Planned

- Reading input from `.txt` files
- New options
