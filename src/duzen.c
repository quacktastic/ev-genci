// Ev gencim: oyuncu kendi karakterini burada yapar (isim, yuz, sac, sakal, kiyafet, aksesuar)
#include "game.h"
#include <string.h>
enum { R_AD,R_CILT,R_SAC,R_RENK,R_SAKAL,R_KIY,R_KRENK,R_AKS,R_KARISIK,R_SIFIR,NSATIR };
static int sec,yaz,im;                                     // yaz: isim yaziliyor, im: harf imleci
static const int SINIR[]={0,NCILT,NSACM,NHAIR,NSAKAL,NFIT,NRENK,NAKS};
static int*alan(int r){ int*p[]={0,&sv.cilt,&sv.sacm,&sv.hair,&sv.sakal,&sv.fit,&sv.renk,&sv.aks}; return p[r]; }
static int olur(int r,int v){ return r==R_RENK?hair_ok(v):r==R_KIY?fit_ok(v):r==R_AKS?aks_ok(v):1; }
void duzen_ac(void){ sec=yaz=im=0; }
int duzen_update(int dx,int dy){                           // 1: cik
    if(yaz){
        if(!sv.ad[0])ad_varsayilan();
        int n=0; while(n<NAD&&sv.ad[n])n++;
        if(dy){ int v=sv.ad[im]; if(!v)v=1; v-=dy; if(v<1)v=ad_harf()-1; if(v>=ad_harf())v=1; sv.ad[im]=(unsigned char)v;sfx(SFX_MOVE); }
        if(dx){ int y=im+dx; if(y>=0&&y<NAD&&y<=n&&(y<n||sv.ad[im])){ im=y; if(!sv.ad[im])sv.ad[im]=1; sfx(SFX_MOVE); } }
        if(in.pressed&B_S){ n=0;while(n<NAD&&sv.ad[n])n++; if(n>1){ memmove(sv.ad+im,sv.ad+im+1,(size_t)(NAD-1-im));sv.ad[NAD-1]=0; if(im&&!sv.ad[im])im--; sfx(SFX_THROW); } }
        if(in.pressed&(B_X|B_O)){ n=NAD; while(n>0&&sv.ad[n-1]<=1)sv.ad[--n]=0; yaz=0;im=0;sfx(SFX_OK);save_game(); }      // sondaki bosluklar atilir
        return 0;
    }
    if(dy){ sec=(sec+dy+NSATIR)%NSATIR;sfx(SFX_MOVE); }
    if(in.tpress&&in.tx>200&&in.ty>=36&&in.ty<36+NSATIR*20){ int r=(in.ty-36)/20; if(r!=sec)sec=r; else if(r==R_AD||r>=R_KARISIK)in.pressed|=B_X; else dx=in.tx<330?-1:1; }
    if(sec>R_AD&&sec<R_KARISIK&&(in.pressed&B_X))dx=1;
    if(dx&&sec>R_AD&&sec<R_KARISIK){ int*p=alan(sec),N=SINIR[sec]; do *p=(*p+dx+N)%N; while(!olur(sec,*p)); sfx(SFX_OK); }
    else if(in.pressed&B_X){ sfx(SFX_OK);
        if(sec==R_AD){ yaz=1;im=0; }
        else if(sec==R_KARISIK)for(int r=R_CILT;r<=R_AKS;r++){ int*p=alan(r); do *p=rr(0,SINIR[r]-1); while(!olur(r,*p)); }
        else if(sec==R_SIFIR){ for(int r=R_CILT;r<=R_AKS;r++)*alan(r)=0; memset(sv.ad,0,sizeof sv.ad); } }
    if(in.pressed&B_O){ save_game();return 1; } return 0;
}
void duzen_draw(void){
    static const char*const AD[]={"İSİM","CİLT","SAÇ","SAÇ RENGİ","SAKAL","KIYAFET","KIYAFET RENGİ","AKSESUAR","RASTGELE YAP","İLK HALİNE DÖN"};
    static const char*const CI[]={"BUĞDAY","AÇIK","ESMER","KOYU","ÇOK KOYU"},*const SA[]={"DALGALI","KISA","UZUN","KEL","TOPUZ"},*const SR[]={"SİYAH","MAVİ","PEMBE","YEŞİL","SARI","KARAMEL","KUMRAL","KIZIL","KIR"},
        *const SK[]={"DOLGUN","KİRLİ","BIYIK","SİNEKKAYDI","DEDE"},*const KR[]={"HAZIR","KIRMIZI","MAVİ","YEŞİL","MOR","TURUNCU","BEYAZ"};
    const char*const DEG[]={genc_ad(),CI[sv.cilt],SA[sv.sacm],SR[sv.hair],SK[sv.sakal],KIY_AD[sv.fit],KR[sv.renk],AKS_AD[sv.aks],"",""};
    grad(0,H,RGB(38,24,72),RGB(16,12,34)); text_c(240,10,"EV GENCİM",C_KICK,2);
    rect(12,34,172,166,RGB(28,24,46));frame(12,34,172,166,RGB(80,70,110)); clip(13,35,170,164); rect(13,35,170,164,RGB(58,70,104)); static const int M[]={FC_CALM,FC_HAPPY,FC_KIZGIN,FC_RUN}; genc_buyuk(98,112,4,M[T/110%4],0); clip_off();
    person(64,248,1,1,P_WALK,T,genc());person(132,248,1,-1,P_EAT,T,genc()); text_c(98,206,genc_ad(),C_WHITE,1);
    for(int r=0;r<NSATIR;r++){ int Y=36+r*20,on=r==sec; rect(200,Y,268,18,on?RGB(64,54,110):RGB(30,26,48)); if(on)rect(200,Y,2,18,C_KICK);
        text(210,Y+6,AD[r],on?C_WHITE:C_DIM,1);
        if(r==R_AD&&yaz){ char h[8]; for(int i=0;i<NAD;i++){ int X=330+i*13; if(i==im){rect(X-3,Y+1,12,16,C_KICK);} ad_harfi(sv.ad[i],h); if(*h)text(X,Y+6,h,i==im?C_WHITE:C_YEL,1); else rect(X,Y+13,5,1,C_DIM); } }
        else if(r<R_KARISIK)text_c(394,Y+6,DEG[r],C_YEL,1);
        if(on&&r>R_AD&&r<R_KARISIK){ text(322,Y+6,"<",C_KICK,1);text_r(464,Y+6,">",C_KICK,1); } }
    const char*k=sec==R_RENK?(sv.bestdist<500?"500 M SÜR: MAVİ SAÇ":sv.escapes<1?"HESAPTAN KAÇ: PEMBE SAÇ":sv.bestdist<1500?"1500 M SÜR: YEŞİL SAÇ":!hair_ok(4)?"SARAY SOFRASI'NDAN KAÇ: SARI SAÇ":""):sec==R_KIY?(sv.escapes<2?"2 KEZ KAÇ: HAWAİİ GÖMLEK":sv.bestdist<1000?"1000 M SÜR: BATİK TİŞÖRT":sv.bestdist<2000?"2000 M SÜR: ATLET VE ZİNCİR":"YENİLERİ: " KLIK_AD " MAĞAZASI VE BAŞARIMLAR"):sec==R_AKS?"YENİLERİ: " KLIK_AD " MAĞAZASI VE BAŞARIMLAR":"";
    text_c(334,240,k,C_DIM,1);
    text_c(yaz?300:334,256,yaz?"YUKARI/AŞAĞI: HARF  SAĞ/SOL: YER  {S} SİL  {X} TAMAM":sec==R_AD||sec>=R_KARISIK?"{X} SEÇ    {O} KAYDET, ÇIK":"SAĞ/SOL: DEĞİŞTİR    {O} KAYDET, ÇIK",C_WHITE,1);
}
