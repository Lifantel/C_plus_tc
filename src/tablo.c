/* Dilin sozlugu. Yeni fonksiyon/sabit eklemek icin sadece bu tabloya satir ekle. */
#include "tablo.h"
#include <string.h>

static const Esleme FONKSIYONLAR[] = {
    /* trigonometri (derece) - turkce.h icinde tanimli */
    {"sin", "tc_sin"}, {"cos", "tc_cos"}, {"tan", "tc_tan"},
    /* math.h */
    {"karekok", "sqrt"}, {"us", "pow"},    {"mutlak", "fabs"},
    {"tavan",   "ceil"}, {"taban", "floor"}, {"yuvarla", "round"},
    {"log",     "log10"}, {"ln",   "log"},
};

static const Esleme SABITLER[] = {
    {"pi", "PI"},
};

#define SAYI(t) (sizeof(t) / sizeof((t)[0]))

const char *fonksiyon_bul(const char *ad) {
    for (size_t i = 0; i < SAYI(FONKSIYONLAR); i++)
        if (strcmp(FONKSIYONLAR[i].ad, ad) == 0) return FONKSIYONLAR[i].c;
    return NULL;
}

const char *fonksiyon_onek_bul(const char *ad, const char **kalan) {
    for (size_t i = 0; i < SAYI(FONKSIYONLAR); i++) {
        size_t n = strlen(FONKSIYONLAR[i].ad);
        if (strncmp(ad, FONKSIYONLAR[i].ad, n) == 0) {
            *kalan = ad + n;
            return FONKSIYONLAR[i].c;
        }
    }
    return NULL;
}

const char *sabit_bul(const char *ad) {
    for (size_t i = 0; i < SAYI(SABITLER); i++)
        if (strcmp(SABITLER[i].ad, ad) == 0) return SABITLER[i].c;
    return NULL;
}
