#include "util.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

char *kirp(char *s) {
    while (isspace((unsigned char)*s)) s++;
    char *e = s + strlen(s);
    while (e > s && isspace((unsigned char)e[-1])) *--e = '\0';
    return s;
}

void yorum_kes(char *s) {
    int tirnak = 0;
    for (char *p = s; *p; p++) {
        if (*p == '\\' && tirnak && p[1]) { p++; continue; }
        if (*p == '"') tirnak = !tirnak;
        else if (*p == '#' && !tirnak) { *p = '\0'; return; }
    }
}

void hata_bildir(int satir, const char *fmt, ...) {
    va_list ap;
    fprintf(stderr, "Satir %d: ", satir);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
}
