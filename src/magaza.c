// Magaza, ekipman ve basarimlar. Yayin geliri cuzdana girer; her sey satilik degil, bazilari basarim ve bolum odulu.
#include "game.h"
#include <stdio.h>
#include <string.h>
#define OK_(f) (1<<8|(f))           // odul: kiyafet
#define OA_(a) (2<<8|(a))           // odul: aksesuar
#define OE_(e) (3<<8|(e))           // odul: ekipmanin son kademesi
const char*const KIY_AD[NFIT]={"TİŞÖRT","HAWAİİ","BATİK","ATLET","PİJAMA","EŞOFMAN","ANNE HIRKASI","FORMA","BORNOZ","GARSON YELEĞİ","AŞÇI ÖNLÜĞÜ","DERİ CEKET","SMOKİN","ALTIN CEKET"};
const char*const AKS_AD[NAKS]={"YOK","GÖZLÜK","GÜNEŞ GÖZLÜĞÜ","KEP","BERE","UYKU BANDI","HAVLU","KEDİ KULAĞI","ALTIN ZİNCİR","ŞEF ŞAPKASI","TAÇ"};
static const int KIY_TL[NFIT]={0,0,0,0,250,600,900,1500,0,0,0,5000,0,0},AKS_TL[NAKS]={0,0,0,0,0,0,150,700,9000,0,0};
static const struct{const char*ad,*et[2];const char*k[4];int tl[3];}EK[NEKIP]={
 {"KAMERA",{"YAYINA GELEN İZLEYİCİ","+%15  +%30  +%50"},{"TELEFON KAMERASI","WEBCAM","HD KAMERA","SİNEMA KAMERASI"},{400,2500,12000}},
 {"MİKROFON",{"BAĞIŞLAR ARTAR","+%25  +%50  +%100"},{"KULAKLIK MİKROFONU","MASA MİKROFONU","STÜDYO MİKROFONU","ALTIN MİKROFON"},{300,2000,10000}},
 {"IŞIK",{"GELEN TAKİPÇİ ARTAR","+%10  +%20  +%35"},{"TAVAN LAMBASI","HALKA IŞIK","STÜDYO IŞIĞI","NEON ODA"},{250,1800,9000}},
 {"BİLGİSAYAR",{"REKLAM GELİRİ ARTAR","+%30  +%60  +%120"},{"DAYIDAN KALMA PC","TOPLAMA PC","OYUNCU PC","UZAY ÜSSÜ PC"},{800,5000,20000}},
 {"İNTERNET",{"ONEGLE SÜRESİ UZAR","+5  +10  +15 SANİYE"},{"KOMŞUNUN İNTERNETİ","ADSL","FİBER","UYDU HATTI"},{350,2200,9500}},
 {"KOLTUK",{"ODADA DARBE AZ ACITIR","-%10  -%20  -%30"},{"MUTFAK SANDALYESİ","OFİS KOLTUĞU","OYUNCU KOLTUĞU","TAHT"},{500,3000,14000}},
 {"TERLİK",{"ODADA PUAN ARTAR","+%10  +%20  +%35"},{"PLAJ TERLİĞİ","ANNE TERLİĞİ","TAKUNYA","ALTIN TERLİK"},{300,2000,0}},
 {"AYAKKABI",{"KAÇARKEN NEFES YETER","-%12  -%24  -%40"},{"ESKİ AYAKKABI","KOŞU AYAKKABISI","KRAMPON","KANATLI AYAKKABI"},{450,2800,0}},
 {"SCOOTER",{"TURBO HIZLI DOLAR","+%20  +%40  +%70"},{"KİRALIK SCOOTER","ŞEHİR SCOOTER'I","TURBO SCOOTER","ALTIN SCOOTER"},{900,6000,0}},
 {"ELDİVEN",{"BULAŞIKTA PUAN ARTAR","+%10  +%20  +%35"},{"ÇIPLAK EL","LASTİK ELDİVEN","USTA ELDİVENİ","ALTIN ELDİVEN"},{300,1900,8500}}};
