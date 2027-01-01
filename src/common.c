#include "game.h"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdarg.h>
#include <time.h>
#ifndef SAVE_PATH
#define SAVE_PATH "evgenci.sav"
#endif
#define MAGIC 0x45564731u
Save sv; Input in; int T;
const u32 HAIR[NHAIR]={RGB(34,27,30),RGB(40,120,255),RGB(255,92,170),RGB(70,205,90),RGB(250,215,90),RGB(176,112,62),RGB(112,78,52),RGB(168,62,34),RGB(168,168,176)};

static uint32_t rs=2463534242u;
uint32_t rnd(void){ rs^=rs<<13;rs^=rs>>17;rs^=rs<<5;return rs; }
int rr(int a,int b){ return a+(int)(rnd()%(uint32_t)(b-a+1)); }
float rf(void){ return (float)(rnd()&0xFFFF)/65536.f; }

// isim: harf listesindeki siralar olarak saklanir
static const char*const HARF[]={""," ","A","B","C","Ç","D","E","F","G","Ğ","H","I","İ","J","K","L","M","N","O","Ö","P","Q","R","S","Ş","T","U","Ü","V","W","X","Y","Z","0","1","2","3","4","5","6","7","8","9","-","."};
int ad_harf(void){ return (int)(sizeof HARF/sizeof*HARF); }
void ad_harfi(int i,char*b){ strcpy(b,HARF[i]); }
void ad_varsayilan(void){ static const char*const V0[]={"E","V"," ","G","E","N","C","İ"}; memset(sv.ad,0,sizeof sv.ad); for(int i=0;i<8;i++)for(int k=1;k<ad_harf();k++)if(!strcmp(V0[i],HARF[k]))sv.ad[i]=(unsigned char)k; }
const char*genc_ad(void){ static char b[NAD*2+1]; if(!sv.ad[0])return "EV GENCİ"; b[0]=0; for(int i=0;i<NAD&&sv.ad[i];i++)strcat(b,HARF[sv.ad[i]]); return b; }
int hair_ok(int h){ return h==0||h>=5||(h==1&&sv.bestdist>=500)||(h==2&&sv.escapes>=1)||(h==3&&sv.bestdist>=1500)||(h==4&&sv.yildiz[NMEK-1]); }
void save_game(void){ sv.son=(int64_t)time(0); FILE*f=fopen(SAVE_PATH,"wb"); if(f){fwrite(&sv,sizeof sv,1,f);fclose(f);} }
void load_game(void){
    Save t; memset(&t,0,sizeof t); FILE*f=fopen(SAVE_PATH,"rb"); size_t n=0; if(f){n=fread(&t,1,sizeof t,f);fclose(f);}
    memset(&sv,0,sizeof sv);
    if(n>=offsetof(Save,fit)&&t.magic==MAGIC&&t.fit>=0&&t.fit<NFIT&&t.unlocked>=0&&t.unlocked<NLEV&&t.hair>=0&&t.hair<NHAIR)sv=t; if(sv.zor<0||sv.zor>2)sv.zor=0;
#define SNR(a,n) if(sv.a<0||sv.a>=(n))sv.a=0
    SNR(cilt,NCILT);SNR(sacm,NSACM);SNR(sakal,NSAKAL);SNR(renk,NRENK);SNR(aks,NAKS);SNR(para,100000000);SNR(bn,NBIL+1);SNR(yn,NYAY+1);SNR(okunmadi,100);SNR(takipci,10000000);SNR(kazanc,100000000);
    if(sv.isi<-200||sv.isi>200)sv.isi=0; for(int i=0;i<NBIL;i++){ if(sv.bl[i].ad<0||sv.bl[i].ad>99)sv.bl[i].ad=0; if(sv.bl[i].say<0)sv.bl[i].say=0; } for(int i=0;i<NYAY;i++)if(sv.yy[i].mod<0||sv.yy[i].mod>4)sv.yy[i].mod=0;
    sv.ad[NAD]=0; for(int i=0;i<NAD;i++)if(sv.ad[i]>=ad_harf())sv.ad[i]=0;
    for(int i=0;i<NEKIP;i++)SNR(ekip[i],4); for(int i=0;i<NLEV;i++){SNR(yildiz[i],8);SNR(enbill[i],1000000);} for(int i=0;i<NSTAT;i++)SNR(st[i],1000000000); SNR(seri,100000);SNR(enseri,100000);
    if(sv.surum<1){ sv.surum=1;sv.para=sv.kazanc;sv.bas[0]=(u32)sv.rozet&1023u; for(int i=0;i<5;i++)if(i<sv.unlocked){sv.yildiz[i]=1;sv.enbill[i]=sv.bestbill[i]>0&&sv.bestbill[i]<1000000?sv.bestbill[i]:0;} }      // eski kayit
    if(!fit_ok(sv.fit))sv.fit=0; if(!aks_ok(sv.aks))sv.aks=0;
    sv.magic=MAGIC;
}

