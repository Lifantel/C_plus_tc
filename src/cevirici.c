#include "cevirici.h"
#include "degisken.h"
#include "komut.h"
#include "util.h"
#include <stdio.h>
#include <string.h>

int cevir_dosya(const char *kaynak, const char *c_dosyasi) {
    FILE *g = fopen(kaynak, "r");
    if (!g) { perror("Kaynak acilamadi"); return 1; }
    FILE *o = fopen(c_dosyasi, "w");
    if (!o) { perror("C dosyasi yazilamadi"); fclose(g); return 1; }

    degisken_sifirla();
    fputs("#include \"turkce.h\"\n", o);

    Baglam b = { o, 0 };
    char satir[1024];
    int main_acik = 0, hata = 0;

    while (fgets(satir, sizeof(satir), g)) {
        b.satir++;
        satir[strcspn(satir, "\r\n")] = '\0';
        char *t = kirp(satir);

        if (strncmp(t, "#include", 8) == 0) {
            if (main_acik) { hata_bildir(b.satir, "#include en ustte olmali"); hata = 1; }
            else fprintf(o, "%s\n", t);
            continue;
        }

        yorum_kes(t);
        t = kirp(t);
        if (!*t) continue;

        if (!main_acik) { fputs("\nint main(void) {\n", o); main_acik = 1; }
        if (komut_isle(&b, t)) hata = 1;
    }

    if (!main_acik) fputs("\nint main(void) {\n", o);
    fputs("    return 0;\n}\n", o);
    fclose(g);
    fclose(o);
    return hata;
}