enum { D_YAYIN=32,D_TAKIP,D_KACIS,D_DK,D_TEPE,D_KAZANC,D_MOD,D_YILDIZ,D_SERI,D_SEMT1,D_SEMT3,D_GUNDUZ,D_GECE,D_EKIP };
const Basarim BAS[NBAS]={                                  // ilk onun sirasi eski kayitlarla ayni
 {"İLK YAYIN","BİR YAYIN BİTİR",D_YAYIN,1,100,0},{"ÇAYLAK","100 TAKİPÇİ",D_TAKIP,100,200,0},{"ORTAK YAYINCI","1000 TAKİPÇİ",D_TAKIP,1000,750,0},{"MAHALLE FENOMENİ","10000 TAKİPÇİ",D_TAKIP,10000,4000,0},{"PİYASANIN BABASI","100000 TAKİPÇİ",D_TAKIP,100000,25000,OA_(10)},
 {"HESABI KİTLEDİ","10 KEZ KAÇ",D_KACIS,10,500,0},{"UYKUSUZ","60 DAKİKA YAYIN",D_DK,60,1000,OA_(5)},{"KALABALIK","1000 ANLIK İZLEYİCİ",D_TEPE,1000,1500,0},{"PARALAR AKIYOR","10000 TL KAZAN",D_KAZANC,10000,1000,0},{"HER İŞİ YAPAR","BEŞ MODU DA OYNA",D_MOD,5,400,0},
 {"İLK KAÇIŞ","BİR KEZ KAÇ",D_KACIS,1,150,0},{"SERİ KAÇAK","25 KEZ KAÇ",D_KACIS,25,2000,OE_(E_AYK)},{"KAÇIŞ EFSANESİ","100 KEZ KAÇ",D_KACIS,100,10000,0},{"HAYALET","5 KEZ GÖRÜNMEDEN ÇIK",S_GIZLI,5,1200,0},{"DUR DURAK YOK","ÜST ÜSTE 5 KEZ KAÇ",D_SERI,5,1500,0},
 {"AÇ KURT","50 TABAK BİTİR",S_TABAK,50,800,0},{"KAŞIK USTASI","30 GARSON SERSEMLET",S_VUR,30,900,0},{"YILDIZ AVCISI","12 YILDIZ TOPLA",D_YILDIZ,12,1500,0},{"YILDIZ YAĞMURU","36 YILDIZ TOPLA",D_YILDIZ,36,8000,OA_(9)},
 {"MAHALLEDEN SÜRÜLDÜN","MAHALLEYİ BİTİR",D_SEMT1,3,600,OK_(9)},{"SAHİLDE ARANIYOR","SAHİLİ BİTİR",D_SEMT3,3,2500,OK_(10)},{"SOSYETE KABUSU","12 MEKANDAN DA KAÇ",D_GUNDUZ,12,8000,OK_(12)},{"GECE KRALI","12 GECE BÖLÜMÜNÜ GEÇ",D_GECE,12,30000,OK_(13)},
 {"GEZGİN","TOPLAM 5000 METRE SÜR",S_METRE,5000,600,0},{"ASFALT KRALI","TOPLAM 25000 METRE SÜR",S_METRE,25000,2500,OE_(E_SCO)},{"DÜNYA TURU","TOPLAM 100000 METRE SÜR",S_METRE,100000,10000,0},{"MAKASÇI","200 MAKAS AT",S_MAKAS,200,1200,0},{"SİMİT SARAYI","500 SİMİT TOPLA",S_SIMIT,500,900,0},
 {"TERLİK USTASI","1000 TROL UÇUR",S_TROL,1000,1000,0},{"TROL AVCISI","5000 TROL UÇUR",S_TROL,5000,4000,OE_(E_TER)},{"KAPAK OLSUN","40 PATRON SUSTUR",S_PATRON,40,1500,0},{"HAHA KRALI","50 KEZ GÜLDÜR",S_HAHA,50,900,OK_(8)},{"BAN ÇEKİCİ","50 TROL BANLA",S_BAN,50,1200,0},
 {"SOSYAL KELEBEK","100 KİŞİYLE KONUŞ",S_KISI,100,1000,0},{"UCUBE DOSTU","25 UCUBEYE GÜLME",S_UCUBE,25,1500,0},{"YALAN MAKİNESİ","15 YALANI HATIRLA",S_YALAN,15,1200,0},{"MÜŞTERİ","MAĞAZADAN 5 ŞEY AL",S_ALIS,5,500,0},{"TAM TAKIM","BÜTÜN EKİPMAN 2. KADEME",D_EKIP,NEKIP,6000,0}};

