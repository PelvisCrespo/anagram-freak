# Mimari

[English](architecture.md) | **Türkçe**

## Veri akışı

```text
argv -> args -> tokenize (metin veya dosya) -> anagram (ekle, sırala) -> output -> stdout
                    adımları main yönetir
```

## Modüller

| Modül | Sorumluluk | Ana fonksiyonlar |
|---|---|---|
| `main.c` | Adımları çalıştırır, hataları bildirir | `main` |
| `args.c` | Seçenekleri `getopt_long` ile okur, yardım ve sürümü basar | `parse_args` |
| `tokenize.c` | İstenirse dosyayı okur, metni kelimelere böler, listeye ekler | `start_tokenize`, `next_token` |
| `anagram.c` | Benzersiz kelimeleri saklar, anahtar üretir, sıralar, grup sınırını bulur | `wordlist_add`, `wordlist_sort`, `wordlist_group_end`, `wordlist_free` |
| `output.c` | Sütun genişliklerini hesaplar, tabloyu basar | `print_groups` |

## Veri yapıları

- `Options`: `case_sensitive`, `show_repeat`, `input_file`, `input`
- `Token`: kelimenin girdi içindeki başlangıcı ve uzunluğu
- `Entry`: `word`, `key` (sıralı harfler), `order`, `count`
- `WordList`: büyüyen `Entry` dizisi

## Çalışma mantığı

1. `parse_args` `Options`'ı doldurur. `-h` ve `-v` yazdırıp 0 ile çıkar.
2. `start_tokenize` metni argümandan alır ya da dosyanın tamamını okur (`.txt` yoksa eklenir). İkisi de aynı döngüden geçer.
3. Kelime, art arda gelen ASCII harf ve rakamlardır. `-s` verilmediyse kelimeler ve anahtarlar küçültülür.
4. Tekrar eden kelime yalnızca `count` değerini artırır (baştan sona arama).
5. Liste önce anahtara, sonra giriş sırasına göre sıralanır. Aynı anahtarlı komşular bir gruptur.
6. Her sütun kendi kelimeleri kadar geniştir. Gruplar terminale sığdığı sürece satıra eklenir (bilinmiyorsa 80 sütun), satır başına en fazla 16.

## Bellek sahipliği

Dizinin, her `word` ve `key` alanının sahibi `WordList`'tir; `wordlist_free` serbest bırakır. Dosya tamponunun sahibi `start_tokenize`'dır, dönmeden önce serbest bırakır.

## Hatalar

Fonksiyonlar `false` döner; mesajlar stderr'e yazılır ve program 1 ile çıkar.

## Planlanan

- Yeni seçenekler
- JSON girdi
- Büyük girdilerde baştan sona arama yerine hash table
