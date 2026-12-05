# Testing

**English** | [Türkçe](testing.tr.md)

## Current state

There are no real tests yet. `tests/test_main.c` only prints a message; the other test files are empty and cause `-Wpedantic` warnings during `make test`.

## Plan

- One file per module: `test_tokenize.c`, `test_anagram.c`, `test_output.c`
- Only one file may define `main` (`test_main.c`); it calls the others
- Cases: mixed separators, empty input, mixed case, repeated words, no anagrams, more than 4 groups, long words

## Memory checks

```sh
make debug
valgrind --leak-check=full ./build/anf "silent, listen, kar, kar"
```