static int gecen(int a,int b){ int n=0; for(int i=a;i<b;i++)n+=sv.yildiz[i]&1; return n; }
int yildiz_say(int m){ return (m&1)+(m>>1&1)+(m>>2&1); }
int yildiz_top(void){ int n=0; for(int i=0;i<NLEV;i++)n+=yildiz_say(sv.yildiz[i]); return n; }
int bas_deger(int i){ int d=BAS[i].dg,n=0; if(d<NSTAT)return sv.st[d];
    switch(d){ case D_YAYIN:return sv.yayin; case D_TAKIP:return sv.takipci; case D_KACIS:return sv.escapes; case D_DK:return sv.sure/60; case D_TEPE:return sv.tepe; case D_KAZANC:return sv.kazanc; case D_YILDIZ:return yildiz_top(); case D_SERI:return sv.enseri;
    case D_SEMT1:return gecen(0,3); case D_SEMT3:return gecen(6,9); case D_GUNDUZ:return gecen(0,NMEK); case D_GECE:return gecen(NMEK,NLEV); case D_EKIP:for(int k=0;k<NEKIP;k++)n+=sv.ekip[k]>=2;return n; }
    for(int k=0;k<5;k++)n+=sv.modlar>>k&1; return n; }
int bas_var(int i){ return sv.bas[i>>5]>>(i&31)&1; }
const char*odul_ad(int o){ int n=o&255; return o>>8==1?KIY_AD[n]:o>>8==2?AKS_AD[n]:o>>8==3?EK[n].k[3]:""; }
void odul_ver(int o){ int n=o&255; if(o>>8==1)sv.kiy|=1u<<n; else if(o>>8==2)sv.aksv|=1u<<n; else if(o>>8==3)sv.ekip[n]=3; }
int bas_yakin(void){ int e=-1; float b=-1; for(int i=0;i<NBAS;i++)if(!bas_var(i)){ float o=(float)bas_deger(i)/(float)BAS[i].hedef; if(o>b){b=o;e=i;} } return e; }      // bitmeye en yakin basarim
static int odul_kim(int o){ for(int i=0;i<NBAS;i++)if(BAS[i].odul==o)return i; return -1; }
int fit_ok(int f){ return f==FIT_TEE||(f==FIT_HAWAII&&sv.escapes>=2)||(f==FIT_BATIK&&sv.bestdist>=1000)||(f==FIT_TANK&&sv.bestdist>=2000)||(f>FIT_TANK&&(sv.kiy>>f&1)); }
int aks_ok(int a){ return a<5||(sv.aksv>>a&1); }
int ekip_yuzde(int e){ static const int Y[NEKIP][4]={{0,15,30,50},{0,25,50,100},{0,10,20,35},{0,30,60,120},{0,5,10,15},{0,10,20,30},{0,10,20,35},{0,12,24,40},{0,20,40,70},{0,10,20,35}}; return Y[e][sv.ekip[e]]; }

// ---- Magaza sekmesi ----
#define NMAG (NEKIP+NFIT-1+NAKS-5)
static int msec,muyt; static char muy[64];
static int satir(int i,int*no){ if(i<NEKIP){*no=i;return 0;} i-=NEKIP; if(i<NFIT-1){*no=i+1;return 1;} *no=i-(NFIT-1)+5;return 2; }
static int durum(int i,int*tl){           // 0 satilik, 1 sende var, 2 odul
    int n,t=satir(i,&n); *tl=0; if(t==0){ int k=sv.ekip[n]; if(k>=3)return 1; *tl=EK[n].tl[k]; return *tl?0:2; }
    if(t==1?fit_ok(n):aks_ok(n))return 1; *tl=t==1?KIY_TL[n]:AKS_TL[n]; return *tl?0:2; }
