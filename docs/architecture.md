# Architecture

**English** | [Türkçe](architecture.tr.md)

## Data flow

```text
argv[1] -> tokenize -> anagram (add, sort) -> output -> stdout
                 main drives the steps
```

## Modules

| Module | Responsibility | Main functions |
|---|---|---|
| `main.c` | Checks arguments, runs the steps, reports errors | `main` |
| `tokenize.c` | Finds the next word in a string without copying it | `next_token` |
| `anagram.c` | Stores unique words, builds keys, sorts, finds group bounds | `wordlist_init`, `wordlist_add`, `wordlist_sort`, `wordlist_group_end`, `wordlist_free` |
| `output.c` | Prints the table | `print_groups` |

## Data structures

- `Token`: start pointer and length of a word inside the input
- `Entry`: `word` (lowercase), `key` (sorted letters), `order` (insertion order), `count` (occurrences)
- `WordList`: growable array of `Entry` (`items`, `count`, `capacity`)

## How it works

1. A word is a run of ASCII letters and digits.
2. `wordlist_add` increases `count` if the word already exists (linear search). Otherwise it adds a new entry. Capacity starts at 8 and doubles.
3. The list is sorted by key, then by insertion order.
4. Neighbouring entries with the same key form a group. A group with one unique word is `no-match`.

## Memory ownership

`WordList` owns the array and every `word` and `key`. `wordlist_free` releases them. `Token` owns nothing.

## Errors

`wordlist_add` returns `false` if allocation fails. `main` prints the message, frees the list and exits with 1.

## Planned, not implemented

Option parsing, file input, JSON input, UTF-8 support. A hash table could replace the linear search for large inputs.
