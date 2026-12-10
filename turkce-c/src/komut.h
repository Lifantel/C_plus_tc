#ifndef KOMUT_H
#define KOMUT_H
#include <stdio.h>

typedef struct {
    FILE *cikti;    /* uretilen C dosyasi */
    int   satir;    /* kaynakta su anki satir no (hata mesajlari icin) */
} Baglam;

/* Tek bir kaynak satirini isler. 0: basarili, 1: hata. */
int komut_isle(Baglam *b, char *satir);

#endif