void mag_ac(void){ msec=0;muyt=0; }
int mag_ucuz(void){ int tl,n=0; for(int i=0;i<NMAG;i++)n+=durum(i,&tl)==0&&tl<=sv.para; return n; }      // su an alinabilenler
void mag_update(int dy){
    if(muyt>0)muyt--; if(dy){ msec=(msec+dy+NMAG)%NMAG;muyt=0;sfx(SFX_MOVE); }
    if(in.tpress&&in.tx<310&&in.ty>=54&&in.ty<244){ int ust=msec-5; if(ust>NMAG-11)ust=NMAG-11; if(ust<0)ust=0; int r=ust+(in.ty-54)/17; if(r==msec)in.pressed|=B_X; else if(r<NMAG)msec=r; }
    if(!(in.pressed&B_X))return; int tl,n,t=satir(msec,&n),d=durum(msec,&tl);
    if(d==0){ if(sv.para<tl){ snprintf(muy,sizeof muy,"%d TL EKSİK. YAYIN AÇ!",tl-sv.para);muyt=150;sfx(SFX_BAD);return; }
        sv.para-=tl;sv.st[S_ALIS]++;sv.st[S_HARCA]+=tl; if(t==0)sv.ekip[n]++; else if(t==1){sv.kiy|=1u<<n;sv.fit=n;sv.renk=0;} else {sv.aksv|=1u<<n;sv.aks=n;}
        snprintf(muy,sizeof muy,t?"ALDIN, ÜSTÜNDE!":"ALDIN, TAKILDI!");muyt=150;sfx(SFX_WIN);bas_bak();save_game(); }
    else if(d==1&&t){ int*p=t==1?&sv.fit:&sv.aks; *p=*p==n?0:n; if(t==1)sv.renk=0; snprintf(muy,sizeof muy,*p?"GİYDİN":"ÇIKARDIN");muyt=90;sfx(SFX_OK); }
    else sfx(SFX_BAD);
}
static void simge(int e,int k,int x,int y){                  // ekipman resmi, 64x56
    static const u32 R[]={RGB(120,122,136),RGB(70,140,220),RGB(240,130,40),RGB(250,200,60)}; u32 c=R[k],d=mix(c,C_INK,110),l=mix(c,C_WHITE,120);
    switch(e){
    case 0: rect(x+12,y+12,38,26,d);rect(x+12,y+12,38,5,c);disc(x+31,y+26,10,C_INK);disc(x+31,y+26,7,RGB(70,90,150));disc(x+28,y+23,2,C_WHITE);rect(x+28,y+38,6,8,d);rect(x+18,y+46,26,4,c);break;
    case 1: rect(x+24,y+4,16,26,c);rect(x+24,y+10,16,2,d);rect(x+24,y+16,16,2,d);rect(x+24,y+22,16,2,d);rect(x+30,y+30,4,16,d);rect(x+18,y+46,28,5,c);break;
    case 2: disc(x+32,y+22,19,c);disc(x+32,y+22,13,RGB(255,250,220));disc(x+32,y+22,9,RGB(30,26,48));rect(x+30,y+41,4,12,d);rect(x+20,y+52,24,3,d);break;
    case 3: rect(x+6,y+8,36,26,C_INK);rect(x+8,y+10,32,22,mix(c,RGB(40,60,120),90));rect(x+12,y+15,16,2,l);rect(x+12,y+20,22,2,l);rect(x+20,y+34,8,6,d);rect(x+12,y+40,24,3,d);rect(x+46,y+6,14,38,d);rect(x+49,y+10,8,3,c);disc(x+53,y+28,4,c);break;
    case 4: rect(x+10,y+32,44,14,d);for(int i=0;i<4;i++)rect(x+16+i*7,y+38,3,3,(T/10+i)&1?C_KICK:c);rect(x+14,y+12,3,20,c);rect(x+47,y+12,3,20,c);for(int i=1;i<4;i++)oval(x+32,y+22-i*2,i*4,1,l);break;
    case 5: rect(x+18,y+2,28,32,d);rect(x+21,y+5,22,27,c);rect(x+14,y+32,36,8,c);rect(x+30,y+40,4,8,C_DIM);rect(x+18,y+48,28,3,C_DIM);if(k==3)for(int i=0;i<3;i++)rect(x+18+i*12,y-3,4,6,C_YEL);break;
    case 6: oval(x+32,y+34,24,10,d);oval(x+32,y+31,24,10,c);thick(x+20,y+30,x+34,y+18,4,l);thick(x+34,y+18,x+42,y+32,4,l);break;
    case 7: rect(x+10,y+34,44,8,C_WHITE);rect(x+10,y+22,20,13,c);rect(x+28,y+27,26,8,c);rect(x+14,y+18,14,5,d);for(int i=0;i<3;i++)rect(x+28+i*6,y+25,3,4,C_WHITE);if(k==3)for(int i=0;i<4;i++)rect(x+2+i*2,y+14+i*3,12-i*2,2,C_WHITE);break;
    case 8: rect(x+12,y+42,38,5,c);disc(x+12,y+48,5,C_INK);disc(x+50,y+48,5,C_INK);disc(x+12,y+48,2,l);disc(x+50,y+48,2,l);thick(x+46,y+42,x+40,y+8,4,c);rect(x+30,y+6,18,4,d);break;
    default: rect(x+22,y+22,22,24,c);rect(x+20,y+44,26,6,d);for(int i=0;i<4;i++)rect(x+22+i*6,y+8+(i==0||i==3?4:0),4,16,c);thick(x+20,y+34,x+12,y+24,5,c);break; }
}
void mag_draw(void){
    char b[96]; int ust=msec-5; if(ust>NMAG-11)ust=NMAG-11; if(ust<0)ust=0;
    for(int r=0;r<11;r++){ int i=r+ust,tl,n,t=satir(i,&n),d=durum(i,&tl),Y=54+r*17,on=i==msec; u32 c=d==1?C_KICK:d==2?RGB(255,140,200):tl<=sv.para?C_YEL:C_DIM;
        rect(10,Y,300,16,on?RGB(48,56,64):i&1?RGB(18,21,24):RGB(24,27,31)); rect(10,Y,2,16,t==0?RGB(120,200,255):t==1?RGB(255,160,90):RGB(200,150,255));
        text(18,Y+5,t==0?EK[n].k[sv.ekip[n]+(d!=1)]:t==1?KIY_AD[n]:AKS_AD[n],on?C_WHITE:RGB(200,200,210),1);
        if(d==0)snprintf(b,sizeof b,"%d TL",tl); else if(d==2)snprintf(b,sizeof b,"ÖDÜL"); else snprintf(b,sizeof b,t==0?"TAMAM":(t==1?sv.fit:sv.aks)==n?"ÜSTÜNDE":"SENDE"); text_r(304,Y+5,b,c,1); }
    rect(313,54,2,187,RGB(24,27,31)); rect(313,54+ust*187/NMAG,2,11*187/NMAG,C_KICK);
    int tl,n,t=satir(msec,&n),d=durum(msec,&tl); rect(320,54,150,187,RGB(22,25,28)); rect(320,54,150,92,RGB(44,50,76));
    if(t==0){ int k=sv.ekip[n]+(d!=1); simge(n,k,363,68); text_c(395,152,EK[n].ad,C_WHITE,1); for(int q=0;q<3;q++){rect(372+q*16,164,13,4,q<sv.ekip[n]?C_KICK:RGB(60,64,72));} text_c(395,176,EK[n].et[0],C_DIM,1);text_c(395,188,EK[n].et[1],C_YEL,1); }
    else { Look k=genc(); int*p=t==1?&sv.fit:&sv.aks,e=*p,rn=sv.renk; *p=n; if(t==1)sv.renk=0; k=genc(); *p=e;sv.renk=rn; clip(320,54,150,92);person(395,172,3,1,P_STAND,T,k);clip_off(); text_c(395,152,t==1?KIY_AD[n]:AKS_AD[n],C_WHITE,1);text_c(395,164,t==1?"KIYAFET":"AKSESUAR",C_DIM,1); }
    if(d==2){ int q=odul_kim(t==0?OE_(n):t==1?OK_(n):OA_(n)); text_c(395,204,"SATILIK DEĞİL, ÖDÜL:",RGB(255,140,200),1);
        if(q>=0){ text_c(395,216,BAS[q].ad,C_YEL,1);text_c(395,228,BAS[q].ne,C_WHITE,1); } else text_c(395,218,n==FIT_HAWAII?"2 KEZ KAÇ":n==FIT_BATIK?"1000 METRE SÜR":"2000 METRE SÜR",C_WHITE,1); }
    else if(muyt>0)text_c(395,212,muy,C_YEL,1);
    else if(d==0){ snprintf(b,sizeof b,"{X} AL: %d TL",tl);text_c(395,212,b,tl<=sv.para?C_KICK:C_DIM,1); } else text_c(395,212,t==0?"SON KADEMEDESİN":(t==1?sv.fit:sv.aks)==n?"{X} ÇIKAR":"{X} GİY",C_KICK,1);
}