// ---- Karakter kuklasi: ayak ortasi (x,y), dir: 1 saga, -1 sola ----
static int gx,gy,gs,gd,gout,gfall;
static void B(int x,int y,int w,int h,u32 c){
    if(gfall){ int a=-y-h,b=x-6; int t=w; x=a;y=b;w=h;h=t; }
    int X=gd>0?gx+x*gs:gx-(x+w)*gs, Y=gy+y*gs;
    if(gout)rect(X-1,Y-1,w*gs+2,h*gs+2,C_INK); else rect(X,Y,w*gs,h*gs,c);
}
static const u32 FIT[NFIT]={RGB(43,43,52),RGB(38,96,168),RGB(226,214,206),RGB(36,36,44),RGB(96,140,206),RGB(40,70,130),RGB(150,84,60),RGB(200,40,48),RGB(232,228,236),RGB(140,34,48),RGB(240,240,236),RGB(38,34,36),RGB(22,22,30),RGB(236,182,48)};
static u32 pantol(int f,u32 s){ return f==FIT_PIJAMA||f==FIT_ESOFMAN?mix(s,C_INK,50):f==FIT_BORNOZ?RGB(206,200,214):f==FIT_SMOKIN?RGB(18,18,26):f==FIT_ALTIN?RGB(60,48,30):RGB(33,33,42); }
// kiyafet deseni: 16x12'lik izgarada onden gorunus, R hangi kutuya cizilecegini bilir
static void desen(const Look*k,void(*R)(int,int,int,int,u32)){
    const u32 a=mix(k->shirt,C_WHITE,120),d=mix(k->shirt,C_INK,110);
    switch(k->fit){
    case FIT_PIJAMA: for(int i=1;i<16;i+=4)R(i,0,1,12,a); R(8,2,1,1,C_WHITE);R(8,6,1,1,C_WHITE);break;
    case FIT_ESOFMAN: R(8,0,1,12,C_WHITE);R(0,0,1,12,C_WHITE);R(14,0,1,12,C_WHITE);R(11,4,2,1,C_WHITE);break;
    case FIT_HIRKA: R(7,0,4,12,RGB(236,226,206));for(int i=2;i<12;i+=4)R(12,i,1,1,RGB(250,220,120));for(int i=1;i<11;i+=3)R(2,i,3,1,d);break;
    case FIT_FORMA: R(0,4,16,3,C_WHITE);R(7,2,1,6,C_INK);R(10,2,3,1,C_INK);R(10,7,3,1,C_INK);R(10,2,1,6,C_INK);R(12,2,1,6,C_INK);break;
    case FIT_BORNOZ: R(6,0,2,7,RGB(190,182,204));R(11,0,2,7,RGB(190,182,204));R(8,0,3,4,k->skin);R(0,7,16,2,RGB(150,140,176));R(9,7,2,5,RGB(150,140,176));break;
    case FIT_GARSON: R(7,0,5,12,C_WHITE);R(8,0,3,2,C_RED);R(7,5,1,7,d);R(11,5,1,7,d);break;
    case FIT_ASCI: for(int i=1;i<12;i+=3){R(7,i,1,1,C_INK);R(11,i,1,1,C_INK);} R(6,0,7,1,C_RED);break;
    case FIT_DERI: R(8,0,1,12,RGB(190,194,206));R(5,0,2,4,d);R(10,0,3,4,RGB(74,68,72));R(11,7,3,1,RGB(190,194,206));break;
    case FIT_SMOKIN: R(7,0,5,7,C_WHITE);R(8,0,3,2,C_INK);R(9,4,1,1,C_INK);R(13,3,2,1,C_RED);break;
    case FIT_ALTIN: R(8,0,1,12,C_INK);R(5,0,2,5,RGB(255,232,150));R(10,0,2,5,RGB(255,232,150));R(1+T/9%13,2+T/14%8,1,1,C_WHITE);R(14-T/11%12,9-T/17%7,1,1,C_WHITE);break; }
}
static const u32 CILT[NCILT]={RGB(238,184,146),RGB(250,212,184),RGB(206,148,106),RGB(150,98,66),RGB(104,66,46)},RENK[NRENK]={0,RGB(176,42,50),RGB(44,92,180),RGB(46,128,72),RGB(112,62,160),RGB(222,120,40),RGB(222,220,214)};
Look genc(void){ return (Look){CILT[sv.cilt],HAIR[sv.hair],sv.renk?RENK[sv.renk]:FIT[sv.fit],pantol(sv.fit,sv.renk?RENK[sv.renk]:FIT[sv.fit]),RGB(74,74,86),F_GENC,sv.fit,sv.sacm,sv.sakal,sv.aks}; }
// Genc: iri yapi, dalgali siyah sac, dolgun sakal, kulaklik baskili siyah tisort
static int go_; static void RB(int a,int b,int w,int h,u32 c){ int x=a*14/16,x1=(a+w)*14/16; if(x1<=x)x1=x+1; B(-7+x,-18+go_+b,x1-x,h,c); }
static void genc_body(int pose,int t,Look k){
    int st=pose==P_WALK||pose==P_CARRY?(t/5)&3:0, a=st==1?2:st==3?-2:0, o=(st&1)?-1:0;
    const u32 BD=RGB(52,34,30),BL=RGB(84,54,42); const int kar=k.hair==HAIR[5];              // sakal, sakal isigi
    u32 lt=mix(k.shirt,C_WHITE,38),dk=k.shirt==FIT[FIT_TEE]||k.shirt==FIT[FIT_TANK]?RGB(27,27,35):mix(k.shirt,C_INK,70),sh=mix(k.skin,RGB(120,50,40),64),hl=mix(k.hair,C_WHITE,46),hd=mix(k.hair,C_INK,90);
    for(gout=1;gout>=0;gout--){
        if(pose!=P_SIT&&pose!=P_EAT){
            B(-6-a,-8,5,7,mix(k.pants,C_INK,110));B(-6-a,-2,6,2,mix(k.shoe,C_INK,90));
            B(1+a,-8,5,7,k.pants);B(1+a,-2,6,2,k.shoe);
        }
        B(-9,-17+o,4,5,k.fit==FIT_TANK?sh:dk);B(-9,-12+o,3,4,sh);                                  // arka kol: kisa kol + on kol
        B(-7,-18+o,14,12,k.shirt);B(-7,-18+o,3,12,dk);B(5,-15+o,2,8,lt);         // govde
        if(!gout&&k.fit==FIT_HAWAII){ static const signed char F[8][2]={{-6,-16},{-3,-12},{0,-9},{3,-16},{5,-12},{-5,-8},{0,-15},{4,-8}};
            for(int i=0;i<8;i++){B(F[i][0],F[i][1]+o,2,2,i&1?RGB(255,150,60):C_YEL);B(F[i][0]+1,F[i][1]+o,1,1,C_WHITE);} B(2,-18+o,1,12,RGB(24,66,124)); }
        else if(!gout&&k.fit==FIT_BATIK){ for(int i=0;i<4;i++){B(-6+i*2,-9-i*2+o,3,1,RGB(232,120,130));B(-1+i*2,-8-i*2+o,3,1,RGB(130,160,220));} B(-1,-14+o,4,3,RGB(210,50,60));B(0,-12+o,2,2,RGB(245,120,130)); }
        else if(!gout&&k.fit==FIT_TANK){ B(-3,-18+o,7,2,k.skin);B(-2,-16+o,5,1,k.skin);B(-3,-17+o,1,2,RGB(205,210,222));B(-2,-15+o,1,1,RGB(205,210,222));B(-1,-14+o,3,1,C_WHITE);B(2,-15+o,1,1,RGB(205,210,222));B(3,-17+o,1,2,RGB(205,210,222)); }
        else if(!gout&&k.fit>FIT_TANK&&k.fit<NFIT){ go_=o;desen(&k,RB); }
        else if(!gout){                                                            // baski: kulaklik + oynatici cizgisi
            B(0,-15+o,3,1,C_WHITE);B(-1,-14+o,1,2,C_WHITE);B(3,-14+o,1,2,C_WHITE);B(-1,-10+o,5,1,RGB(170,170,182)); }
        B(-2,-19+o,5,2,sh);                                                      // boyun
        B(-6,-28+o,12,9,k.skin);B(-6,-24+o,2,3,sh);                              // yuz, kulak
        if(k.sakal<2||k.sakal==4){ const u32 SB=k.sakal==1?mix(k.skin,BD,96):BD; B(-4,-23+o,2,5,SB);B(-3,-21+o,9,4,SB);B(-1,-17+o,6,1,SB); if(k.sakal==4)B(0,-17+o,6,4,RGB(196,190,186)); } else if(k.sakal==2)B(0,-22+o,6,2,BD);               // sakal
        if(k.sacm==3){B(-6,-30+o,12,3,k.skin);B(-5,-31+o,10,1,k.skin);} else if(k.sacm==1){B(-7,-30+o,13,3,k.hair);B(-7,-28+o,3,3,k.hair);B(-6,-31+o,11,1,k.hair);} else { if(k.sacm==2)B(-9,-29+o,4,15,k.hair); if(k.sacm==4)B(-9,-34+o,5,5,k.hair); B(-7,-31+o,13,4,k.hair);B(-7,-28+o,3,4,k.hair);B(-5,-33+o,9,2,k.hair);   // sac
        B(-8,-31+o,1,6,k.hair);B(6,-31+o,1,4,k.hair);B(-3,-34+o,3,1,k.hair);B(1,-34+o,2,1,k.hair);   // kabarik
        if(kar){B(-8,-26+o,2,4,k.hair);B(-6,-25+o,1,3,k.hair);B(6,-28+o,1,3,k.hair);} }
        if(k.aks==3){B(-8,-34+o,14,6,RGB(200,40,50));B(4,-29+o,7,2,RGB(140,24,36));} else if(k.aks==4){B(-8,-34+o,14,6,RGB(70,90,150));B(-8,-29+o,14,2,RGB(50,66,116));B(-3,-36+o,4,2,C_WHITE);} else if(k.aks==9){B(-7,-32+o,12,4,C_WHITE);B(-8,-38+o,14,7,C_WHITE);if(!gout){B(-4,-37+o,1,5,RGB(206,206,214));B(1,-37+o,1,5,RGB(206,206,214));B(-7,-30+o,12,1,RGB(206,206,214));}}
        else if(k.aks==10){B(-6,-36+o,11,4,C_YEL);B(-6,-39+o,2,3,C_YEL);B(-2,-39+o,3,3,C_YEL);B(3,-39+o,2,3,C_YEL);if(!gout){B(-1,-35+o,1,2,C_RED);B(3,-35+o,1,2,RGB(70,140,255));}}
        else if(k.aks==7){B(-7,-37+o,4,5,C_INK);B(1,-37+o,4,5,C_INK);if(!gout){B(-6,-35+o,2,2,RGB(255,140,190));B(2,-35+o,2,2,RGB(255,140,190));}}
        if(!gout&&k.aks==5){B(-7,-28+o,13,2,RGB(120,80,190));B(0,-28+o,2,1,C_WHITE);B(4,-28+o,1,1,C_WHITE);} if(!gout&&k.aks==6){B(-5,-19+o,10,2,RGB(240,240,244));B(3,-18+o,3,8,RGB(240,240,244));B(3,-12+o,3,1,RGB(80,140,220));} if(!gout&&k.aks==8){B(-3,-18+o,1,3,C_YEL);B(4,-18+o,1,3,C_YEL);B(-2,-15+o,6,1,C_YEL);B(0,-14+o,3,2,C_YEL);}
        if(!gout){
            if(k.sacm!=3&&!SAPKA(k.aks)){ if(k.sacm!=1){ if(kar){B(-3,-33+o,7,1,RGB(74,46,34));B(-1,-32+o,4,1,RGB(100,62,42));}   // koyu dipler
            B(-3,-33+o+kar,3,1,hl);B(2,-32+o,3,1,hl);B(-6,-30+o,2,1,hl);B(-1,-30+o,3,1,hl);B(4,-29+o,2,1,hl); }  // dalgalar
            if(k.hair==HAIR[1])B(-4,-27+o,10,1,mix(k.skin,k.hair,130));            // boya kafa derisine de gecti
            B(-4,-28+o,2,2,k.hair);B(0,-28+o,2,1,k.hair);B(3,-28+o,1,2,k.hair);B(4,-28+o,2,1,k.hair);B(-5,-27+o,1,2,hd); }
            B(-1,-26+o,3,1,BD);B(4,-26+o,2,1,BD);                                 // kalin kas
            if((t%170)<6){B(0,-24+o,2,1,sh);B(4,-24+o,1,1,sh);} else {B(0,-25+o,1,2,C_WHITE);B(1,-25+o,1,2,C_INK);B(4,-25+o,1,2,C_INK);}
            B(3,-24+o,1,2,sh); if(!k.sakal){B(-2,-20+o,2,1,BL);B(4,-18+o,1,1,BL);B(0,-22+o,5,1,BD);}
            if(k.aks==1){B(-1,-26+o,3,1,C_INK);B(-1,-23+o,3,1,C_INK);B(-2,-25+o,1,2,C_INK);B(2,-25+o,2,1,C_INK);B(4,-23+o,2,1,C_INK);B(-6,-25+o,4,1,C_INK);} else if(k.aks==2){B(-1,-26+o,3,3,C_INK);B(3,-26+o,3,3,C_INK);B(-6,-25+o,9,1,C_INK);B(0,-25+o,1,1,RGB(110,120,150));}
            if(pose==P_EAT&&(t/6&1))B(1,-21+o,3,2,RGB(130,36,44)); else B(1,-20+o,3,1,RGB(206,122,108));
        }
        if(pose==P_EAT){ int u=(t/6&1)*3; B(1,-14+o-u,5,4,k.fit==FIT_TANK?k.skin:lt);B(5,-15+o-u,4,3,k.skin);B(7,-18+o-u,3,3,k.skin);B(9,-21+o-u,1,4,RGB(210,215,225)); }
        else {B(-3+a,-17+o,4,5,k.fit==FIT_TANK?mix(k.skin,C_WHITE,20):lt);B(-3+a,-12+o,3,4,k.skin);}
    }
}
void person(int x,int y,int s,int dir,int pose,int t,Look k){
    gx=x;gy=y;gs=s;gd=dir;gfall=pose==P_FALL;
    if(k.fl&F_GENC){ genc_body(pose,t,k); return; }
    int st=pose==P_WALK||pose==P_CARRY?(t/5)&3:0, a=st==1?2:st==3?-2:0, bob=(st&1)?-1:0;
    u32 dk=mix(k.shirt,C_INK,70), sh=mix(k.skin,RGB(120,50,40),60);
    for(gout=1;gout>=0;gout--){
        if(pose!=P_SIT&&pose!=P_EAT){
            B(-4-a,-8,3,7,mix(k.pants,C_INK,60));B(-4-a,-2,4,2,mix(k.shoe,C_INK,60));
            B(1+a,-8,3,7,k.pants);B(1+a,-2,4,2,k.shoe);
        }
        int o=bob;
        B(-6,-17+o,3,7,dk);                                  // arka kol
        B(-5,-18+o,10,11,k.shirt);B(-5,-18+o,3,11,dk);
        if(k.fl&F_WAITER){ B(-2,-18+o,5,10,C_WHITE);B(1,-18+o,3,2,C_RED);B(-5,-9+o,10,4,C_WHITE); }
        else B(-1,-14+o,5,3,mix(k.shirt,C_WHITE,170));       // gogus baskisi
        B(-5,-28+o,10,10,k.skin);
        B(-5,-22+o,2,3,sh);
        B(-6,-30+o,11,4,k.hair);B(-6,-27+o,3,5,k.hair);B(-4,-31+o,8,1,k.hair);
        if(k.fl&F_LONG)B(-7,-27+o,3,13,k.hair);
        if(!gout){
            int blink=(t%170)<6;
            if(!blink){B(1,-25+o,1,2,C_INK);B(4,-25+o,1,2,C_INK);} else {B(1,-24+o,1,1,C_INK);B(4,-24+o,1,1,C_INK);}
            if(pose==P_EAT&&(t/6&1))B(2,-21+o,2,2,RGB(110,30,40)); else B(2,-20+o,3,1,RGB(150,70,60));
        }
        if(k.fl&F_PHONES){B(-4,-32+o,7,1,RGB(40,40,50));B(-4,-27+o,3,5,C_KICK);}
        if(pose==P_EAT){ int u=(t/6&1); B(1,-14+o-u*4,6,3,k.shirt);B(5,-17+o-u*4,3,3,k.skin);B(7,-19+o-u*4,1,4,RGB(210,215,225)); }
        else if(pose==P_CARRY){B(2,-17+o,3,3,k.shirt);B(4,-20+o,3,5,k.skin);B(1,-22+o,10,1,RGB(200,205,215));}
        else {B(-1+a,-17+o,3,6,mix(k.shirt,C_WHITE,30));B(-1+a,-11+o,3,2,k.skin);}
    }
}

