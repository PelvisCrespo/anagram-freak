# CLI

[English](cli.md) | **Türkçe**

## Kullanım

```sh
anf [SECENEKLER] GIRDI
```

`GIRDI`, kelimeleri içeren tek bir argümandır.

## Seçenekler

| Seçenek | Kısa | Açıklama |
|---|---|---|
| `--case-sensitive` | `-s` | Büyük ve küçük harfi farklı sayar |
| `--show-repeat` | `-r` | Tekrar sayısını gösterir |

## Çıktı

- `no-match`: anagramı olmayan kelimeler (yalnızca ilk blokta)
- `group N`: anahtarıyla birlikte anagram grupları
- `xN`: `-r` verildiğinde, kelime birden fazla geçtiyse gösterilir
- Kelime içermeyen girdi hiçbir şey basmaz

## Hatalar

Argüman sayısı yanlışsa veya bilinmeyen bir seçenek verilirse stderr'e yazılır:

```text
kullanim: anf [-s, --case-sensitive] [-r, --show-repeat] "words..."
```

Bellek yetmezse `bellek ayrilamadi` yazılır.

## Çıkış kodları

| Kod | Anlamı |
|---|---|
| 0 | Başarılı |
| 1 | Hatalı kullanım veya bellek yetersiz |
