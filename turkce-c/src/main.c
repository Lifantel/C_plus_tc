/* tc - Turkce-C cevirici. Kullanim: tc dosya.tc [--sadece-c] */
#include "cevirici.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef INCLUDE_DIR
#define INCLUDE_DIR "include"
#endif

int main(int argc, char **argv) {
    const char *kaynak = NULL;
    int sadece_c = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--sadece-c") == 0) sadece_c = 1;
        else kaynak = argv[i];
    }
    if (!kaynak) {
        fprintf(stderr, "Kullanim: %s dosya.tc [--sadece-c]\n", argv[0]);
        return 1;
    }

    char exe[512], cadi[540];
    snprintf(exe, sizeof(exe), "%s", kaynak);
    char *nokta = strrchr(exe, '.');
    char *bolum = strrchr(exe, '/');
    if (nokta && (!bolum || nokta > bolum)) *nokta = '\0';
    snprintf(cadi, sizeof(cadi), "%s.c", exe);

    if (cevir_dosya(kaynak, cadi) != 0) return 1;
    if (sadece_c) { printf("Uretildi: %s\n", cadi); return 0; }

    char komut[1400];
    snprintf(komut, sizeof(komut), "gcc -I\"%s\" \"%s\" -o \"%s\" -lm", INCLUDE_DIR, cadi, exe);
    if (system(komut) != 0) { fprintf(stderr, "Derleme basarisiz.\n"); return 1; }
    printf("Derlendi: %s\n", exe);
    return 0;
}
