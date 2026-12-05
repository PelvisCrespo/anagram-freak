# CLI

**English** | [Türkçe](cli.tr.md)

## Invocation

```sh
af INPUT
```

`INPUT` is exactly one argument containing the words. Any non-alphanumeric ASCII character separates words.

## Options

None yet. Arguments such as `--help` are treated as input text.

## Output

- `no-match`: words with no anagram in the input (first block only)
- `group N`: anagram groups with their key, at most 4 per block
- `| xN`: number of occurrences, shown when greater than 1
- Input with no words prints nothing

## Errors

| Situation | Message (stderr) |
|---|---|
| Wrong number of arguments | `kullanim: af "kelime1, kelime2, ..."` |
| Out of memory | `bellek ayrilamadi` |

The program name in the usage line is the one used to run it.

## Exit codes

| Code | Meaning |
|---|---|
| 0 | Success |
| 1 | Wrong usage or out of memory |