void neon(int cx,int y,const char*s,int sc){
    int x=cx-text_w(s,sc)/2; u32 g=RGB(150,24,84),p=RGB(255,74,140);
    for(int d=3;d>0;d--){ u32 c=d==3?RGB(84,20,70):d==2?g:p; text(x-d,y,s,c,sc);text(x+d,y,s,c,sc);text(x,y-d,s,c,sc);text(x,y+d,s,c,sc); }
    text(x,y,s,RGB(255,226,238),sc);
}
// ---- Yemekler ----
void dish(int x,int y,int s,int kind,int left,int full){
    oval(x,y+s,12*s,4*s,RGB(150,150,165));oval(x,y,12*s,4*s,C_WHITE);oval(x,y,9*s,3*s,RGB(218,218,226));
    if(left<=0||full<=0){ rect(x-3*s,y,2*s,s,RGB(190,120,70));rect(x+2*s,y-s,s,s,RGB(190,120,70)); return; }
    int w=16*left/full; if(w<3)w=3; int L=x-8*s;
#define Q(a,b,c,d,col) do{int _a=(a),_c=(c);if(_a<w){if(_a+_c>w)_c=w-_a;rect(L+_a*s,y+(b)*s,_c*s,(d)*s,col);}}while(0)
    switch(kind%22){
    case 0: Q(0,-3,16,3,RGB(150,66,38));Q(0,-3,16,1,RGB(196,98,54));for(int i=1;i<16;i+=3)Q(i,-2,1,2,RGB(98,38,26));Q(12,-5,3,2,C_GRN);break;               // adana
    case 1: Q(0,-1,16,2,RGB(214,150,84));Q(1,-2,14,1,RGB(188,62,40));for(int i=2;i<15;i+=3)Q(i,-2,1,1,C_GRN);break;                                          // lahmacun
    case 2: Q(0,-4,16,5,RGB(232,140,44));Q(0,-4,16,1,RGB(250,184,84));Q(6,-5,4,1,C_GRN);break;                                                                 // kunefe
    case 3: Q(0,-3,16,4,RGB(140,72,44));Q(0,-4,16,1,RGB(205,60,44));Q(10,-5,6,3,C_WHITE);break;                                                                // iskender
    case 4: Q(0,-4,16,4,RGB(222,170,96));Q(1,-5,14,1,RGB(240,200,120));Q(5,-5,6,2,RGB(255,180,40));break;                                                       // pide
    case 5: for(int i=0;i<3;i++){Q(i*6,-4,4,4,RGB(222,164,64));Q(i*6+1,-5,2,1,C_GRN);}break;                                                                    // baklava
    case 6: Q(0,-3,14,4,RGB(150,170,190));Q(0,-3,14,1,RGB(205,220,232));Q(2,-2,1,1,C_INK);Q(13,-5,3,7,RGB(120,140,165));break;                                  // levrek
    case 8: case 9: case 10: case 11: { static const u32 CR[]={RGB(226,150,50),RGB(206,80,44),RGB(236,224,196),RGB(214,190,140)}; rect(x-9*s,y-5*s,18*s,6*s,RGB(236,236,240));rect(x-7*s,y+s,14*s,s,RGB(200,200,212));oval(x,y-5*s,9*s,2*s,C_WHITE); int q=7*left/full; if(q<2)q=2; oval(x,y-5*s,q*s,s,CR[kind%22-8]); if(kind%22>9)rect(x-2*s,y-6*s,2*s,s,RGB(200,60,40)); } break;      // corbalar
    case 12: Q(0,-4,16,5,RGB(226,190,140));Q(0,-4,16,1,RGB(244,214,170));for(int i=2;i<14;i+=4)Q(i,-3,1,3,RGB(180,130,80));Q(13,-5,3,6,C_WHITE);break;            // durum
    case 13: Q(0,-3,16,4,RGB(60,62,74));Q(1,-4,14,2,RGB(232,90,50));Q(4,-5,4,2,C_WHITE);Q(5,-5,2,1,C_YEL);Q(10,-5,3,2,RGB(250,200,70));break;                      // menemen, sahanda
    case 14: for(int i=0;i<3;i++){Q(i*5,-5,5,6,RGB(206,130,56));Q(i*5+1,-3,3,2,RGB(238,226,200));Q(i*5+1,-5,1,1,C_WHITE);}break;                                    // simit
    case 15: rect(x-4*s,y-11*s,8*s,11*s,RGB(206,214,226)); { int q=9*left/full; rect(x-3*s,y-(q+1)*s,6*s,q*s,kind>21?RGB(150,40,70):C_WHITE); } break;                  // ayran; 37: koyu icecek
    case 16: Q(1,-3,14,3,RGB(150,80,40));Q(0,0,16,1,RGB(222,170,96));Q(1,-6,14,3,RGB(222,160,80));Q(0,-3,16,1,RGB(90,200,80));Q(4,-6,1,1,C_WHITE);Q(9,-5,1,1,C_WHITE);break;      // hamburger
    case 17: for(int i=0;i<8;i++)Q(i*2,-5+(i*3)%3,1,6,i&1?RGB(250,210,90):RGB(236,180,60));break;                                                                  // patates
    case 18: for(int i=0;i<4;i++){Q(i*4,-3,3,4,C_WHITE);Q(i*4,-4,3,2,i&1?RGB(255,130,80):RGB(220,60,70));Q(i*4+1,-3,1,4,RGB(30,50,40));}break;                     // susi
    case 19: for(int i=0;i<4;i++){Q(i*4,-3,4,4,RGB(40,36,56));Q(i*4+1,-3,2,2,RGB(240,190,110));}break;                                                            // midye
    case 20: for(int i=0;i<3;i++){oval(x+(i-1)*5*s,y-3*s,3*s,3*s,i==0?RGB(250,240,220):i==1?RGB(240,130,160):RGB(120,76,50));}break;                               // dondurma
    default:if(kind%22==21){Q(0,-4,16,5,RGB(240,190,50));Q(0,-4,16,1,RGB(255,236,150));Q(T/8%15,-3,1,1,C_WHITE);break;} Q(0,-3,16,3,RGB(120,50,34));Q(3,-7,10,4,RGB(150,66,40));Q(14,-6,1,5,C_WHITE);break;                                                                // et
    }
#undef Q
}

