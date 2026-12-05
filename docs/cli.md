# CLI

**English** | [Türkçe](cli.tr.md)

## Invocation

```sh
anf [OPTIONS] INPUT
```

`INPUT` is exactly one argument containing the words.

## Options

| Option | Short | Description |
|---|---|---|
| `--case-sensitive` | `-s` | Treat upper and lower case as different letters |
| `--show-repeat` | `-r` | Show repeat counts |

## Output

- `no-match`: words with no anagram (first block only)
- `group N`: anagram groups with their key
- `xN`: shown with `-r` when a word occurs more than once
- Input with no words prints nothing

## Errors

Wrong argument count or an unknown option prints to stderr:

```text
kullanim: anf [-s, --case-sensitive] [-r, --show-repeat] "words..."
```

Out of memory prints `bellek ayrilamadi`.

## Exit codes

| Code | Meaning |
|---|---|
| 0 | Success |
| 1 | Wrong usage or out of memory |
