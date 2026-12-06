# Architecture

**English** | [Türkçe](architecture.tr.md)

## Data flow

```text
argv -> args -> tokenize (string or file) -> anagram (add, sort) -> output -> stdout
                    main drives the steps
```

## Modules

| Module | Responsibility | Main functions |
|---|---|---|
| `main.c` | Runs the steps, reports errors | `main` |
| `args.c` | Parses options with `getopt_long`, prints help and version | `parse_args` |
| `tokenize.c` | Reads the file if requested, splits the text into words, adds them to the list | `start_tokenize`, `next_token` |
| `anagram.c` | Stores unique words, builds keys, sorts, finds group bounds | `wordlist_add`, `wordlist_sort`, `wordlist_group_end`, `wordlist_free` |
| `output.c` | Computes column widths and prints the table | `print_groups` |

## Data structures

- `Options`: `case_sensitive`, `show_repeat`, `input_file`, `input`
- `Token`: start pointer and length of a word inside the input
- `Entry`: `word`, `key` (sorted letters), `order`, `count`
- `WordList`: growable array of `Entry`

## How it works

1. `parse_args` fills `Options`. `-h` and `-v` print and exit with 0.
2. `start_tokenize` takes the text from the argument, or reads the whole file (a `.txt` extension is added if missing). Both go through the same loop.
3. A word is a run of ASCII letters and digits. Unless `-s` is given, words and keys are lowercased.
4. A repeated word only increases `count` (linear search).
5. The list is sorted by key, then by insertion order. Neighbours with the same key form a group.
6. Each column is as wide as its own words. Groups are added to a row while they fit the terminal (80 columns if unknown), at most 16 per row.

## Memory ownership

`WordList` owns the array and every `word` and `key`; `wordlist_free` releases them. `start_tokenize` owns the file buffer and frees it before returning.

## Errors

Functions return `false`; messages go to stderr and the program exits with 1.

## Planned

- More options
- JSON input
- A hash table instead of the linear search for large inputs
