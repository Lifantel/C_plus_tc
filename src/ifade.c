#include "ifade.h"
#include "degisken.h"
#include "tablo.h"
#include <ctype.h>
#include <string.h>

static int kimlik_basi(char c) { return isalpha((unsigned char)c) || c == '_'; }
static int kimlik_ici(char c)  { return isalnum((unsigned char)c) || c == '_'; }

static int sadece_rakam(const char *s) {
    if (!*s) return 0;
    for (; *s; s++) if (!isdigit((unsigned char)*s)) return 0;
    return 1;
}

void ifade_cevir(const char *s, size_t n, FILE *o) {
    size_t i = 0;
    while (i < n) {
        /* 1e5 gibi sayilarin icindeki harfler kimlik sayilmaz */
        if (kimlik_basi(s[i]) && !(i > 0 && isdigit((unsigned char)s[i - 1]))) {
            size_t b = i;
            while (i < n && kimlik_ici(s[i])) i++;
            char ad[64];
            size_t L = i - b; if (L > 63) L = 63;
            memcpy(ad, s + b, L); ad[L] = '\0';

            const char *c, *kalan;
            if (degisken_tanimli_mi(ad)) {
                fputs(ad, o);
            } else if ((c = sabit_bul(ad)) != NULL) {
                fputs(c, o);
            } else if ((c = fonksiyon_bul(ad)) != NULL) {
                fputs(c, o);                       /* us(2,10) */
            } else if ((c = fonksiyon_onek_bul(ad, &kalan)) != NULL
                       && sadece_rakam(kalan)) {
                size_t sb = b + (size_t)(kalan - ad);   /* sin30, sin30.5 */
                while (i < n && (isdigit((unsigned char)s[i]) || s[i] == '.')) i++;
                fprintf(o, "%s(%.*s)", c, (int)(i - sb), s + sb);
            } else {
                fputs(ad, o);
            }
        } else {
            fputc(s[i++], o);
        }
    }
}