// ---- Canli yayin seridi ----
int viewers,peak; static float vf; static const char*chat=""; static int chatt; static u32 chatc; static int chatk;
static const char*const CI[]={"SELAMLAR ABİ","YAYIN AKICI MI?","BUGÜN FORMUNDASIN","TAKİPTEYİZ","ABİ SELAM VERİR MİSİN","İLK YAYINIM MERHABA"};
static const char*const CG[]={"EGO TAVAN YİNE","GICIK AMA İYİ","EFSANE!","BUNU KESİT YAPIN","YOK ARTIK!","ADAM YAPIYOR"};
static const char*const CB[]={"AĞLAMA ABİ","OLMADI BU","BAHANE GELİYOR","EGO YERE DÜŞTÜ","ABİ NE YAPTIN"};
static const char*const CT[]={"DİKKAT ET!","ARKANDA!","NEFESİMİ TUTTUM","KAÇ KAÇ KAÇ!","ÇOK YAKIN!"};
void live_reset(void){ vf=(float)klik_taban(); viewers=peak=(int)vf; chat="YAYIN BAŞLADI!";chatt=200;chatc=C_KICK;chatk=CH_IDLE; }
void live_kat(int n){ vf+=(float)n; }                      // baskin: baska yayindan gelenler
void live_event(int k,int amt){
    klik_olay(k,amt);
    vf+=vf*(float)amt/100.f; if(vf>999999)vf=999999; if(vf<20)vf=20;
    if(chatt>150&&k<=chatk)return;                          // yeni mesaj okunmadan degismesin
    const u32 nc[]={RGB(120,200,255),C_YEL,RGB(255,140,200),RGB(255,160,90)};
#define PK(a) a[rnd()%(sizeof a/sizeof*a)]
    chat=k==CH_GOOD?PK(CG):k==CH_BAD?PK(CB):k==CH_TENSE?PK(CT):PK(CI);
    chatt=220;chatc=nc[k];chatk=k;
}
void live_tick(void){
    vf+=(rf()-.5f)*vf*.002f; vf+=((float)klik_taban()-vf)*.0024f; if(vf>999999)vf=999999;      // heyecan gecince izleyici tabana iner
    viewers+=((int)vf-viewers)/8; if(viewers>peak)peak=viewers;
    if(chatt>0)chatt--; else {chatk=CH_IDLE; if(rnd()%150==0)live_event(CH_IDLE,1);}
}
void live_bar(void){
    char b[32];
    rect(0,0,W,16,RGB(18,16,30));rect(0,16,W,1,RGB(52,48,78));
    rect(4,3,37,11,(T/30&1)?C_RED:RGB(180,40,48));text(8,5,"CANLI",C_WHITE,1);
    snprintf(b,sizeof b,"%d",viewers);disc(51,6,2,C_WHITE);rect(48,9,7,4,C_WHITE);text(59,5,b,C_WHITE,1);
    if(chatt>0)text_r(W-6,5,chat,chatc,1);
    klik_tost();
}

