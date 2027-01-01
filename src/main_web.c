// Tarayici surumu: sayfa (web/sayfa.html) bu islevleri cagirir, goruntuyu ve sesi bellekten okur. Oyun kodu Vita ve PC ile aynidir.
#include "core.h"
#include <string.h>
#include <time.h>
#define DISA(ad) __attribute__((export_name(#ad))) ad
uint32_t rnd(void);
static uint8_t kayit[8192]; static size_t kboy,kyer; static int kyeni; static int16_t ses[2048];
// bellekteki tek dosya: kayit
FILE*web_fopen(const char*ad,const char*mod){ if(strcmp(ad,SAVE_PATH))return 0; if(mod[0]=='w')kboy=0; else if(!kboy)return 0; kyer=0; return (FILE*)kayit; }
size_t web_fread(void*p,size_t b,size_t n,FILE*f){ size_t k=b*n; (void)f; if(!b)return 0; if(k>kboy-kyer)k=kboy-kyer; memcpy(p,kayit+kyer,k);kyer+=k; return k/b; }
size_t web_fwrite(const void*p,size_t b,size_t n,FILE*f){ size_t k=b*n; (void)f; if(!b||kyer+k>sizeof kayit)return 0; memcpy(kayit+kyer,p,k);kyer+=k;kboy=kyer;kyeni=1; return n; }
int web_fclose(FILE*f){ (void)f; return 0; }
int web_fseek(FILE*f,long k,int nereden){ (void)f;(void)k;(void)nereden; return -1; }

uint8_t*DISA(kayit_yeri)(void){ return kayit; }
int DISA(kayit_siniri)(void){ return sizeof kayit; }
int DISA(kayit_boyu)(void){ return (int)kboy; }
int DISA(kayit_degisti)(void){ int k=kyeni; kyeni=0; return k; }        // son sorgudan beri yazildi mi
void DISA(basla)(int kayitboyu){ kboy=kayitboyu>0&&kayitboyu<=(int)sizeof kayit?(size_t)kayitboyu:0; for(int n=(int)(time(0)%997);n>0;n--)rnd(); game_init(); }
void DISA(adim)(int held,int lx,int ly,int dokun,int tx,int ty){          // 1/60 saniye ilerlet
    static int onceki,odokun; Input in; memset(&in,0,sizeof in); in.held=held;in.pressed=held&~onceki;in.lx=lx;in.ly=ly;in.touch=dokun;in.tpress=dokun&&!odokun;in.tx=tx;in.ty=ty; onceki=held;odokun=dokun; game_update(&in); }
u32*DISA(ciz)(void){ game_draw(); return fb; }
int16_t*DISA(ses_uret)(int n){ audio_render(ses,n>2048?2048:n); return ses; }
