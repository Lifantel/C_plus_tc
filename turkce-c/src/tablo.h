#ifndef TABLO_H
#define TABLO_H

typedef struct { const char *ad; const char *c; } Esleme;

/* Tam eslesme: "karekok" -> "sqrt". Yoksa NULL. */
const char *fonksiyon_bul(const char *ad);

/* "sin30" gibi yazimlar icin: ad, bir fonksiyon adiyla basliyorsa
 * C karsiligini dondurur, *kalan ise adin geri kalanini (30) gosterir. */
const char *fonksiyon_onek_bul(const char *ad, const char **kalan);

/* "pi" -> "PI". Yoksa NULL. */
const char *sabit_bul(const char *ad);

#endif