// ---- Efektler ----
int shake;
static struct{float x,y;int t;u32 c;char s[28];}pp[8]; static int pn;
static struct{float x,y,vx,vy;int t;u32 c;}pt[72]; static int ptn;
void pop_add(int x,int y,u32 c,const char*fmt,...){ va_list a; va_start(a,fmt); int i=pn++&7; vsnprintf(pp[i].s,sizeof pp[i].s,fmt,a); va_end(a);
    for(int k=0;k<8;k++)if(k!=i&&pp[k].t>38&&fabsf(pp[k].y-y)<11&&fabsf(pp[k].x-x)<90)pp[k].y-=12;      // ust uste binmesin
    int w=text_w(pp[i].s,1)/2+4; if(x<w)x=w; if(x>W-w)x=W-w; pp[i].x=x;pp[i].y=y;pp[i].t=60;pp[i].c=c; }
void burst(int x,int y,int n,u32 c){ for(int k=0;k<n;k++){ int i=ptn++%72; float a=rf()*6.28f,v=.6f+rf()*2.6f; pt[i].x=x;pt[i].y=y;pt[i].vx=cosf(a)*v;pt[i].vy=sinf(a)*v-1.2f;pt[i].t=16+(int)(rf()*18);pt[i].c=k%3?c:C_WHITE; } }
static void task_tick(void);
static int cmood,cmt; static void cam_tick(void){ if(cmt>0)cmt--; }
void cam_mood(int m,int t){ cmood=m;cmt=t; }
static const char*ydsoz; static int ydt,ydx,ydy;
void genc_der(const char*s,int x,int y){ if(ydt>45)return; ydsoz=s;ydt=95;ydx=x;ydy=y;speak(s,1); }      // gicik laf balonu
void fx_reset(void){ ydt=0; memset(pp,0,sizeof pp);memset(pt,0,sizeof pt);shake=0; cam_mood(0,0); task_new(-1,0,0,0); }
void fx_tick(void){ if(ydt>0)ydt--; if(shake>0)shake--; cam_tick(); for(int i=0;i<8;i++)if(pp[i].t>0){pp[i].t--;pp[i].y-=.45f;}
    for(int i=0;i<72;i++)if(pt[i].t>0){pt[i].t--;pt[i].x+=pt[i].vx;pt[i].y+=pt[i].vy;pt[i].vy+=.14f;} task_tick(); }
