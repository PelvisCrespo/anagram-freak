# CLI

[English](cli.md) | **Türkçe**

## Kullanım

```sh
af GIRDI
```

`GIRDI`, kelimeleri içeren tek bir argümandır. Harf veya rakam olmayan her ASCII karakter ayraçtır.

## Seçenekler

Henüz yok. `--help` gibi argümanlar girdi metni sayılır.

## Çıktı

- `no-match`: girdide anagramı olmayan kelimeler (yalnızca ilk blokta)
- `group N`: anahtarıyla birlikte anagram grupları, blok başına en fazla 4
- `| xN`: tekrar sayısı, 1'den büyükse gösterilir
- Kelime içermeyen girdi hiçbir şey basmaz

## Hatalar

| Durum | Mesaj (stderr) |
|---|---|
| Argüman sayısı yanlış | `kullanim: af "kelime1, kelime2, ..."` |
| Bellek yetersiz | `bellek ayrilamadi` |

Kullanım satırındaki program adı, programı çalıştırdığınız addır.

## Çıkış kodları

| Kod | Anlamı |
|---|---|
| 0 | Başarılı |
| 1 | Hatalı kullanım veya bellek yetersiz |
