# Turkce-C (tc)

Suslu parantez ve noktali virgul olmadan yazilan, C'ye ceviren kucuk dil.

## Kullanim
    make                       # bin/tc uretir
    bin/tc ornekler/merhaba.tc # .c uretir, gcc ile derler
    ornekler/merhaba           # calistir
    bin/tc dosya.tc --sadece-c # sadece C kodunu uret
    make test                  # testleri calistir

## Dil kurallari
- `yazdir(merhaba)`      tirnaksiz yazi oldugu gibi basilir
- `yazdir(!sin30)`       `!` : hesaplanacak ifade (sin30 = sin(30), derece)
- `yazdir("a, b")`       virgullu yazi tirnaga alinir
- `x = 5`                ilk kullanimda degisken kendiliginden tanimlanir
- `# ...`                yorum

## Dosya yapisi
    include/turkce.h   Uretilen C kodunun kullandigi kutuphane (tc_sin gibi)
    src/tablo.c        SOZLUK: Turkce ad -> C fonksiyonu / sabit
    src/komut.c        KOMUTLAR: yazdir, atama ... (yeni komutlar burada)
    src/ifade.c        ifade cevirisi (sin30 -> tc_sin(30))
    src/degisken.c     tanimli degisken listesi
    src/cevirici.c     dosyayi satir satir okuyup C dosyasi yazar
    src/main.c         komut satiri + gcc cagrisi
    src/util.c         kirp, yorum_kes, hata mesaji
    ornekler/          ornek programlar
    testler/           ad.tc + ad.beklenen cifti = bir test

## Gelistirme rehberi
**Yeni math fonksiyonu** (or. `kosinus` -> `cos` ya da `asin`)
  1. src/tablo.c -> FONKSIYONLAR'a `{"asin", "asin"}` ekle
  (derece/radyan donusumu gerekiyorsa once include/turkce.h'ye `tc_asin` yaz.)

**Yeni sabit**: src/tablo.c -> SABITLER'e satir ekle.

**Yeni komut** (or. `oku(x)`):
  1. src/komut.c'de `static int komut_oku(Baglam *b, char *arg)` yaz
     (arg = parantez ici metin; b->cikti'ya C kodu yaz)
  2. KOMUTLAR tablosuna `{"oku", komut_oku}` ekle.

**Blok yapilari** (`eger`, `dongu`, girinti -> { }): src/cevirici.c'deki
satir dongusune girinti takibi eklenir; komutlar yine komut.c'de kalir.

**Yeni test**: testler/ altina `ad.tc` ve `ad.beklenen` koy, `make test`.
