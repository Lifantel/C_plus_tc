#ifndef IFADE_H
#define IFADE_H
#include <stdio.h>
#include <stddef.h>

/* Dildeki bir ifadeyi C ifadesine cevirip o'ya yazar: sin30 -> tc_sin(30) */
void ifade_cevir(const char *s, size_t n, FILE *o);

#endif
