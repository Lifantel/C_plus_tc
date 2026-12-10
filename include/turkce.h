/* turkce.h - Cevirici ciktisinin kullandigi calisma zamani kutuphanesi.
 * Yeni bir matematik/yardimci fonksiyon gerekiyorsa buraya ekle,
 * sonra src/tablo.c icindeki tabloya adini yaz. */
#ifndef TURKCE_H
#define TURKCE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

/* Trigonometri derece cinsindendir */
static double tc_sin(double d) { return sin(d * PI / 180.0); }
static double tc_cos(double d) { return cos(d * PI / 180.0); }
static double tc_tan(double d) { return tan(d * PI / 180.0); }

#endif
