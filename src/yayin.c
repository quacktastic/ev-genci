// Canli yayin arcade: Genc mutfakta yayinda, bulasikcilarin basinda. X bagir, O onayla, Ucgen gul, Kare banla, Yukari kontrol.
#include "game.h"
#include <stdio.h>
#include <string.h>
#define YN 4                 // evye sayisi
#define YSAG 370             // mutfagin sag siniri; sagi kamera ve sohbet
#define YSX(i) (50+(i)*90)   // evyenin ortasi
#ifndef ART0                 // pas hizi: baslangic ve tur basina artis
#define ART0 .22f
#define ARTK .045f
#endif
#define YZ 258               // gencin bastigi yer
int yy_score,yy_tur,yy_haha,yy_ban,yy_maxk; const char*yy_why;
enum { Y_YIKA,Y_KAYTAR,Y_GOSTER,Y_KUS };                    // calisiyor, kaytariyor, tabak gosteriyor, kustu
enum { E_YOK,E_DENETIM,E_HEDIYE,E_SU,E_KAPIS };
static struct { int st,t,tur,kirli,sd,bt,hiz; float pas; const char*b; } ys[YN];
static float yx,yv,ymet; static int ydir,ytm,ycan,ykombo,yson,yend,ykont,yinv;
static const char*ysoz; static int ysozt,ybag; static const char*ybuyuk; static int ybuyukt; static u32 ybuyukc;
static int yal,yalt,yalmax,yalnext; static const char*yalm;    // sohbet uyarisi: 1 saka, 2 troll
static int yha,yhan;                                          // gulme krizi: sure, HA sayisi
static int ev,evt,evw,evnext,evs,evd,evn,evprev,evbag; static float evb; static int evq[6],evk,evsd,evgeri,evger;
static struct{int on,t;float x,y,v;}yh[14];
static struct{const char*n,*m;u32 c;}yc[8];

// Ilk satirlar yayinlardan bilinen replikler
static const char*const BAGIR[]={"YIKA BULAŞIKLARI!","KAYTARMAK YOK!","İYİ TEMİZLE HA!","KONTROLE GELCEM!","BULAŞIKLAR BİTTİ Mİ?","BEKLEMEKTEN PAS TUTACAK ORASI!","PAS TUTACAK ORASI PAS!","YIKA YIKA YIKA!","YIKAYINCA HABER VER!","ORAYA BURAYA GİTMEK YOK!"};
static const char*const KIRLI[]={"OLMAMIŞ BU, TEKRAR!","BU NE? PAS TUTMUŞ!","İYİ TEMİZLE HA!","BİR DAHA YIKA!"};
static const char*const ONAY[]={"EH, İDARE EDER.","DUR BAKAYIM... OLMUŞ!","BU KADAR YETERLİ!","GERÇİ KARIK ÇARIK YANİ."};
static const char*const LAF[]={"BULAŞIKLAR YIKANDI MI?","BULAŞIKLAR BİTTİ Mİ BİTTİ Mİ?","MEKANIMA HOŞ GELDİNİZ!","KONTROLE GELCEM HA!","VOLTA ATIYORUM BURADA BEN!","HABERİM OLUYOR HA!"};
static const char*const SAKA[]={"SÜNGER BOB MU BU?","TABAK GİBİ YAYIN","KÖPÜK AJANSI BURASI","ÇATAL MATAL KAÇ?","KEPÇE KULAK GELDİ","TAVA GELMİŞSİN ABİ"};
static const char*const TROLL[]={"YAYIN ÇOK SIKICI","SAKALI KES ARTIK","KAPAT ŞU YAYINI","TAKİPTEN ÇIKTIM","BU MU KOMİK YANİ","SAHTE BULAŞIK BU"};
static const char*const SOHBET[]={"PAS TUTTU PAS","YIKASANA KARDEŞ","AJSJAJSJ","KONTROLE GEL ABİ","KÖPÜĞÜ AZ KOYMUŞ","BEN YIKADIM GELDİM","HAHA ÇOK KOMİK","BİTTİ Mİ BİTTİ Mİ","HELAL ABİME","ÜÇÜNCÜ KAYTARIYOR","TABAK PARLIYOR","ANNEM DE İZLİYOR"};
static const char*const AD[]={"DÖNERCİ 34","GECE KUŞU","ÇAYCI HASAN","SİMİTÇİ 06","ANONİM","KRAL İZLEYİCİ","KÖPÜKÇÜ","PASLI KAŞIK"};
#define YSEC(a) a[rnd()%(sizeof a/sizeof*a)]

