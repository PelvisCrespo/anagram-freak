# Mimari

[English](architecture.md) | **Türkçe**

## Veri akışı

```text
argv -> args -> tokenize -> anagram (ekle, sırala) -> output -> stdout
                 adımları main yönetir
```

## Modüller

| Modül | Sorumluluk | Ana fonksiyonlar |
|---|---|---|
| `main.c` | Adımları çalıştırır, hataları bildirir | `main` |
| `args.c` | Seçenekleri `getopt_long` ile okur | `parse_args` |
| `tokenize.c` | Sıradaki kelimeyi kopyalamadan bulur | `next_token` |
| `anagram.c` | Benzersiz kelimeleri saklar, anahtar üretir, sıralar, grup sınırını bulur | `wordlist_add`, `wordlist_sort`, `wordlist_group_end`, `wordlist_free` |
| `output.c` | Sütun genişliklerini hesaplar, tabloyu basar | `print_groups` |

## Veri yapıları

- `Options`: `case_sensitive`, `show_repeat`, `input`
- `Token`: kelimenin girdi içindeki başlangıcı ve uzunluğu
- `Entry`: `word`, `key` (sıralı harfler), `order`, `count`
- `WordList`: büyüyen `Entry` dizisi

## Çalışma mantığı

1. Kelime, art arda gelen ASCII harf ve rakamlardır.
2. `-s` verilmediyse kelimeler ve anahtarlar küçültülür.
3. Tekrar eden kelime yalnızca `count` değerini artırır (baştan sona arama).
4. Liste önce anahtara, sonra giriş sırasına göre sıralanır. Aynı anahtarlı komşular bir gruptur.
5. Her sütun kendi kelimeleri kadar geniştir. Gruplar terminale sığdığı sürece satıra eklenir (bilinmiyorsa 80 sütun), satır başına en fazla 16.

## Bellek sahipliği

Dizinin, her `word` ve `key` alanının sahibi `WordList`'tir. `wordlist_free` serbest bırakır.

## Hatalar

Modüller `false` döner; `main` mesajı basar ve 1 ile çıkar.

## Planlanan

- `.txt` dosyasından okuma
- Yeni seçenekler (flag)
