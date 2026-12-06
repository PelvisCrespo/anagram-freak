# Anagram Freak (anf)

**English** | [Türkçe](README.tr.md)

A command-line tool written in C that groups the anagrams in a piece of text or a text file.

## Status

Version 1.0, early prototype.

## Features

- Reads words from a command-line string or from a `.txt` file
- Splits words on any character that is not a letter or a digit
- Case-insensitive by default; `-s` makes it case-sensitive
- Each word is listed once; `-r` shows how many times it occurred
- Lists words without an anagram under `no-match`
- Shows each group's key (its letters, sorted); groups are ordered by key
- Sizes each column to its words and fits groups to the terminal width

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
./build/anf [OPTIONS] "word1, word2, ..."
./build/anf [OPTIONS] -f FILE
```

| Option | Description |
|---|---|
| `-s`, `--case-sensitive` | Treat upper and lower case as different letters |
| `-r`, `--show-repeat` | Show repeat counts (`x2`) |
| `-f`, `--file FILE` | Read words from a file (`.txt` is added if missing) |
| `-h`, `--help` | Show help |
| `-v`, `--version` | Show version |

Short options can be combined (`-sr`, `-rf words.txt`).

```text
$ ./build/anf "silent, listen, karma, marak, kar"
no-match    group 1     group 2
            (aakmr)     (eilnst)
----------  ----------  ----------
kar         karma       silent
            marak       listen
```

```text
$ ./build/anf -rf words.txt
no-match      group 1      group 2
              (akr)        (eilnst)
------------  -----------  --------------
mira          kar    x2    listen
              rak          silent
```

## Limitations

- ASCII only. Other letters, including Turkish `ç ğ ı ö ş ü`, act as separators.
- With `-f`, only files ending in `.txt` can be read; `-f notes` opens `notes.txt`.
- The whole file is read into memory.
- A column wider than the terminal breaks the layout.
- Color codes are written even when the output is redirected.

## Make targets

| Command | Description |
|---|---|
| `make` | Build `build/anf` |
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