static int ycarp(void){ int m=1+ykombo/4; return m>8?8:m; }
static void ysohbet(const char*m){ memmove(yc,yc+1,sizeof yc-sizeof*yc); static const u32 C[]={RGB(120,200,255),RGB(255,214,80),RGB(255,140,200),RGB(150,240,130),RGB(255,160,90)}; yc[7].n=YSEC(AD);yc[7].m=m;yc[7].c=C[rnd()%5]; }
static void ysoyle(const char*s,int ses){ ysoz=s;ysozt=80;speak(s,ses);yson=0; }
static void yyazi(const char*s,u32 c,int t){ ybuyuk=s;ybuyukc=c;ybuyukt=t; }
static void ypuan(int x,int y,int p,const char*s){ p=p*ycarp()*(100+ekip_yuzde(E_ELD))/100;yy_score+=p;ykombo++; if(ycarp()>yy_maxk)yy_maxk=ycarp(); ymet+=6; if(ymet>100)ymet=100; pop_add(x,y,C_YEL,"%s +%d",s,p); }
static void yboz(int x,int y,const char*s){ if(ykombo>7)pop_add(180,120,C_RED,"KOMBO BİTTİ"); ykombo=0;pop_add(x,y,C_RED,"%s",s);sfx(SFX_BAD);live_event(CH_BAD,4); }
static void ybalon(int i,const char*s,int t){ ys[i].b=s;ys[i].bt=t; }
static void yyika(int i,int hizli){ int a=250-yy_tur*13; if(a<90)a=90; ys[i].st=Y_YIKA;ys[i].t=rr(a/2,a)+(hizli?60:0);ys[i].hiz=hizli?90:0; }
static void ykaytar(int i){ ys[i].st=Y_KAYTAR;ys[i].t=0;ys[i].tur=rr(0,3);ys[i].b=0;ys[i].bt=0; }
static void ygoster(int i){ ys[i].st=Y_GOSTER;ys[i].t=330-(yy_tur>9?9:yy_tur)*14;ys[i].kirli=rnd()%100<48;ys[i].sd=(int)(rnd()&255);ybalon(i,"BİTTİ ABİ!",60);sfx(SFX_COIN); }
static void ycanla(const char*w){ ycan--;shake=16;sfx(SFX_BIG);cam_mood(FC_HIT,80);live_event(CH_BAD,14);yy_why=w; if(ycan<=0){yend=150;sfx(SFX_LOSE);music(0);yyazi("YAYIN KAPANDI!",C_RED,150);} }
static int ybos(void){ return ev==E_YOK||(ev==E_SU&&evw<=0); }     // evyelerin isledigi zamanlar

