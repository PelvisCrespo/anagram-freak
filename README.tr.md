# Anagram Freak (af)

[English](README.md) | **Türkçe**

Bir metindeki anagramları gruplayan, C ile yazılmış bir komut satırı aracı.

## Durum

İlk prototip. Girdi, komut satırından verilen tek bir metindir. Henüz seçenek (flag) yok.

## Özellikler

- Harf veya rakam olmayan her karakteri ayraç sayar
- Büyük/küçük harf ayrımı yapmaz; kelimeler küçük harfle yazılır
- Tekrar eden kelimeleri sayar (`| x2`, sarı renkte)
- Anagramı olmayan kelimeleri `no-match` altında listeler
- Her grubun anahtarını (sıralanmış harflerini) gösterir; gruplar anahtara göre sıralanır
- Yan yana en fazla 4 grup basar

## Gereksinimler

- Linux, GCC, GNU Make

## Derleme

```sh
git clone https://github.com/PelvisCrespo/anagram-freak.git
cd anagram-freak
make
```

## Kullanım

```sh
./build/af "kelime1, kelime2, ..."
```

Shell'in tek argüman olarak vermesi için girdiyi tırnak içine alın.

```text
$ ./build/af "silent, listen, karma, marak, kar"
no-match        group 1         group 2
                (aakmr)         (eilnst)
--------------  --------------  --------------
kar             karma           silent
                marak           listen
```

Tekrar eden kelimeler:

```text
$ ./build/af "Mira, MIRA, rami, nar, nar"
no-match      group 1
              (aimr)
------------  ------------
nar   | x2    mira  | x2
              rami
```

## Sınırlamalar

- Yalnızca ASCII. Türkçe `ç ğ ı ö ş ü` dahil diğer harfler ayraç gibi davranır (`şeker`, `eker` olur).
- Dosyadan okuma ve seçenek yok (`--help` girdi metni sayılır).
- Çıktı dosyaya veya pipe'a yönlendirilse de renk kodları yazılır.

## Make hedefleri

| Komut | Açıklama |
|---|---|
| `make` | `build/af` dosyasını derler |
| `make debug` | `-g -O0` ile baştan derler |
| `make release` | `-O2 -DNDEBUG` ile baştan derler |
| `make test` | Test programını derleyip çalıştırır (henüz gerçek test yok) |
| `make clean` | `build/` klasörünü siler |

## Proje yapısı

- `src/` kaynak kodlar
- `include/` header dosyaları
- `tests/` testler
- `docs/` [mimari](docs/architecture.tr.md), [CLI](docs/cli.tr.md), [test](docs/testing.tr.md)

## Lisans

Henüz belirlenmedi.
