# Mimari

[English](architecture.md) | **Türkçe**

## Veri akışı

```text
argv[1] -> tokenize -> anagram (ekle, sırala) -> output -> stdout
                 adımları main yönetir
```

## Modüller

| Modül | Sorumluluk | Ana fonksiyonlar |
|---|---|---|
| `main.c` | Argümanı kontrol eder, adımları çalıştırır, hataları bildirir | `main` |
| `tokenize.c` | Metindeki sıradaki kelimeyi kopyalamadan bulur | `next_token` |
| `anagram.c` | Benzersiz kelimeleri saklar, anahtar üretir, sıralar, grup sınırını bulur | `wordlist_init`, `wordlist_add`, `wordlist_sort`, `wordlist_group_end`, `wordlist_free` |
| `output.c` | Tabloyu basar | `print_groups` |

## Veri yapıları

- `Token`: kelimenin girdi içindeki başlangıç adresi ve uzunluğu
- `Entry`: `word` (küçük harf), `key` (sıralı harfler), `order` (giriş sırası), `count` (tekrar sayısı)
- `WordList`: büyüyen `Entry` dizisi (`items`, `count`, `capacity`)

## Çalışma mantığı

1. Kelime, art arda gelen ASCII harf ve rakamlardır.
2. Kelime zaten varsa `wordlist_add` sayacını artırır (baştan sona arama). Yoksa yeni kayıt ekler. Kapasite 8 ile başlar, ikiye katlanır.
3. Liste önce anahtara, sonra giriş sırasına göre sıralanır.
4. Aynı anahtarlı komşu kayıtlar bir grup oluşturur. Tek benzersiz kelimeli grup `no-match` olur.

## Bellek sahipliği

Dizinin, her `word` ve `key` alanının sahibi `WordList`'tir. `wordlist_free` hepsini serbest bırakır. `Token` bellek tutmaz.

## Hatalar

Bellek ayrılamazsa `wordlist_add` `false` döner. `main` mesajı basar, listeyi temizler ve 1 ile çıkar.

## Planlanan, henüz yok

Seçenek okuma, dosyadan girdi, JSON girdi, UTF-8 desteği. Büyük girdilerde baştan sona arama yerine hash table kullanılabilir.
