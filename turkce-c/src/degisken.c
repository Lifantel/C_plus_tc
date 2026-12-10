#include "degisken.h"
#include <string.h>

#define MAKS_DEGISKEN 512
#define MAKS_AD 64

static char liste[MAKS_DEGISKEN][MAKS_AD];
static int  adet = 0;

void degisken_sifirla(void) { adet = 0; }

int degisken_tanimli_mi(const char *ad) {
    for (int i = 0; i < adet; i++)
        if (strcmp(liste[i], ad) == 0) return 1;
    return 0;
}

int degisken_ekle(const char *ad) {
    if (degisken_tanimli_mi(ad) || adet >= MAKS_DEGISKEN) return 0;
    strncpy(liste[adet], ad, MAKS_AD - 1);
    liste[adet][MAKS_AD - 1] = '\0';
    adet++;
    return 1;
}