void fx_draw(void){ for(int i=0;i<72;i++)if(pt[i].t>0)rect((int)pt[i].x,(int)pt[i].y,pt[i].t>12?3:2,pt[i].t>12?3:2,pt[i].c);
    for(int i=0;i<8;i++)if(pp[i].t>0)text_c((int)pp[i].x,(int)pp[i].y,pp[i].s,(pp[i].t>50&&(pp[i].t&2))?C_WHITE:pp[i].c,1);
    if(ydt>0){ int w=text_w(ydsoz,1)+12,x=ydx; if(x<w/2+4)x=w/2+4; if(x>W-w/2-4)x=W-w/2-4; rect(x-w/2-1,ydy-1,w+2,17,C_INK);rect(x-w/2,ydy,w,15,C_WHITE);rect(x-w/2+1,ydy+1,w-2,13,RGB(90,24,40));text_c(x,ydy+4,ydsoz,C_YEL,1); } }

static int tk=-1,tg,tp,tt,tr,tw,tres; static const char*tn="";
static const char*const DONOR[]={"DÖNERCİ 34","GECE KUŞU","ANONİM","ÇAYCI HASAN","SİMİTÇİ 06","KRAL İZLEYİCİ"};
static const char*const TXT[]={"MAKAS AT","HAVADA DÖN","SİMİT TOPLA","ARABA UÇUR","ENGEL ATLA","GÖRÜNMEDEN ÇIK","İKRAM TOPLA","GARSON KAYDIR","GARSONU VUR","TEZGAH DEVİR"};
void task_new(int k,int g,int s,int r){ tk=k;tg=g;tp=0;tt=s*60;tr=r;tw=0;tres=0; if(k>=0){tn=DONOR[rnd()%6];sfx(SFX_COIN);} }
int task_on(void){ return tk>=0; }
void task_hit(int k){ if(k!=tk||tres)return; if(++tp>=tg){tres=1;tw=110;sfx(SFX_WIN);live_event(CH_GOOD,30);} else sfx(SFX_MOVE); }
void task_fail(int k){ if(k==tk&&!tres){tres=-1;tw=90;} }
int task_take(void){ if(tres==1){tres=2;return tr;} return 0; }
static void task_tick(void){ if(tk<0)return; if(tres){ if(--tw<=0)tk=-1; } else if(--tt<=0){tres=-1;tw=90;sfx(SFX_BAD);} }
void task_draw(int x,int y){ if(tk<0)return; char b[64];
    u32 c=tres>0?C_KICK:tres<0?C_RED:C_YEL; rect_a(x,y,150,25,C_INK,190);rect(x,y,2,25,c);
    snprintf(b,sizeof b,"%s: %d TL",tn,tr);text(x+6,y+4,b,c,1);
    if(tres>0)snprintf(b,sizeof b,"GÖREV TAMAM!"); else if(tres<0)snprintf(b,sizeof b,"KAÇIRDIN"); else snprintf(b,sizeof b,"%s %d/%d",TXT[tk],tp,tg);
    text(x+6,y+15,b,C_WHITE,1); if(!tres){snprintf(b,sizeof b,"%d",tt/60+1);text_r(x+146,y+15,b,tt<300?C_RED:C_WHITE,1);} }

