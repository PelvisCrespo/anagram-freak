# Anagram Freak (anf)

[English](README.md) | **Türkçe**

Bir metindeki anagramları gruplayan, C ile yazılmış bir komut satırı aracı.

## Durum

İlk prototip. Girdi, komut satırından verilen tek bir metindir.

## Özellikler

- Harf veya rakam olmayan her karakteri ayraç sayar
- Varsayılan olarak büyük/küçük harf ayırmaz; `-s` ile ayırır
- Her kelime bir kez listelenir; `-r` kaç kez geçtiğini gösterir
- Anagramı olmayan kelimeleri `no-match` altında listeler
- Her grubun anahtarını (sıralı harflerini) gösterir; gruplar anahtara göre sıralanır
- Sütunları kelimelere göre boyutlar, grupları terminal genişliğine sığdırır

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
./build/anf [-s] [-r] "kelime1, kelime2, ..."
```

| Seçenek | Açıklama |
|---|---|
| `-s`, `--case-sensitive` | Büyük ve küçük harfi farklı sayar |
| `-r`, `--show-repeat` | Tekrar sayısını gösterir (`x2`) |

Kısa seçenekler birleştirilebilir (`-sr`).

```text
$ ./build/anf "silent, listen, karma, marak, kar"
no-match    group 1     group 2
            (aakmr)     (eilnst)
----------  ----------  ----------
kar         karma       silent
            marak       listen
```

```text
$ ./build/anf -r "Mira, MIRA, rami, nar, nar"
no-match     group 1
             (aimr)
-----------  ------------
nar    x2    mira    x2
             rami
```

## Sınırlamalar

- Yalnızca ASCII. Türkçe `ç ğ ı ö ş ü` dahil diğer harfler ayraç gibi davranır.
- Dosyadan okuma henüz yok.
- Terminalden geniş bir sütun tablo düzenini bozar.
- Çıktı yönlendirilse de renk kodları yazılır.

## Make hedefleri

| Komut | Açıklama |
|---|---|
| `make` | `build/anf` dosyasını derler |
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
