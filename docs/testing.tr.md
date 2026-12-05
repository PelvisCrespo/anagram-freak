# Test

[English](testing.md) | **Türkçe**

## Mevcut durum

Henüz gerçek test yok. `tests/test_main.c` yalnızca bir mesaj basar; diğer test dosyaları boştur ve `make test` sırasında `-Wpedantic` uyarısı verir.

## Plan

- Her modüle bir dosya: `test_tokenize.c`, `test_anagram.c`, `test_output.c`
- `main` yalnızca tek dosyada olur (`test_main.c`), diğerlerini o çağırır
- Durumlar: karışık ayraçlar, boş girdi, karışık büyük/küçük harf, tekrar eden kelimeler, anagramsız girdi, 4'ten fazla grup, uzun kelimeler

## Bellek kontrolü

```sh
make debug
valgrind --leak-check=full ./build/anf "silent, listen, kar, kar"
```
