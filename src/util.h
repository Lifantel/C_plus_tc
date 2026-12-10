#ifndef UTIL_H
#define UTIL_H

char *kirp(char *s);              /* bastaki/sondaki bosluklari siler (yerinde) */
void  yorum_kes(char *s);         /* tirnak disindaki '#' den sonrasini siler */
void  hata_bildir(int satir, const char *fmt, ...);

#endif