void yayin_start(void){
    memset(ys,0,sizeof ys);memset(yh,0,sizeof yh);memset(yc,0,sizeof yc);
    yy_score=yy_haha=yy_ban=0;yy_maxk=1;yy_tur=1;yy_why="";ycan=3;yx=YSX(1);yv=0;ydir=1;ytm=ykombo=yson=yend=ykont=yinv=0;ymet=0;
    ybag=yal=yha=0;yalnext=60*14;ev=E_YOK;evnext=60*24;evprev=0;ybuyukt=0;evbag=0;
    fx_reset();live_reset(); for(int i=0;i<5;i++)ysohbet(YSEC(SOHBET));
    for(int i=0;i<YN;i++){yyika(i,0);ys[i].pas=8;ys[i].t=100+((i*2+1)%YN)*130;}
    ysoyle("BULAŞIKLAR YIKANDI MI?",0);yyazi("BULAŞIK YAYINI BAŞLADI!",C_KICK,100);music(6);
}
static void ybagir(void){
    int i=-1; for(int k=0;k<YN;k++)if(yx>YSX(k)-46&&yx<YSX(k)+46)i=k;
    if(i<0)return;
    ybag=16;cam_mood(FC_KIZGIN,45); int X=YSX(i),Y=72;
    if(ys[i].st==Y_KAYTAR){ int cabuk=ys[i].t<75; ysoyle(YSEC(BAGIR),1); ypuan(X,Y,cabuk?80:50,cabuk?"ANINDA!":"KALDIRDIN"); ys[i].pas-=cabuk?16:9; yyika(i,1);ybalon(i,(rnd()&1)?"TAMAM ABİ!":"YIKIYORUM!",45);burst(X,140,10,RGB(210,236,255));shake=4;sfx(SFX_HIT);live_event(CH_GOOD,5); }
    else if(ys[i].st==Y_GOSTER){ if(ys[i].kirli){ ysoyle(YSEC(KIRLI),1);ypuan(X,Y,70,"KİRLİYİ YAKALADIN");ys[i].pas-=8;yyika(i,1);sfx(SFX_HIT);live_event(CH_GOOD,6); }
        else { ysoyle("TEMİZSE TEMİZ, BANA NE!",0);yboz(X,Y,"TEMİZDİ O!");ys[i].st=Y_KUS;ys[i].t=130;ybalon(i,"BEN YIKAMIYORUM!",80); } }
    else if(ys[i].st==Y_YIKA&&!ys[i].hiz){ ysoyle(YSEC(BAGIR),1);yboz(X,Y,"ZATEN YIKIYORDU");ys[i].st=Y_KUS;ys[i].t=80;ybalon(i,"YIKIYORUM YA!",70); }
    else { sfx(SFX_BLOCK); }
    if(ys[i].pas<0)ys[i].pas=0;
}
static void yonay(void){
    int i=-1; for(int k=0;k<YN;k++)if(yx>YSX(k)-46&&yx<YSX(k)+46)i=k;
    if(i<0||ys[i].st!=Y_GOSTER){ sfx(SFX_BLOCK);return; }
    int X=YSX(i),Y=72;
    if(!ys[i].kirli){ ysoyle(YSEC(ONAY),0);ypuan(X,Y,90,"TEMİZ");ys[i].pas-=20; if(ys[i].pas<0)ys[i].pas=0; burst(X,86,14,C_WHITE);sfx(SFX_WIN);cam_mood(FC_HAPPY,50);live_event(CH_GOOD,8);yyika(i,0);ybalon(i,(rnd()&1)?"SAĞ OL YOK MU?":"BİR DE BEĞENMEZ!",55); }
    else { ysoyle("YAKIŞTIRAMADIM SANA!",1);yboz(X,Y,"KİRLİ ÇIKTI!");ys[i].pas+=22;cam_mood(FC_HIT,40);ykaytar(i); }
}
static void ygul(void){              // Ucgen: saka varsa gul, kriz surerken basmaya devam et
    if(yha>0){ yhan++;yy_score+=10*ycarp();pop_add(rr(60,320),rr(70,200),(yhan&1)?C_YEL:RGB(255,140,200),"HA!");shake=3;ymet+=1.5f;if(ymet>100)ymet=100;return; }
    if(yal==1){ yy_haha++;yal=0;yha=100;yhan=0;ysoz="HAHA ÇOK KOMİK!!!";ysozt=100;speak("HA HA HA HA HA HA HA HA",2);yyazi("HAHA ÇOK KOMİK!!!",C_YEL,100);ypuan(430,120,100,"GÜLDÜN");ymet+=16;if(ymet>100)ymet=100;cam_mood(FC_GULUS,110);live_event(CH_GOOD,14);ysohbet("AHAHAHA ABİ GÜLDÜ"); }
    else if(yal==2){ yal=0;yboz(430,120,"TROLLE GÜLDÜN");ysohbet("TROLL KAZANDI"); }
}
static void yban(void){
    if(yal==2){ yal=0;yy_ban++;ypuan(430,120,100,"BANLADIN");ymet+=10;if(ymet>100)ymet=100;ysoyle((rnd()&1)?"YA SUS LAN SUS!":"HADİ GÜLE GÜLE!",1);sfx(SFX_BIG);shake=6;cam_mood(FC_KIZGIN,50);live_event(CH_GOOD,8);ysohbet("BAN GELDİ BAN"); }
    else if(yal==1){ yal=0;yboz(430,120,"ŞAKACIYI BANLADIN");ysohbet("ADAM ŞAKA YAPTI YA"); }
}
// ---- Yayin olaylari ----
static void evgir(void){
    int e; do e=rr(1,4); while(e==evprev); if(!evprev)e=E_DENETIM; ev=evprev=e;evw=110;evs=0;evn=0;evger=0;evgeri=0;yal=0;evbag=0;
    static const char*const N[]={"","KONTROLE GELDİM!","HEDİYE YAĞMURU!","SULAR KESİLDİ!","YAYIN KAPIŞMASI!"}; yyazi(N[e],e==E_SU?C_RED:C_KICK,110);sfx(SFX_BELL);
    if(e==E_DENETIM){evt=9;evd=(int)(rnd()%100<50);evsd=(int)(rnd()&255);evk=110-(yy_tur>8?8:yy_tur)*6;speak("KONTROLE GELDİM! BULAŞIKLAR BİTTİ Mİ?",1);}
    if(e==E_HEDIYE){evt=60*9;memset(yh,0,sizeof yh);}
    if(e==E_SU){evt=0;evb=0;}
    if(e==E_KAPIS){evt=60*10;evb=50;for(int i=0;i<6;i++)evq[i]=rr(0,3);evk=0;}
}
static void evcik(int iyi,const char*s,int odul){
    if(iyi){ int p=odul*(1+yy_tur/2);yy_score+=p;pop_add(185,150,C_YEL,"BONUS +%d",p);sfx(SFX_WIN);cam_mood(FC_HAPPY,90);live_event(CH_GOOD,25);ymet+=25;if(ymet>100)ymet=100; } else { sfx(SFX_BAD);live_event(CH_BAD,8);cam_mood(FC_HIT,50); }
    yyazi(s,iyi?C_KICK:C_RED,90);ev=E_YOK;yy_tur++;evnext=ytm+60*20;yalnext=ytm+rr(200,380);
}
static void denetim(void){
    if(evgeri>0){ if(--evgeri==0){ if(--evt<=0){ int tam=evs==9; if(tam&&ycan<3){ycan++;pop_add(60,60,C_RED,"+1 CAN");} evcik(evs>=7,tam?"HEPSİ TERTEMİZ!":evs>=7?"GEÇER NOT!":"MUTFAK REZALET!",300+evs*20); if(evs<7)for(int i=0;i<YN;i++)ys[i].pas+=10; return; }
            evd=rnd()%100<50;evsd=(int)(rnd()&255);evk=110-(yy_tur>8?8:yy_tur)*6; } return; }
    int c=-1; if(in.pressed&B_X)c=1; else if(in.pressed&B_O)c=0; else if(--evk<=0)c=2;
    if(c<0)return;
    evger=c==evd?1:-1; if(evger>0){evs++;yy_score+=60*ycarp();ykombo++;sfx(SFX_COIN);burst(185,150,12,c?RGB(190,110,60):C_WHITE);if(c)ybag=12;} else {ykombo=0;sfx(SFX_BAD);shake=6;}
    evgeri=20;
}
static void hediye(void){
    evt--; if(evt>50&&evt%(yy_tur>4?13:17)==0)for(int i=0;i<14;i++)if(!yh[i].on){ yh[i].on=1;yh[i].t=rnd()%100<26?4:rr(0,3);yh[i].x=rr(24,YSAG-24);yh[i].y=20;yh[i].v=1.7f+rf()*1.1f+yy_tur*.05f;break; }
    for(int i=0;i<14;i++)if(yh[i].on){ yh[i].y+=yh[i].v; float dx=yh[i].x-yx;
        if(yh[i].y>YZ-62&&yh[i].y<YZ-6&&dx>-22&&dx<22){ yh[i].on=0; if(yh[i].t==4){yboz((int)yx,170,"KİRLİ TABAK!");shake=6;evs-=2;if(evs<0)evs=0;} else { static const int P[]={30,40,60,100}; evs++;yy_score+=P[yh[i].t]*ycarp();pop_add((int)yx,176,C_YEL,"+%d",P[yh[i].t]*ycarp());sfx(SFX_COIN);burst((int)yh[i].x,(int)yh[i].y,6,RGB(255,120,180)); if(evs%6==0){ykombo+=2;ysoyle((rnd()&1)?"GÖZÜN MÜ AÇILDI? PARALAR AKIYOR!":"BU KADAR MI? CİMRİLER!",0);} } }
        else if(yh[i].y>YZ){ yh[i].on=0; if(yh[i].t==4)sfx(SFX_BLOCK); } }
    if(evt<=0)evcik(evs>=8,evs>=8?"HEDİYELER YAĞDI!":"HEDİYE KAÇTI!",evs*25);
}
static void sular(void){               // en soldaki vanaya kos, X'e abanip ac
    evt++; for(int i=0;i<YN;i++)ys[i].pas+=.05f;
    if(yx<34&&(in.pressed&B_X)){ evb+=9;sfx(SFX_HIT);burst(14,196,5,RGB(120,200,255));cam_mood(FC_KIZGIN,20); }
    else if(evb>0)evb-=.12f;
    if(evb>=100){ burst(14,190,30,RGB(120,200,255));shake=8; for(int i=0;i<YN;i++){ys[i].pas-=12;if(ys[i].pas<0)ys[i].pas=0;yyika(i,1);} ysoyle("SU GELDİ, YIKA!",1);evcik(1,"SU GELDİ!",evt<360?350:180); }
    else if(evt>60*14){ for(int i=0;i<YN;i++)ykaytar(i); evcik(0,"SUYU GEÇ AÇTIN!",0); }
}
static void kapisma(void){
    evt--; evb-=.13f+yy_tur*.012f; static const int B4[]={B_X,B_O,B_S,B_T}; int p=in.pressed&(B_X|B_O|B_S|B_T); if(evbag>0)evbag--; if(evbag<0)evbag++;
    if(p){ if(p==B4[evq[0]]){ evb+=5.2f;evn++;memmove(evq,evq+1,sizeof evq-sizeof*evq);evq[5]=rr(0,3);sfx(SFX_EAT);evbag=8;yy_score+=15*ycarp(); if(evn%8==0){speak("HA HA HA HA",2);cam_mood(FC_GULUS,40);ykombo++;} } else { evb-=7;sfx(SFX_BAD);evbag=-12;shake=4; } }
    if(evb<0)evb=0; if(evb>100)evb=100;
    if(evt<=0||evb>=100||evb<=0){ int k=evb>=50; if(k&&ycan<3){ycan++;pop_add(60,60,C_RED,"+1 CAN");} else if(!k)for(int i=0;i<YN;i++)ys[i].pas+=14;
        if(k)ysoyle("KAYBEDEN BULAŞIK YIKAR!",1); evcik(k,k?"KAPIŞMAYI ALDIN!":"KAPIŞMA GİTTİ!",450); }
}
int yayin_update(void){
    live_tick();fx_tick();ytm++; if(ysozt>0)ysozt--; if(ybuyukt>0)ybuyukt--; if(ybag>0)ybag--; if(yha>0)yha--;
    for(int i=0;i<YN;i++){ if(ys[i].bt>0)ys[i].bt--; if(ys[i].pas<0)ys[i].pas=0; }
    if(yend)return --yend==0?LOST:RUNNING;
    if(ytm%(yha?18:75)==0)ysohbet(yha?((rnd()&1)?"HAHAHAHA":"AHAHA ÇOK KOMİK"):YSEC(SOHBET));
    // yurume: evyelere hafif yapisir
    { int d=0; if((in.held&B_LEFT)||in.lx<-50)d=-1; if((in.held&B_RIGHT)||in.lx>50)d=1; if(ev==E_KAPIS||ev==E_DENETIM)d=0;
      yv+=(d*4.7f-yv)*.35f; yx+=yv; if(d)ydir=d; if(yx<18){yx=18;yv=0;} if(yx>YSAG-22){yx=YSAG-22;yv=0;}
      if(!d&&ybos())for(int i=0;i<YN;i++){ float a=YSX(i)-yx; if(a>-46&&a<46&&(ev!=E_SU||yx>40))yx+=a*.06f; } }
    if(ev&&evw>0){ evw--; return RUNNING; }
    if(ev==E_DENETIM){denetim();return RUNNING;}
    if(ev==E_HEDIYE){hediye();return RUNNING;}
    if(ev==E_KAPIS){kapisma();return RUNNING;}
    if(ev==E_SU){ sular(); if(ev!=E_SU)return RUNNING; }
    else {
        if(in.pressed&B_X)ybagir(); else if(in.pressed&B_O)yonay();
        if((in.pressed&B_UP)&&ymet>=100){ ymet=0;ykont=60*6;yyazi("KONTROLE GELİYORUM!!!",C_YEL,110);speak("KONTROLE GELİYORUM!",1);ysoz="KAYTARMAK YOK!";ysozt=100;shake=14;sfx(SFX_BIG);cam_mood(FC_KIZGIN,110);live_event(CH_GOOD,20);
            for(int i=0;i<YN;i++){ ypuan(YSX(i),72,40,"HAZIR OL");yyika(i,1);ys[i].hiz=60*6;ys[i].t+=60*5;ybalon(i,"GELİYOR!",70); } ymet=0; }
        // sohbetten gelen
        if(yal){ if(--yalt<=0){ if(yal==1)ysohbet("ŞAKAMA GÜLMEDİ"); else { ysohbet("TROLL ÇOĞALIYOR");ymet-=15;if(ymet<0)ymet=0; } live_event(CH_BAD,yal==1?3:7);yal=0; } }
        else if(ytm>=yalnext&&!yha&&evnext-ytm>120){ yal=rnd()%100<58?1:2;yalm=yal==1?YSEC(SAKA):YSEC(TROLL);yalmax=yalt=270-(yy_tur>8?8:yy_tur)*12;yalnext=ytm+rr(420,700);sfx(SFX_BELL); }
        if(ytm>=evnext&&!yha){ evgir();return RUNNING; }
    }
    if(in.pressed&B_T)ygul(); else if(in.pressed&B_S)yban();
    if(++yson>60*6&&!yha)ysoyle(YSEC(LAF),0);
    // bulasikcilar
    if(ykont>0)ykont--; float art=(ART0+(yy_tur>20?20:yy_tur)*ARTK)*zf(.65f,1.4f);
    for(int i=0;i<YN;i++){ if(ys[i].hiz>0)ys[i].hiz--;
        switch(ys[i].st){
        case Y_YIKA: if(ev==E_SU)break; ys[i].pas-=ys[i].hiz?.07f:.015f; if(--ys[i].t<=0){ if(rnd()%100<46)ygoster(i); else ykaytar(i); } break;
        case Y_KAYTAR: ys[i].t++; ys[i].pas+=art*(ytm<60*20?.7f:1); break;
        case Y_GOSTER: ys[i].pas+=art*.25f; if(--ys[i].t<=0){ ybalon(i,"BAKMADIN BİLE...",70);ys[i].pas+=8;ykaytar(i); } break;
        case Y_KUS: ys[i].pas+=art*.5f; if(--ys[i].t<=0)yyika(i,0); break; }
        if(ys[i].pas<0)ys[i].pas=0;
        if(ys[i].pas>=100){ ys[i].pas=30;yyika(i,1);ys[i].hiz=150;ykombo=0;burst(YSX(i),150,30,RGB(196,100,44));pop_add(YSX(i),110,C_RED,"PAS TUTTU!");ysoyle("PAS TUTTU ORASI PAS!",1);ycanla("BULAŞIKLAR PAS TUTTU");if(yend)return RUNNING; } }
    return RUNNING;
}

