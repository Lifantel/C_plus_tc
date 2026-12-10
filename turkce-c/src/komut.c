/* Dilin komutlari. Yeni komut eklemek icin:
 *   1) bir  static int komut_xxx(Baglam *b, char *arg)  fonksiyonu yaz
 *      (arg: parantez icindeki metin)
 *   2) KOMUTLAR tablosuna {"ad", komut_xxx} satiri ekle. */
#include "komut.h"
#include "degisken.h"
#include "ifade.h"
#include "util.h"
#include <ctype.h>
#include <string.h>

typedef int (*KomutFn)(Baglam *, char *);
typedef struct { const char *ad; KomutFn fn; } Komut;

/* ---------- yazdir ---------- */

static void metin_yaz(FILE *o, const char *s, size_t n) {
    fputc('"', o);
    for (size_t i = 0; i < n; i++) {
        if (s[i] == '"' || s[i] == '\\') fputc('\\', o);
        fputc(s[i], o);
    }
    fputc('"', o);
}

static void parca_yaz(FILE *o, const char *b, size_t n, int *ilk) {
    while (n && isspace((unsigned char)*b)) { b++; n--; }
    while (n && isspace((unsigned char)b[n - 1])) n--;
    if (!n) return;

    if (!*ilk) fputs("    printf(\" \");\n", o);
    *ilk = 0;

    if (*b == '!') {                                   /* hesaplanacak ifade */
        fputs("    printf(\"%g\", (double)(", o);
        ifade_cevir(b + 1, n - 1, o);
        fputs("));\n", o);
    } else {                                           /* duz metin */
        if (n >= 2 && *b == '"' && b[n - 1] == '"') { b++; n -= 2; }
        fputs("    printf(\"%s\", ", o);
        metin_yaz(o, b, n);
        fputs(");\n", o);
    }
}

static int komut_yazdir(Baglam *b, char *arg) {
    const char *basla = arg;
    int derin = 0, tirnak = 0, ilk = 1;
    for (const char *q = arg;; q++) {
        if (*q == '"') tirnak = !tirnak;
        else if (!tirnak) {
            if (*q == '(') derin++;
            else if (*q == ')') derin--;
        }
        if (*q == '\0' || (*q == ',' && !tirnak && derin == 0)) {
            parca_yaz(b->cikti, basla, (size_t)(q - basla), &ilk);
            basla = q + 1;
            if (!*q) break;
        }
    }
    fputs("    printf(\"\\n\");\n", b->cikti);
    return 0;
}

/* ---------- komut tablosu ---------- */

static const Komut KOMUTLAR[] = {
    {"yazdir", komut_yazdir},
    /* yeni komutlar buraya */
};

/* ---------- atama:  x = ifade ---------- */

static int atama(Baglam *b, char *t) {
    char *esit = strchr(t, '=');
    if (!esit || esit[1] == '=') return 1;

    *esit = '\0';
    char *ad = kirp(t), *deger = kirp(esit + 1);

    int gecerli = (isalpha((unsigned char)*ad) || *ad == '_');
    for (char *c = ad; *c && gecerli; c++)
        if (!isalnum((unsigned char)*c) && *c != '_') gecerli = 0;
    if (!gecerli || !*deger) return 1;

    fputs(degisken_ekle(ad) ? "    double " : "    ", b->cikti);
    fprintf(b->cikti, "%s = ", ad);
    ifade_cevir(deger, strlen(deger), b->cikti);
    fputs(";\n", b->cikti);
    return 0;
}

/* ---------- ana dagitici ---------- */

int komut_isle(Baglam *b, char *t) {
    size_t len = strlen(t);
    for (size_t i = 0; i < sizeof(KOMUTLAR) / sizeof(KOMUTLAR[0]); i++) {
        size_t n = strlen(KOMUTLAR[i].ad);
        if (strncmp(t, KOMUTLAR[i].ad, n) != 0) continue;
        const char *p = t + n;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '(' && t[len - 1] == ')') {
            t[len - 1] = '\0';
            return KOMUTLAR[i].fn(b, (char *)p + 1);
        }
    }
    if (atama(b, t) == 0) return 0;

    hata_bildir(b->satir, "anlasilmadi -> %s", t);
    return 1;
}
