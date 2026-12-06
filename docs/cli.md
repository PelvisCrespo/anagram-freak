# CLI

**English** | [Türkçe](cli.tr.md)

## Invocation

```sh
anf [OPTIONS] "WORDS"
anf [OPTIONS] -f FILE
```

Without `-f`, exactly one argument with the words is required. With `-f`, no other argument is allowed.

## Options

| Option | Short | Description |
|---|---|---|
| `--case-sensitive` | `-s` | Treat upper and lower case as different letters |
| `--show-repeat` | `-r` | Show repeat counts |
| `--file FILE` | `-f` | Read words from a file |
| `--help` | `-h` | Show help and exit |
| `--version` | `-v` | Show version and exit |

Short options can be combined: `-sr`, `-rf words.txt` (an option that takes a value goes last).

## Files

`-f words` and `-f words.txt` both open `words.txt`. Names ending in anything else get `.txt` appended. The file is read completely into memory. An empty file prints nothing.

## Output

- `no-match`: words with no anagram (first block only)
- `group N`: anagram groups with their key
- `xN`: shown with `-r` when a word occurs more than once
- Input with no words prints nothing

## Errors

Wrong arguments or an unknown option print to stderr:

```text
kullanim: anf [-s, --case-sensitive] [-r, --show-repeat] [-f, --file FILE] "words..."
```

A missing file prints the system message, for example `nope.txt: No such file or directory`. Out of memory prints `Bellek ayrilamadi`.

## Exit codes

| Code | Meaning |
|---|---|
| 0 | Success, `--help`, `--version` |
| 1 | Wrong usage, unreadable file or out of memory |