// ---- Yuz kamerasi: genc onden, elinde telefonla ----
static int fcx,fcy;
static int fcs=2; static void V(int x,int y,int w,int h,u32 c){ rect(fcx+x*fcs,fcy+y*fcs,w*fcs,h*fcs,c); }
static void RV(int a,int b,int w,int h,u32 c){ V(-16+a*2,14+b,w*2,h,c); }
static void yuz(int mood,Look k,int tel){
    const u32 BD=RGB(52,34,30),MU=RGB(64,42,36),sh=mix(k.skin,RGB(120,50,40),56);
    // omuz ve kiyafet
    if(k.fit==FIT_TANK){ V(-16,14,32,12,k.skin);V(-10,14,5,12,k.shirt);V(5,14,5,12,k.shirt);V(-10,18,20,8,k.shirt);for(int i=0;i<5;i++)V(-4+i*2,14+(i==2?2:i==1||i==3?1:0),1,1,RGB(215,220,230)); }
    else { V(-16,14,32,12,k.shirt);V(-16,14,7,12,mix(k.shirt,C_INK,80));V(-13,13,26,1,k.shirt); if(k.fit==FIT_HAWAII)for(int i=0;i<7;i++)V(-14+i*4,15+i%2*2,2,2,i&1?RGB(255,150,60):C_YEL); if(k.fit==FIT_BATIK)for(int i=0;i<6;i++)V(-14+i*5,16-i%2,3,1,i&1?RGB(232,120,130):RGB(130,160,220)); if(k.fit>FIT_TANK&&k.fit<NFIT)desen(&k,RV); }
    V(-5,10,10,5,sh);
    if(tel){V(12,13,6,4,k.skin);V(15,10,5,14,k.skin);}                                   // telefonu tutan kol
    // yuz
    V(-10,1,2,5,sh);V(8,1,2,5,sh);V(-8,-4,16,15,k.skin);V(-8,9,1,2,sh);
    if(k.sakal<2||k.sakal==4){ const u32 SB=k.sakal==1?mix(k.skin,BD,96):BD; V(-8,1,1,5,SB);V(7,1,1,5,SB);V(-8,6,16,5,SB);V(-7,11,14,2,SB);V(-5,13,10,1,SB);V(-5,5,10,2,k.sakal==1?mix(k.skin,BD,130):MU);V(-6,5,1,1,SB);V(5,5,1,1,SB); if(k.sakal==4){V(-7,13,14,4,RGB(196,190,186));V(-5,17,10,3,RGB(196,190,186));V(-2,20,4,2,RGB(170,164,160));} }
    else if(k.sakal==2){ V(-5,5,10,2,BD);V(-7,6,2,2,BD);V(5,6,2,2,BD); }
    V(-1,1,2,3,sh);V(-2,3,4,1,sh);
    if(mood==FC_PANIC||mood==FC_TIRED){V(-7,3,2,1,RGB(236,140,120));V(5,3,2,1,RGB(236,140,120));}
    // kas, goz
    int kas=mood==FC_PANIC?-4:mood==FC_HAPPY||mood==FC_GULUS?-3:-2;
    if(mood==FC_HIT){ V(-6,-2,2,1,BD);V(-4,-1,2,1,BD);V(4,-2,2,1,BD);V(2,-1,2,1,BD); for(int s=-1;s<=1;s+=2){int q=s*4-1;V(q-1,0,1,1,C_INK);V(q+1,0,1,1,C_INK);V(q,1,1,1,C_INK);V(q-1,2,1,1,C_INK);V(q+1,2,1,1,C_INK);} }
    else if(mood==FC_KIZGIN){ V(-6,-3,2,1,BD);V(-4,-2,2,1,BD);V(4,-3,2,1,BD);V(2,-2,2,1,BD);V(-6,0,4,2,C_WHITE);V(2,0,4,2,C_WHITE);V(-4,0,2,2,C_INK);V(2,0,2,2,C_INK);V(-6,-1,4,1,sh);V(2,-1,4,1,sh); }
    else { const int gicik=mood==FC_CALM||mood==FC_RUN||mood==FC_HAPPY||mood==FC_GULUS;       // bir kas catik, bir kas havada: kucumseyen bakis
        if(gicik){ V(-6,-3,2,1,BD);V(-4,-2,3,1,BD);V(2,-3,1,1,BD);V(3,-4,3,1,BD);V(5,-3,1,1,BD); } else { V(-6,kas,4,1,BD);V(2,kas,4,1,BD); }
        if(mood==FC_HAPPY){ V(-6,0,4,1,sh);V(2,0,4,1,sh);V(-6,1,4,1,C_WHITE);V(2,1,4,1,C_WHITE);V(-4,1,2,1,C_INK);V(4,1,2,1,C_INK);V(-6,2,4,1,sh);V(2,2,4,1,sh); }
        else if(mood==FC_GULUS){ V(-6,1,1,1,C_INK);V(-5,0,2,1,C_INK);V(-3,1,1,1,C_INK);V(2,1,1,1,C_INK);V(3,0,2,1,C_INK);V(5,1,1,1,C_INK); }
        else if(mood==FC_TIRED){ V(-6,1,4,1,C_INK);V(2,1,4,1,C_INK); }
        else if(T%150<5){ V(-6,1,4,1,sh);V(2,1,4,1,sh); }
        else { int h=mood==FC_PANIC?3:2,b=(T/45)%3-1; if(mood==FC_PANIC)b=(T/14&1)?-1:0; V(-6,0,4,h,C_WHITE);V(2,0,4,h,C_WHITE);V(-5+b,0,2,2,C_INK);V(3+b,0,2,2,C_INK); if(gicik){V(-6,0,4,1,sh);V(2,0,4,1,sh);} } }
    // agiz
    const u32 AG=RGB(110,26,36); int ac=T/8&1;
    if(mood==FC_PANIC){ V(-3,7,6,4,AG);V(-3,7,6,1,C_WHITE);V(-1,10,3,1,RGB(230,100,110)); }
    else if(mood==FC_GULUS){ int a=(T/4&1)?5:3; V(-5,6,10,a,AG);V(-4,6,8,1,C_WHITE);V(-3,4+a,6,1,RGB(230,100,110)); V(-8,2+(T/3%4),1,2,RGB(150,214,250));V(7,2+(T/3+2)%4,1,2,RGB(150,214,250)); }
    else if(mood==FC_KIZGIN){ V(-4,7,8,2+ac*2,AG);V(-4,7,8,1,C_WHITE); }
    else if(mood==FC_HAPPY){ V(-3,8,3,1,AG);V(0,7,6,3,AG);V(0,7,6,2,C_WHITE);V(2,7,1,2,RGB(200,196,190));V(4,7,1,2,RGB(200,196,190));V(5,6,2,1,AG); }
    else if(mood==FC_TIRED){ V(-3,7,6,2+ac,AG);V(-1,9,3,2,RGB(236,110,120)); }
    else if(mood==FC_HIT){ for(int i=0;i<4;i++)V(-4+i*2,7+(i&1),2,1,C_WHITE); }
    else if(mood==FC_RUN){ V(-1,7,6,1+ac*2,AG);V(0,7,4,1,C_WHITE);V(4,6,2,1,AG); } else { V(-3,8,4,1,RGB(206,122,108));V(1,7,3,1,RGB(206,122,108));V(4,6,2,1,RGB(206,122,108)); }
    // sac
    const u32 hl=mix(k.hair,C_WHITE,46); 
    if(k.sacm==3){ V(-7,-8,14,4,k.skin);V(-6,-9,12,1,k.skin);V(-8,-6,16,2,k.skin);V(-4,-8,4,1,mix(k.skin,C_WHITE,110)); }
    else if(k.sacm==1){ V(-9,-9,18,4,k.hair);V(-8,-10,16,1,k.hair);V(-9,-5,2,4,k.hair);V(7,-5,2,4,k.hair);V(-7,-8,5,1,hl);V(1,-9,5,1,hl); }
    else { if(k.sacm==4){V(-3,-17,6,4,k.hair);V(-2,-18,4,1,k.hair);V(-1,-17,3,1,hl);}
    if(k.sacm==2){V(-11,-4,3,15,k.hair);V(8,-4,3,15,k.hair);V(-10,4,1,6,hl);V(9,0,1,6,hl);}
    V(-10,-10,20,6,k.hair);V(-9,-12,17,2,k.hair);V(-6,-13,5,1,k.hair);V(1,-13,5,1,k.hair);V(-11,-8,1,6,k.hair);V(10,-8,1,6,k.hair);V(-10,-5,3,k.hair==HAIR[5]?8:5,k.hair);V(7,-5,3,k.hair==HAIR[5]?8:5,k.hair);
    if(k.hair==HAIR[1])V(-7,-4,14,1,mix(k.skin,k.hair,130));
    V(-7,-5,4,2,k.hair);V(-2,-5,3,1,k.hair);V(2,-5,2,2,k.hair);V(5,-5,2,1,k.hair); if(k.hair==HAIR[5])V(-6,-12,11,1,RGB(74,46,34));
    V(-7,-10,4,1,hl);V(0,-11,5,1,hl);V(5,-8,3,1,hl);V(-3,-8,4,1,hl); }
    if(k.aks==1||k.aks==2){ const u32 g=RGB(20,20,28); for(int q=-7;q<=1;q+=8){ if(k.aks==2){V(q,-1,6,4,g);V(q+1,0,2,1,RGB(110,120,150));} else {V(q,-1,6,1,g);V(q,2,6,1,g);V(q,0,1,2,g);V(q+5,0,1,2,g);} } V(-1,0,2,1,g);V(-9,0,2,1,g);V(7,0,2,1,g); }
    else if(k.aks==3){ V(-10,-13,20,8,RGB(200,40,50));V(-8,-14,16,1,RGB(200,40,50));V(-12,-6,24,2,RGB(140,24,36));V(-3,-11,6,4,C_WHITE);V(-2,-10,4,2,RGB(200,40,50)); }
    else if(k.aks==4){ V(-10,-13,20,7,RGB(70,90,150));V(-7,-15,14,2,RGB(70,90,150));V(-10,-7,20,3,RGB(50,66,116));V(-2,-17,4,3,C_WHITE);for(int q=-8;q<9;q+=4)V(q,-12,1,5,RGB(50,66,116)); }
    else if(k.aks==5){ V(-9,-6,18,4,RGB(120,80,190));V(-9,-6,18,1,RGB(160,120,230));V(-6,-5,3,1,C_WHITE);V(3,-5,3,1,C_WHITE); }
    else if(k.aks==6){ V(-9,12,6,3,RGB(240,240,244));V(3,12,6,3,RGB(240,240,244));V(-10,14,5,11,RGB(240,240,244));V(6,14,5,11,RGB(240,240,244));V(-10,20,5,1,RGB(80,140,220));V(6,20,5,1,RGB(80,140,220)); }
    else if(k.aks==7){ for(int q=-10;q<=5;q+=15){ V(q,-18,6,7,C_INK);V(q+1,-20,4,2,C_INK);V(q+1,-16,4,4,RGB(255,140,190)); } }
    else if(k.aks==8){ for(int i=0;i<6;i++){V(-7+i,14+i*2/3,1,2,C_YEL);V(6-i,14+i*2/3,1,2,C_YEL);} V(-3,18,6,4,C_YEL);V(-2,19,4,2,RGB(200,140,20)); }
    else if(k.aks==9){ V(-9,-10,18,5,C_WHITE);V(-11,-18,22,9,C_WHITE);V(-8,-20,16,2,C_WHITE);V(-9,-6,18,1,RGB(206,206,214));for(int q=-6;q<8;q+=5)V(q,-17,1,7,RGB(206,206,214)); }
    else if(k.aks==10){ V(-9,-15,18,6,C_YEL);for(int q=-9;q<9;q+=7)V(q,-19,4,4,C_YEL);V(-9,-10,18,1,RGB(200,140,20));V(-1,-13,2,2,C_RED);V(-6,-13,2,2,RGB(70,140,255));V(4,-13,2,2,RGB(70,220,120)); }
    if(mood==FC_PANIC||mood==FC_TIRED)for(int i=0;i<3;i++){ int d=(T+i*11)%26; V(i==0?-10:i==1?9:11,-4+d/3,1,2,RGB(150,214,250)); }
}
// Oda yayinindaki buyuk genc: oyuncu kulakligi, el hareketi (1 avuc, 2 yumruk)
void genc_buyuk(int cx,int cy,int s,int mood,int el){
    if(cmt>0)mood=cmood; Look k=genc(); const u32 KU=RGB(58,60,76),KI=RGB(220,48,60);
    int bob=mood==FC_GULUS?((T/4&1)?-3:2):mood==FC_KIZGIN?(T/3&1)*2:0,yan=mood==FC_HIT?((T/2&1)?3:-3):0; fcs=s;fcx=cx+yan;fcy=cy+bob;
    V(-17,13,34,14,C_INK); yuz(mood,k,0);
    V(-9,-14,18,1,KU);V(-11,-13,3,2,KU);V(8,-13,3,2,KU);V(-12,-11,2,9,KU);V(10,-11,2,9,KU);V(-13,-3,4,9,KU);V(9,-3,4,9,KU);V(-13,-1,1,5,KI);V(12,-1,1,5,KI);V(-12,6,2,3,KU);V(-11,9,5,1,KU);V(-7,8,2,2,RGB(60,60,72));
    if(el){ int u=(T/6&1); V(-24,8-u,5,18,k.skin);V(-24,9-u,5,1,C_INK); if(el==1){V(-25,1-u,7,7,k.skin);for(int i=0;i<4;i++)V(-25+i*2,-4-u-(i==1||i==2),1,6,k.skin);V(-18,2-u,2,3,k.skin);V(-24,3-u,5,1,mix(k.skin,RGB(120,50,40),56));} else {V(-26,2-u*2,8,7,k.skin);for(int i=0;i<3;i++)V(-25+i*2,3-u*2,1,3,mix(k.skin,RGB(120,50,40),70));} }
    fcs=2;
}
void facecam(int y0,int mood,int alfa){
    static u32 yedek[CAM_W*CAM_H]; int x0=W-CAM_W-4; if(cmt>0)mood=cmood;
    if(alfa<255)for(int j=0;j<CAM_H;j++)memcpy(yedek+j*CAM_W,fb+(y0+j)*W+x0,CAM_W*4);
    Look k=genc(); int hiz=mood==FC_CALM?1:mood==FC_HIT?0:3;
    clip(x0,y0,CAM_W,CAM_H);
    rect(x0,y0,CAM_W,CAM_H,mood==FC_PANIC?RGB(96,34,46):RGB(58,70,104));
    for(int i=0;i<5;i++){ int x=x0+((i*31-T*hiz)%155+155)%155-30; rect(x,y0,14+i%3*5,CAM_H,mood==FC_PANIC?RGB(122,44,54):RGB(74,90,128)); rect(x+4,y0+12+i*5,7,9,RGB(255,220,130)); }
    int bob=hiz==3?((T/4)&3)==1?-2:((T/4)&3)==3?1:0:hiz?(T/24&1):0,yan=hiz==3?((T/8&1)?1:-1):0; if(mood==FC_HIT)yan=(T/2&1)?2:-2; if(mood==FC_GULUS){yan=0;bob=(T/4&1)?-3:1;} if(mood==FC_KIZGIN)bob=(T/3&1);
    fcs=2;fcx=x0+CAM_W/2-2+yan;fcy=y0+27+bob;
    yuz(mood,k,1);
    if(mood==FC_HAPPY)for(int i=0;i<4;i++){ int d=(T*2+i*17)%60,x=x0+CAM_W-14-(i&1)*8,y=y0+CAM_H-8-d; rect(x,y,2,2,RGB(255,90,140));rect(x+3,y,2,2,RGB(255,90,140));rect(x,y+2,5,2,RGB(255,90,140));rect(x+1,y+4,3,1,RGB(255,90,140)); }
    // cerceve
    u32 cr=mood==FC_PANIC&&(T/6&1)?C_RED:C_KICK; rect_a(x0,y0+CAM_H-11,CAM_W,11,C_INK,170); if(T/30&1)disc(x0+8,y0+CAM_H-6,2,C_RED); text(x0+14,y0+CAM_H-9,genc_ad(),C_WHITE,1);
    frame(x0,y0,CAM_W,CAM_H,cr);frame(x0+1,y0+1,CAM_W-2,CAM_H-2,C_INK);
    clip_off();
    if(alfa<255)for(int j=0;j<CAM_H;j++)for(int i=0;i<CAM_W;i++){ u32*p=fb+(y0+j)*W+x0+i; *p=mix(yedek[j*CAM_W+i],*p,alfa); }
}
