# CLI

[English](cli.md) | **Türkçe**

## Kullanım

```sh
anf [SECENEKLER] "KELIMELER"
anf [SECENEKLER] -f DOSYA
```

`-f` olmadan kelimeleri içeren tek bir argüman gerekir. `-f` ile başka argüman verilemez.

## Seçenekler

| Seçenek | Kısa | Açıklama |
|---|---|---|
| `--case-sensitive` | `-s` | Büyük ve küçük harfi farklı sayar |
| `--show-repeat` | `-r` | Tekrar sayısını gösterir |
| `--file DOSYA` | `-f` | Kelimeleri dosyadan okur |
| `--help` | `-h` | Yardımı gösterir ve çıkar |
| `--version` | `-v` | Sürümü gösterir ve çıkar |

Kısa seçenekler birleştirilebilir: `-sr`, `-rf words.txt` (değer alan seçenek en sona yazılır).

## Dosyalar

`-f words` ve `-f words.txt` ikisi de `words.txt` dosyasını açar. Başka bir uzantıyla biten adlara `.txt` eklenir. Dosyanın tamamı belleğe okunur. Boş dosya hiçbir şey basmaz.

## Çıktı

- `no-match`: anagramı olmayan kelimeler (yalnızca ilk blokta)
- `group N`: anahtarıyla birlikte anagram grupları
- `xN`: `-r` verildiğinde, kelime birden fazla geçtiyse gösterilir
- Kelime içermeyen girdi hiçbir şey basmaz

## Hatalar

Yanlış argüman veya bilinmeyen seçenek stderr'e yazılır:

```text
kullanim: anf [-s, --case-sensitive] [-r, --show-repeat] [-f, --file FILE] "words..."
```

Dosya bulunamazsa sistem mesajı yazılır, örneğin `nope.txt: No such file or directory`. Bellek yetmezse `Bellek ayrilamadi` yazılır.

## Çıkış kodları

| Kod | Anlamı |
|---|---|
| 0 | Başarılı, `--help`, `--version` |
| 1 | Hatalı kullanım, okunamayan dosya veya bellek yetersiz |
