# Anagram Freak (af)

**English** | [Türkçe](README.tr.md)

A command-line tool written in C that groups the anagrams in a piece of text.

## Status

Early prototype. Input is a single command-line string. There are no options yet.

## Features

- Splits words on any character that is not a letter or a digit
- Case-insensitive; words are printed in lowercase
- Counts repeated words (`| x2`, shown in yellow)
- Lists words without an anagram under `no-match`
- Shows each group's key (its letters, sorted); groups are ordered by key
- Prints up to 4 groups side by side

## Requirements

- Linux, GCC, GNU Make

## Build

```sh
git clone https://github.com/PelvisCrespo/anagram-freak.git
cd anagram-freak
make
```

## Usage

```sh
./build/af "word1, word2, ..."
```

Quote the input so the shell passes it as one argument.

```text
$ ./build/af "silent, listen, karma, marak, kar"
no-match        group 1         group 2
                (aakmr)         (eilnst)
--------------  --------------  --------------
kar             karma           silent
                marak           listen
```

Repeated words:

```text
$ ./build/af "Mira, MIRA, rami, nar, nar"
no-match      group 1
              (aimr)
------------  ------------
nar   | x2    mira  | x2
              rami
```

## Limitations

- ASCII only. Other letters, including Turkish `ç ğ ı ö ş ü`, act as separators (`şeker` becomes `eker`).
- No file input and no options (`--help` is treated as input text).
- Color codes are written even when the output is redirected to a file or pipe.

## Make targets

| Command | Description |
|---|---|
| `make` | Build `build/af` |
| `make debug` | Rebuild with `-g -O0` |
| `make release` | Rebuild with `-O2 -DNDEBUG` |
| `make test` | Build and run the test program (no real tests yet) |
| `make clean` | Remove `build/` |

## Project structure

- `src/` implementation
- `include/` headers
- `tests/` tests
- `docs/` [architecture](docs/architecture.md), [CLI](docs/cli.md), [testing](docs/testing.md)

## License

Not specified yet.
