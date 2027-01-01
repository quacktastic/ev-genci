// Tarayicida dosya yok: kayit dosyasi bellekte durur, sayfa onu localStorage'a yazar (bkz. main_web.c). Derleyiciye -include ile verilir.
#ifndef DOSYA_H
#define DOSYA_H
#include <stdio.h>
FILE*web_fopen(const char*ad,const char*mod); size_t web_fread(void*p,size_t b,size_t n,FILE*f); size_t web_fwrite(const void*p,size_t b,size_t n,FILE*f); int web_fclose(FILE*f); int web_fseek(FILE*f,long k,int nereden);
#define fopen web_fopen
#define fread web_fread
#define fwrite web_fwrite
#define fclose web_fclose
#define fseek web_fseek
#endif