// ---- Cizim ----
static void tabak(int x,int y,int r,int kir,int sd){          // kir: leke sayisi
    disc(x,y,r+1,C_INK);disc(x,y,r,C_WHITE);disc(x,y,r*3/4,RGB(206,214,228));disc(x,y,r*3/4-1,RGB(236,240,248));
    for(int i=0;i<kir;i++){ uint32_t h=(uint32_t)(sd*31+i*977+5)*2654435761u; h^=h>>15; float a=(float)(h%628)/100.f; int d=r*2/10+(int)(h>>10)%(r*4/10+1),q=r/5+(int)(h>>18)%2; disc(x+(int)(cosf(a)*d),y+(int)(sinf(a)*d),q,RGB(150,78,34));disc(x+(int)(cosf(a)*d)-1,y+(int)(sinf(a)*d)-1,q*2/3,RGB(196,108,48)); }
    if(!kir){ int p=T/6%8; rect(x-r/2,y-r/2,r/4+1,2,C_WHITE); if(p<4){ int l=p<2?p+2:5-p; rect(x+r/2-l,y-r/2,l*2+1,1,RGB(120,210,255));rect(x+r/2,y-r/2-l,1,l*2+1,RGB(120,210,255)); } }
}
static int leke(int sd){ int n=yy_tur<3?4:yy_tur<6?3:2; return n+(sd&1); }
static void balon(int x,int y,const char*s,u32 c,u32 tc){ int w=text_w(s,1)+10; if(x-w/2<3)x=3+w/2; if(x+w/2>YSAG-3)x=YSAG-3-w/2; rect(x-w/2-1,y-1,w+2,15,C_INK);rect(x-w/2,y,w,13,c);rect(x-3,y+13,6,3,c); 
    // golgesiz okunur metin yerine koyu zeminli kutu
    text_c(x,y+3,s,tc,1); }
static Look bulasikci(int i){ static const Look L[YN]={ {RGB(236,190,152),RGB(60,40,32),RGB(70,150,190),RGB(50,52,74),RGB(30,30,36),0,0},{RGB(214,160,120),RGB(34,28,30),RGB(200,110,60),RGB(50,52,74),RGB(30,30,36),0,0},{RGB(244,204,168),RGB(150,90,50),RGB(170,90,170),RGB(50,52,74),RGB(30,30,36),F_LONG,0},{RGB(198,146,108),RGB(150,150,158),RGB(90,160,90),RGB(50,52,74),RGB(30,30,36),0,0}}; return L[i]; }
static void evye(int i){
    int x=YSX(i),k=T+i*37; Look l=bulasikci(i); int su=!(ev==E_SU);
    int uyu=ys[i].st==Y_KAYTAR&&ys[i].tur==1, tit=ys[i].hiz&&ys[i].st==Y_YIKA?(T/2&1):0;
    person(x-6+tit,uyu?180:172,2,1,ys[i].st==Y_KAYTAR&&ys[i].tur==3?P_EAT:P_STAND,k,l);
    // onluk
    int g=uyu?8:0; rect(x-10+tit,142+g,18,16,RGB(236,238,244));rect(x-6+tit,138+g,3,5,RGB(236,238,244));rect(x+3+tit,138+g,3,5,RGB(236,238,244));
    if(ys[i].st==Y_KAYTAR){
        if(ys[i].tur==0){ rect(x+10,130,8,12,C_INK);rect(x+11,131,6,9,(T/20&1)?RGB(120,220,255):RGB(255,160,220));rect(x+4,138,8,4,l.skin); }
        if(uyu)for(int q=0;q<3;q++){ int f=(T/2+q*22)%66; if(f<56)text(x+12+f/4,126-f/2,q&1?"Z":"z",RGB(170,200,255),1); }
        if(ys[i].tur==2){ for(int q=0;q<6;q++)disc(x-14+q*4,108-(q%3)*3,4,C_WHITE);disc(x-2,99,5,C_WHITE);disc(x+6,136,4,C_WHITE);disc(x+1,138,4,C_WHITE); for(int q=0;q<3;q++){int f=(T+q*30)%90;disc(x+18+q*4,130-f/2,2,RGB(200,232,255));} }
        int c=ys[i].t>300&&(T/8&1); rect(x+26,104,11,15,C_INK);rect(x+27,105,9,13,c?C_WHITE:C_RED);rect(x+30,107,3,6,c?C_RED:C_WHITE);rect(x+30,115,3,2,c?C_RED:C_WHITE);
    }
    if(ys[i].st==Y_KUS){ rect(x-4,118,4,1,C_INK);rect(x+2,118,4,1,C_INK);text(x+20,108,"HIH!",RGB(255,170,120),1); }
    // tezgah ve evye
    rect(x-44,157,88,34,RGB(120,130,150));rect(x-44,157,88,4,RGB(206,214,228));rect(x-44,161,88,1,C_INK);rect(x-43,163,86,27,RGB(92,100,122));rect(x+43,157,1,34,C_INK);
    rect(x-16,155,34,6,RGB(56,62,82)); rect(x+12,143,3,14,RGB(200,206,218));rect(x+4,143,11,3,RGB(200,206,218)); if(su&&ys[i].st==Y_YIKA)rect(x+4,146,2,10,(T/3&1)?RGB(150,214,250):RGB(200,236,255));
    if(ys[i].st==Y_YIKA&&su){ for(int q=0;q<5;q++)disc(x-12+q*6,155-((T/4+q*3)%4),3,C_WHITE); tabak(x-3+((T/(ys[i].hiz?2:5)&1)?3:0),150,6,(int)(ys[i].pas/40),i); }
    { int n=1+(int)(ys[i].pas/9); for(int q=0;q<n;q++){ int yk=155-q*3; oval(x-32+(q%3)-1,yk,10,2,C_INK);oval(x-32+(q%3)-1,yk-1,10,2,q*9<ys[i].pas-20?RGB(206,150,104):RGB(232,234,240)); } }          // kirli kule: pas arttikca buyur
    for(int q=0;q<4;q++)rect(x+24+q*4,148,2,9,RGB(236,240,248));
    { int p=(int)ys[i].pas; if(p>100)p=100; u32 c=p>72?((T/6&1)?C_WHITE:C_RED):p>45?RGB(240,150,50):C_KICK; text(x-40,168,"PAS",p>72?C_RED:C_WHITE,1);rect(x-18,168,56,8,C_INK);rect(x-17,169,p*54/100,6,c); }
    if(ys[i].st==Y_GOSTER){ int y=88+(T/10&1); rect(x-3,104,5,34,l.skin); tabak(x,y,15,ys[i].kirli?leke(ys[i].sd):0,ys[i].sd); int m=330-(yy_tur>9?9:yy_tur)*14; rect(x-16,y-22,32,3,C_INK);rect(x-16,y-22,32*ys[i].t/m,3,C_YEL); }
    else if(ys[i].bt>0&&ys[i].b)balon(x,86,ys[i].b,RGB(60,64,92),C_WHITE);
    if(ys[i].st==Y_GOSTER&&ys[i].bt>0&&ys[i].b)text_c(x,56,ys[i].b,C_WHITE,1);
}
static void yhediye(int t,int x,int y){
    if(t==0){ rect(x,y,2,9,RGB(50,160,70));disc(x+1,y-2,5,RGB(230,40,70));disc(x,y-3,2,RGB(255,130,150)); }
    else if(t==1){ u32 c=RGB(255,80,140); disc(x-3,y-2,4,c);disc(x+4,y-2,4,c);for(int i=0;i<7;i++)rect(x-6+i,y+i,14-i*2,1,c);rect(x-4,y-4,2,2,C_WHITE); }
    else if(t==2){ disc(x,y,7,RGB(150,86,32));disc(x,y,5,RGB(214,140,60));disc(x,y,2,RGB(120,80,60)); }
    else if(t==3){ rect(x-8,y,17,6,C_YEL);for(int i=0;i<3;i++){rect(x-8+i*7,y-6,3,6,C_YEL);disc(x-7+i*7,y-7,2,RGB(230,60,80));}rect(x-8,y+4,17,2,RGB(200,140,30)); }
    else tabak(x,y,8,4,x&15);
}
static void ysag(void){                      // sag sutun: kamera, uyari, sohbet
    rect(YSAG,17,W-YSAG,H-17,RGB(20,18,34));rect(YSAG,17,1,H-17,RGB(70,62,104));
    facecam(20,yend?FC_HIT:yha?FC_GULUS:ycan==1?FC_PANIC:FC_CALM,255);
    rect(374,20,26,64,RGB(32,28,52)); for(int i=0;i<3;i++){ int y=26+i*19; u32 c=i<ycan?RGB(236,60,80):RGB(64,56,84); disc(383,y+3,4,c);disc(391,y+3,4,c);for(int q=0;q<8;q++)rect(379+q,y+5+q,17-q*2,1,c); }
    if(yal){ int s=yalt*102/yalmax,saka=yal==1; u32 c=yy_tur>4?RGB(120,200,255):saka?C_YEL:C_RED; rect(372,87,106,42,(T/8&1)?c:C_WHITE);rect(374,89,102,38,RGB(34,28,58)); text_c(425,92,yy_tur>4?"YENİ MESAJ":saka?"ŞAKA GELDİ!":"TROLL GELDİ!",c,1); text_c(425,103,yalm,C_WHITE,1); text_c(425,114,yy_tur>4?"{T} GÜL  {S} BAN":saka?"{T} GÜL!":"{S} BANLA!",C_WHITE,1);rect(374,125,s,2,c); }
    else if(yha){ rect(372,87,106,42,RGB(80,50,20));text_c(425,94,"GÜLME KRİZİ!",C_YEL,1);text_c(425,108,"{T}{T}{T} ABAN!",(T/4&1)?C_WHITE:C_YEL,1);rect(374,125,yha*102/100,2,C_YEL); }
    else { rect(372,87,106,42,RGB(28,25,46)); text_c(425,92,"KONTROL",ymet>=100?C_YEL:C_WHITE,1); rect(380,103,90,8,C_INK);rect(381,104,(int)(ymet*.88f),6,ymet>=100?((T/5&1)?C_YEL:C_WHITE):RGB(90,140,240)); text_c(425,115,ymet>=100?"YUKARI: GELİYORUM!":ykont>0?"HERKES YIKIYOR":"DOLUNCA: YUKARI",ymet>=100?C_YEL:C_DIM,1); }
    clip(YSAG+2,132,W-YSAG-2,H-132); for(int i=1;i<8;i++)if(yc[i].m){ int y=134+(i-1)*19; text(374,y,yc[i].n,yc[i].c,1);text(374,y+10,yc[i].m,C_WHITE,1); } clip_off();
}
void yayin_draw(void){
    char b[64];
    // duvar: fayans, raf, tabela, pencere
    rect(0,17,YSAG,140,RGB(150,190,196)); for(int y=17;y<157;y+=14)rect(0,y,YSAG,1,RGB(126,168,176)); for(int r=0;r<10;r++)for(int x=(r&1)*12;x<YSAG;x+=24)rect(x,17+r*14,1,14,RGB(126,168,176));
    rect(0,17,YSAG,24,RGB(24,22,40));
    rect(0,191,YSAG,H-191,RGB(98,82,92)); for(int y=191;y<H;y+=20)for(int x=((y/20)&1)*20;x<YSAG;x+=40)rect(x,y,20,20,RGB(116,98,108)); rect(0,191,YSAG,3,RGB(60,50,62));
    { char m[64]; snprintf(m,sizeof m,"%s MUTFAK",genc_ad()); neon(185,46,m,1); }
    { int a=yy_tur; (void)a; for(int i=0;i<3;i++){ int x=92+i*90; rect(x-1,64,6,26,RGB(120,84,54));disc(x+2,60,5,RGB(180,186,200));disc(x+2,60,3,RGB(110,116,132)); } }
    rect(0,157,YSAG,34,RGB(70,76,96));rect(0,157,YSAG,4,RGB(176,184,200));
    for(int i=0;i<YN;i++)evye(i);
    // vana
    { int a=ev==E_SU; rect(4,160,5,40,RGB(150,110,70)); disc(14,196,11,C_INK);disc(14,196,10,a&&(T/6&1)?C_WHITE:C_RED);disc(14,196,5,RGB(110,30,40)); float w=a?evb*.1f:0; for(int i=0;i<4;i++)rect(14+(int)(cosf(w+i*1.571f)*8)-1,196+(int)(sinf(w+i*1.571f)*8)-1,3,3,RGB(255,190,190));
      if(a&&evw<=0){ rect(30,196,60,9,C_INK);rect(31,197,(int)(evb*.58f),7,RGB(110,190,255)); if(T/12&1)text(yx<34?40:30,209,yx<34?"{X}{X}{X} ÇEVİR!":"< VANAYA KOŞ!",C_YEL,1); } }
    if(ykont>0&&(T/8&1)){ rect_a(0,41,YSAG,4,C_YEL,200);rect_a(0,H-4,YSAG,4,C_YEL,200); }
    // genc, elinde yayin telefonu
    { int X=(int)yx,yur=yv>.6f||yv<-.6f; oval(X,YZ+1,18,3,RGB(66,54,66)); int zip=yha?((T/4&1)?2:0):0; if(yend)person(X,YZ,2,ydir,P_FALL,T,genc()); else { person(X,YZ-zip,2,ydir,yur?P_WALK:P_STAND,T*2,genc());
        int hx=X+ydir*21; rect(ydir>0?X+9:X-19,YZ-31,11,5,RGB(238,184,146));rect(hx-4,YZ-42,8,14,C_INK);rect(hx-3,YZ-41,6,11,RGB(130,220,255));if(T/20&1)rect(hx+2,YZ-45,2,2,C_RED); }
      if(ybag>0)for(int i=-2;i<=2;i++){ int r=30-ybag; line(X+i*7,YZ-74-r/3,X+i*(9+r/3),YZ-80-r,C_YEL); }
      if(ybos()&&!yend)for(int i=0;i<YN;i++)if(yx>YSX(i)-46&&yx<=YSX(i)+45){ int x=YSX(i); rect(x-43,188,86,2,C_YEL); if(yy_tur<3){ const char*s=ys[i].st==Y_KAYTAR?"{X} BAĞIR!":ys[i].st==Y_GOSTER?"{X} KİRLİ  {O} TEMİZ":0; if(s){int w=text_w(s,1);rect_a(x-w/2-4,177,w+8,12,C_INK,200);text_c(x,179,s,C_WHITE,1);} } } }
    if(ev==E_HEDIYE)for(int i=0;i<14;i++)if(yh[i].on)yhediye(yh[i].t,(int)yh[i].x,(int)yh[i].y);
    if(ev==E_DENETIM&&evw<=0){ rect_a(40,58,290,170,C_INK,215);frame(40,58,290,170,C_KICK); snprintf(b,sizeof b,"KONTROL  %d TABAK KALDI",evt);text_c(185,64,b,C_KICK,1); int kay=evgeri?(20-evgeri)*(evger>0?8:0):0; clip(42,74,286,132); tabak(185+kay+(evger<0&&evgeri?(T&2)-1:0),138,46,evd?leke(evsd)-(yy_tur>3):0,evsd); clip_off(); if(evgeri)text_c(185,130,evger>0?"DOĞRU!":"YANLIŞ!",evger>0?C_KICK:C_RED,3); else { int m=110-(yy_tur>8?8:yy_tur)*6; rect(85,194,200*evk/m,5,evk<30?C_RED:C_YEL); }
        text(60,210,"{X} KİRLİ, TEKRAR!",C_WHITE,1);text_r(312,210,"{O} TERTEMİZ",C_WHITE,1); }
    if(ev==E_KAPIS&&evw<=0){ rect_a(30,58,310,176,C_INK,215);frame(30,58,310,176,RGB(255,90,150)); rect(40,70,290,14,RGB(60,110,240));rect(40,70,(int)(evb*2.9f),14,RGB(255,80,140));rect(183,68,3,18,C_WHITE);text(46,74,genc_ad(),C_WHITE,1);text_r(326,74,"RAKİP",C_WHITE,1);
        person(76,170,2,1,(T/8&1)?P_WALK:P_STAND,T,genc());{Look r={RGB(240,200,164),RGB(230,190,90),RGB(60,110,240),RGB(40,40,60),RGB(30,30,36),F_PHONES,0};person(294,170,2,-1,(T/8&1)?P_STAND:P_WALK,T,r);} snprintf(b,sizeof b,"%d",evt/60+1);text_c(185,96,b,evt<180?C_RED:C_WHITE,3);
        static const char*const K4[]={"{X}","{O}","{S}","{T}"}; for(int i=5;i>=0;i--){ int x=80+i*42; rect(x-(i?12:17),180-(i?0:5),i?24:34,i?24:34,i?RGB(60,54,90):evbag<0?C_RED:evbag>0?C_KICK:C_WHITE);if(!i)rect(x-15,177,30,30,RGB(40,34,66)); text_c(x,i?188:188,K4[evq[i]],C_WHITE,i?1:2); } text_c(185,220,"SIRAYLA HIZLI BAS!",C_YEL,1); }
    // gostergeler
    snprintf(b,sizeof b,"%d",yy_score);text(8,22,b,C_WHITE,2); snprintf(b,sizeof b,"REKOR %d",sv.bestyayin);text(118,22,b,yy_score>sv.bestyayin&&sv.bestyayin?C_KICK:C_DIM,1); snprintf(b,sizeof b,"TUR %d",yy_tur);text(118,32,b,C_WHITE,1);
    if(ycarp()>1){ snprintf(b,sizeof b,"X%d",ycarp());text_r(YSAG-8,21,b,ycarp()>5?RGB(255,110,190):ycarp()>3?C_YEL:C_WHITE,2);text_r(YSAG-40,27,"KOMBO",C_DIM,1); }
    if(ev==E_HEDIYE&&evw<=0){ snprintf(b,sizeof b,"HEDİYE %d/8   %d SN",evs,evt/60+1);text_c(250,27,b,C_YEL,1); }
    fx_draw();
    if(ysozt>0&&ysoz&&!yend&&(ybos()||ev==E_HEDIYE)&&!yha)balon((int)yx,196-15,ysoz,RGB(40,34,66),C_YEL);
    if(ybuyukt>0){ int s=text_w(ybuyuk,3)<350?3:2,n=text_w(ybuyuk,s),z=ybuyukt>90&&(T&2)?1:0; int y=ev&&evw<=0?100:118; rect_a(0,y-8,YSAG,s*7+18,C_INK,195);rect(0,y-8,YSAG,1,ybuyukc);rect(0,y+s*7+9,YSAG,1,ybuyukc);text_c(185+z,y,ybuyuk,ybuyukc,s);(void)n; }
    if(ev&&evw>0){ static const char*const A[]={"","{X} KİRLİ TABAK   {O} TEMİZ TABAK","SAĞA SOLA KOŞ, TOPLA. KİRLİ TABAKTAN KAÇ!","SOLDAKİ VANAYA KOŞ, {X} İLE ÇEVİR!","GÖRDÜĞÜN TUŞA HIZLI BAS!"}; int w=text_w(A[ev],1);rect_a(185-w/2-6,156,w+12,15,C_INK,200);text_c(185,160,A[ev],C_WHITE,1); }
    ysag();live_bar();
}
