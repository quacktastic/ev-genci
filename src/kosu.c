// Yaya kacis: carsida yandan gorunum. Garson arkanda; dolmusa yetis.
#include "game.h"
#include <stdio.h>
#include <string.h>
#define K_GY 238            // yer cizgisi
#define K_PX 176            // oyuncunun ekrandaki yeri
#define K_M 20.f            // metre basina piksel
#define K_GOAL 370
#define K_N 40
enum { OB_KASA,OB_MASA,OB_TAKSI,OB_HALI,OB_CUKUR,OB_KEDI,OB_TEZGAH,OB_SIMIT };
static const int KW[]={28,46,86,26,42,20,58,12},KH[]={26,20,30,0,0,12,0,0};
typedef struct { int on,t,done,c; float x,h; } KOb;       // x: sol kenar (dunya pikseli)
static KOb ko[K_N];
static float kpos,kspd,ky,kvy,kgap,kbr,knext; static int ktm,kdj,kflip,kslide,kinv,kend,kwin,klv,ksay,ktema,ktab,kdur,klast,kcoy,ktut; static const char*ksays;
static struct{int st,t,hi;float x;}kpl;                   // garsonun firlattigi tabak: 1 uyari, 2 ucuyor
static const Look KWAIT={RGB(232,178,140),RGB(30,26,32),RGB(140,34,48),RGB(30,30,40),RGB(20,20,26),F_WAITER,0};

static KOb* kadd(int t,float x,float h){ for(int i=0;i<K_N;i++)if(!ko[i].on){ ko[i]=(KOb){1,t,0,rr(0,9),x,h}; return ko+i; } return 0; }
static void ksay_(const char*s,int t){ ksays=s;ksay=t; }
static void ktl(int p,const char*s){ resto_bill+=p; pop_add(K_PX+10,K_GY-78-(int)ky,C_YEL,"%s +%d TL",s,p); }
static int kscr(float wx){ return K_PX+(int)(wx-kpos); }
static int garson_x(void){ return K_PX-30-(int)(kgap*1.45f); }
#define KDER(a) genc_der(YSOZ(a),W-41,88)
static const char*const KTAK[]={"YA SUS LAN SUS!","KİM KOYDU BUNU LAN?","YAKIŞTIRAMADIM!"},*const KISKA[]={"BİZ OYUNA GELMEYİZ!","BOŞ YAPMA!"},*const KYAK[]={"PAZARTESİ SPORA BAŞLICAM!","BİZİ İYİ KARŞILAMADILAR!"},*const KKAC[]={"ÇOK FENA KEYİFLİYİM ÇOK!","TESCİLLENDİ BABA!"};
static void sendele(float g,const char*s){
    if(kinv||kend)return;
    KDER(KTAK);
    kgap-=(g+1+klv*.8f)*zf(.7f,1.2f);kinv=62;kspd*=.45f;shake=12;ksay_(s,55);burst(K_PX+8,K_GY-30-(int)ky,14,C_RED);sfx(SFX_HIT);sfx(SFX_BAD);cam_mood(FC_HIT,50);live_event(CH_BAD,3);
}
static void dizi(float x,float h,int n){ for(int i=0;i<n;i++)kadd(OB_SIMIT,x+i*24,h+(n>3?26*sinf(3.1416f*i/(n-1)):0)); }
static void kurulum(void){              // siradaki engel
    float x=kpos+W-K_PX+30; int t; do t=rr(0,7); while(t==klast); klast=t;
    float ara=kspd*(66-klv*2+rr(0,26));
    switch(t){
    case 0: kadd(OB_KASA,x,0); dizi(x-46,44,5); break;
    case 1: kadd(OB_MASA,x,0); if(rf()<.5f){kadd(OB_MASA,x+128,0);ara+=110;} dizi(x+8,46,3); break;
    case 2: kadd(OB_TAKSI,x,0); dizi(x+16,56,3); if(rf()<.35f){kadd(OB_KASA,x+160,0);ara+=120;} ara+=50; break;
    case 3: kadd(OB_HALI,x,0); dizi(x-16,10,3); break;
    case 4: kadd(OB_CUKUR,x,0); dizi(x-36,46,5); break;
    case 5: kadd(OB_KEDI,x,0); break;
    case 6: kadd(OB_TEZGAH,x,0); ara-=60; break;
    default:kadd(OB_TEZGAH,x,0); kadd(OB_KASA,x+150,0); ara+=90; break;
    }
    knext=kpos+ara;
}
void kosu_start(int lvl,int turbo){
    memset(ko,0,sizeof ko); kpos=0;kspd=3;ky=kvy=0;kgap=turbo?92:66;kbr=100;ktm=kdj=kflip=kslide=kinv=kend=kwin=kcoy=0;klv=lvl;klast=-1;ktema=rr(0,2);ktab=420;kdur=0;kpl.st=0;ktut=0;
    fx_reset();cam_mood(FC_PANIC,50);ksay_("YAYA KAÇIYORSUN! DOLMUŞA YETİŞ!",130);
    // isinma: her hareketten bir tane, araliklari genis
    dizi(320,10,4);kadd(OB_KASA,560,0);dizi(514,44,5);kadd(OB_HALI,930,0);dizi(910,10,3);kadd(OB_TEZGAH,1260,0);knext=1080;
    { static const int G[][2]={{G_SIMIT,12},{G_HOP,6},{G_DEVIR,2}}; int k=rr(0,2); task_new(G[k][0],G[k][1],26,200+lvl*60); }
    music(4);
}
int kosu_update(void){
    live_tick();fx_tick();ktm++;
    if(ksay>0)ksay--;
    if(kend){ if(kwin&&kend<60)kpos+=0; else if(!kwin){kspd*=.9f;kpos+=kspd;} if(!kwin&&ky>0){ky+=kvy;kvy-=.4f;if(ky<0)ky=0;} return --kend==0?(kwin?WON:LOST):RUNNING; }
    if(kinv>0)kinv--;
    if(kflip>0)kflip--;
    { int r=task_take(); if(r){resto_bill+=r;pop_add(200,110,C_KICK,"BAĞIŞ +%d TL",r);kgap+=12;kbr=100;} }
    float ilerleme=kpos/K_M/K_GOAL; int depar=(in.held&(B_O|B_R))&&kbr>0&&!kinv;
    float top=3.9f+ilerleme*1.1f+klv*.09f+(depar?1.5f:0); kspd+=(top-kspd)*.05f; kpos+=kspd;
    if(depar){ kbr-=.95f*(100-ekip_yuzde(E_AYK))/100; if(kbr<=0)kbr=-25; kgap+=.115f; if(ktm%5==0&&ky<=0)burst(K_PX-8,K_GY-2,1,RGB(210,200,180)); } else { kbr+=.30f; if(kbr>100)kbr=100; }
    kgap-=(.070f+klv*.004f+(kslide&&ky<=0?.10f:0))*zf(.65f,1.25f); if(kgap>100)kgap=100;

    int asagi=(in.held&B_DOWN)||in.ly>70;
    // zemin: kasa, masa ve taksinin ustune cikilabilir
    float zem=0;
    for(int i=0;i<K_N;i++)if(ko[i].on&&ko[i].t<=OB_TAKSI&&ko[i].done!=2&&kpos+8>ko[i].x&&kpos-8<ko[i].x+KW[ko[i].t]){ int h=KH[ko[i].t];
        if(ky>=h-8)zem=h>zem?h:zem; else { ko[i].done=2; sendele(18,ko[i].t==OB_TAKSI?"TAKSİYE TOSLADIN!":ko[i].t==OB_MASA?"MASAYA ÇARPTIN!":"KASAYA TAKILDIN!"); } }
    int yerde=ky<=zem+.01f&&kvy<=0;
    if(yerde){ky=zem;kvy=0;kdj=0;kcoy=6;} else if(kcoy>0)kcoy--;
    if(in.pressed&B_X){ if(kcoy>0){kvy=6.3f;kcoy=0;yerde=0;kslide=0;sfx(SFX_JUMP);} else if(!kdj){kdj=1;kvy=5.5f;kflip=22;sfx(SFX_JUMP);sfx(SFX_THROW);} }
    if(!yerde){ kvy-=.34f; if(!(in.held&B_X)&&kvy>2)kvy-=.35f; if(asagi)kvy-=.55f; ky+=kvy; if(ky<=zem&&kvy<0){ky=zem;kvy=0;burst(K_PX,K_GY-(int)zem,4,RGB(200,190,170));} }
    if(asagi&&ky<=zem+.5f){ if(!kslide)sfx(SFX_THROW); if(kslide<14)kslide=14; } else if(kslide>0)kslide--;

    for(int i=0;i<K_N;i++)if(ko[i].on){ KOb*q=ko+i; float w=KW[q->t]; int icinde=kpos+7>q->x&&kpos-7<q->x+w;
        if(q->x+w<kpos-K_PX-90){q->on=0;continue;}
        switch(q->t){
        case OB_HALI: if(icinde&&!kslide&&!q->done){q->done=2;sendele(17,"HALIYA DOLANDIN!");} break;
        case OB_CUKUR: if(kpos>q->x+6&&kpos<q->x+w-6&&ky<=0&&!q->done){q->done=2;sendele(18,"ÇUKURA BASTIN!");kvy=4.5f;ky=1;} break;
        case OB_KEDI: q->x-=.6f; if(icinde&&ky<11&&!q->done){q->done=2;sfx(SFX_SQUAWK);sendele(9,"KEDİYE BASMA!");} break;
        case OB_TEZGAH: if((in.pressed&B_S)&&!q->done&&kpos>q->x-34&&kpos<q->x+w+26){ q->done=1;kgap+=11;kdur=70;shake=8;burst(kscr(q->x)+30,K_GY-34,22,RGB(255,150,40));ktl(40,"DEVRİLDİ!");sfx(SFX_BIG);cam_mood(FC_HAPPY,80);task_hit(G_DEVIR);live_event(CH_GOOD,14); } break;
        case OB_SIMIT: { float dx=q->x+6-kpos,dy=q->h-(ky+(kslide?10:28)); if(dx>-16&&dx<16&&dy>-32&&dy<32){q->on=0;kbr+=5;resto_bill+=3;kgap+=.35f;sfx(SFX_EAT);burst(K_PX+6,K_GY-(int)q->h,3,C_YEL);task_hit(G_SIMIT);} } break;
        }
        if(q->on&&!q->done&&q->t<=OB_KEDI&&q->x+w<kpos-9){ q->done=1;ktut++;task_hit(G_HOP); if(q->t==OB_TAKSI)ktl(15,"TAKSİYİ AŞTIN"); }
    }
    // garson arada tabak firlatir: yuksekse kay, alcaksa zipla
    if(!kpl.st){ if(ktab>0)ktab--; else { int bos=1; for(int i=0;i<K_N;i++)if(ko[i].on&&ko[i].t<=OB_KEDI&&!ko[i].done&&ko[i].x+KW[ko[i].t]>kpos-10&&ko[i].x<kpos+kspd*105)bos=0; if(bos&&ilerleme<.94f){kpl.st=1;kpl.t=46;kpl.hi=rnd()&1;sfx(SFX_BELL);} } }
    else if(kpl.st==1){ if(--kpl.t<=0){kpl.st=2;kpl.x=garson_x()+20;sfx(SFX_THROW);} }
    else { kpl.x+=5.2f; if(kpl.x>K_PX-9&&kpl.x<K_PX+9){ int vur=kpl.hi?(!kslide&&ky<42):ky<14; if(vur&&!kinv){kpl.st=0;sendele(14,"TABAK KAFANA GELDİ!");ktab=rr(300,460);burst(K_PX,K_GY-(kpl.hi?46:12),12,C_WHITE);} }
        if(kpl.st==2&&kpl.x>K_PX+60){ktl(20,"SIYRILDIN");KDER(KISKA);cam_mood(FC_HAPPY,40);live_event(CH_GOOD,8);kpl.st=3;} if(kpl.x>W+10){kpl.st=0;ktab=rr(280,440)-klv*20;} }
    if(kpos>knext&&(ktab>0||kpl.st>1)&&kpl.st!=1&&ilerleme<.96f)kurulum();
    if(kdur>0)kdur--;
    if(kgap<26&&ktm%40==0)live_event(CH_TENSE,3);
    if(kgap<=0){ kgap=0;kwin=0;kend=110;KDER(KYAK);ksay_("GARSON YAKALADI!",110);shake=14;sfx(SFX_BIG);sfx(SFX_LOSE);music(0);cam_mood(FC_HIT,200);live_event(CH_BAD,10); }
    else if(kpos>=K_GOAL*K_M){ kwin=1;kend=105;KDER(KKAC);ky=0;ksay_("DOLMUŞA ATLADIN!",105);sfx(SFX_WIN);music(0);cam_mood(FC_HAPPY,200);live_event(CH_GOOD,40); }
    return RUNNING;
}

// ---- Cizim ----
static uint32_t khsh(uint32_t a){ a*=2654435761u;a^=a>>15;a*=2246822519u;return a^(a>>13); }
static Look izleyen(uint32_t h){ static const u32 C[]={RGB(200,80,80),RGB(80,120,200),RGB(220,160,70),RGB(150,90,180),RGB(90,160,130)},R[]={RGB(40,28,26),RGB(110,70,40),RGB(150,150,155),RGB(170,110,50)};
    return (Look){h&1?RGB(238,190,155):RGB(205,150,112),R[h>>3&3],C[(h>>5)%5],RGB(50,50,70),RGB(30,30,34),(h>>9)%3?0:F_LONG,0}; }
static void dukkan(int x,uint32_t h,int gece){
    static const char*const AD[]={"MANAV","FIRIN","BAKKAL","BERBER","ÇAY EVİ","KASAP","TERZİ","ÇİÇEKÇİ"};
    static const u32 D[]={RGB(214,150,110),RGB(186,96,82),RGB(224,200,150),RGB(150,170,180),RGB(200,120,140),RGB(168,150,190)},TN[]={RGB(200,50,50),RGB(40,130,90),RGB(50,90,170),RGB(210,130,40)};
    u32 c=D[h%6],cam=gece?RGB(255,226,150):RGB(130,176,198),tn=TN[h>>6&3]; if(gece)c=mix(c,C_INK,130);
    int ust=74+(int)(h>>10)%26; rect(x,ust,132,K_GY-24-ust,c);rect(x,ust,132,3,mix(c,C_WHITE,70));rect(x+129,ust,3,K_GY-24-ust,mix(c,C_INK,80));
    for(int i=0;i<3;i++){ rect(x+14+i*40,ust+12,24,24,mix(c,C_INK,70));rect(x+16+i*40,ust+14,20,20,gece&&(h>>(12+i)&1)?RGB(255,220,120):gece?RGB(44,48,76):RGB(104,140,168)); }
    rect(x+8,146,116,13,mix(tn,C_INK,60));text_c(x+66,149,AD[(h>>16)&7],C_WHITE,1);
    for(int i=0;i<8;i++)rect(x+6+i*15,159,15,11+(i&1)*2,i&1?C_WHITE:tn);
    rect(x+12,172,70,K_GY-24-172,cam);rect(x+88,172,32,K_GY-24-172,mix(c,C_INK,110));rect(x+91,175,26,K_GY-24-175,mix(cam,C_INK,60));rect(x+12,196,70,2,mix(c,C_INK,90));
    for(int i=0;i<5;i++)disc(x+20+i*14,192,5,(h>>i&1)?RGB(236,140,50):(h>>(i+5)&1)?RGB(200,60,60):RGB(110,180,80));
}
static void kobj(const KOb*q){
    int x=kscr(q->x),y=K_GY; if(x>W+10||x<-110)return;
    switch(q->t){
    case OB_KASA: for(int i=0;i<2;i++){ rect(x+i*3-1,y-14-i*13,30-i*6,14,C_INK);rect(x+i*3,y-13-i*13,28-i*6,12,RGB(176,122,70));rect(x+i*3,y-9-i*13,28-i*6,2,RGB(130,84,46)); } for(int i=0;i<3;i++)disc(x+8+i*6,y-29,3,i&1?RGB(210,60,50):RGB(236,150,50)); break;
    case OB_MASA: rect(x+4,y-16,4,16,RGB(86,52,34));rect(x+38,y-16,4,16,RGB(86,52,34));rect(x-1,y-21,48,7,C_INK);rect(x,y-20,46,5,RGB(206,70,66));for(int i=0;i<6;i++)rect(x+i*8,y-20,4,5,C_WHITE);oval(x+14,y-22,6,2,C_WHITE);rect(x+30,y-28,5,8,RGB(200,90,40)); break;
    case OB_TAKSI: rect(x-1,y-21,88,15,C_INK);rect(x,y-20,86,13,RGB(250,196,30));rect(x+17,y-31,50,12,C_INK);rect(x+18,y-30,48,11,RGB(250,196,30));rect(x+21,y-28,20,9,RGB(120,166,200));rect(x+44,y-28,19,9,RGB(120,166,200));rect(x+34,y-35,18,5,RGB(255,236,150));
        for(int i=0;i<14;i++)rect(x+4+i*6,y-13,3,3,C_INK);rect(x,y-18,4,4,RGB(255,60,50));rect(x+82,y-18,4,4,RGB(255,250,200));for(int i=0;i<2;i++){disc(x+18+i*50,y-6,7,C_INK);disc(x+18+i*50,y-6,3,RGB(150,152,166));} break;
    case OB_HALI: { int s=q->done==2?4:0; rect(x-10,78,2,y-78,RGB(90,70,60));rect(x+34,78,2,y-78,RGB(90,70,60));rect(x-14,80,54,2,RGB(200,190,170)); int alt=y-36+s; rect(x-3,80,32,alt-80+1,C_INK);rect(x-2,81,30,alt-82,RGB(170,40,52)); for(int j=88;j<alt-8;j+=18){rect(x+2,j,22,10,RGB(230,180,80));rect(x+6,j+3,14,4,RGB(40,70,130));} for(int i=0;i<8;i++)rect(x-2+i*4,alt-1,2,4,C_WHITE); if(ktut<4&&!q->done)text_c(x+13,y-24,"KAY!",C_KICK,1); } break;
    case OB_CUKUR: rect(x,y-1,42,5,RGB(20,16,26));rect(x+2,y+4,38,3,RGB(60,54,66));rect(x-3,y-2,4,7,C_YEL);rect(x+41,y-2,4,7,C_YEL);rect(x-8,y-16,3,16,C_RED);rect(x-13,y-22,13,8,C_YEL);rect(x-8,y-21,3,4,C_INK);rect(x-8,y-16,3,1,C_INK); break;
    case OB_KEDI: { u32 c=q->c&1?RGB(230,140,60):RGB(90,92,104); int s=T/5&1; rect(x+2,y-9,15,6,c);rect(x+3+s,y-3,2,3,c);rect(x+13-s,y-3,2,3,c);rect(x-2,y-13,7,7,c);rect(x-2,y-15,2,2,c);rect(x+3,y-15,2,2,c);px(x-1,y-10,C_INK);px(x+2,y-10,C_INK);rect(x+17,y-15,2,8,c); } break;
    case OB_TEZGAH: if(q->done){ rect(x+4,y-9,52,5,RGB(130,84,46));rect(x-4,y-14,4,12,RGB(150,100,56));for(int i=0;i<12;i++)disc(x-14+i*8,y-3-(i*7%5),3,i%3?RGB(240,140,40):RGB(200,56,50)); break; }
        rect(x+2,y-58,2,58,RGB(120,84,54));rect(x+54,y-58,2,58,RGB(120,84,54));for(int i=0;i<8;i++)rect(x-3+i*8,y-66,8,10+(i&1)*2,i&1?C_WHITE:RGB(40,140,90));
        rect(x-1,y-27,60,9,C_INK);rect(x,y-26,58,7,RGB(176,122,70));rect(x+3,y-18,52,18,RGB(130,84,46));for(int i=0;i<9;i++){disc(x+5+i*6,y-29,3,i/3==0?RGB(240,140,40):i/3==1?RGB(200,56,50):RGB(120,190,70));if(i<8)disc(x+8+i*6,y-33,3,i/3==0?RGB(250,160,60):i/3==1?RGB(220,76,66):RGB(140,206,84));}
        if(kpos>q->x-34&&kpos<q->x+84&&!kend){ rect_a(x+2,y-88,54,14,C_INK,180);text_c(x+29,y-84,"{S} DEVİR",C_KICK,1); } break;
    case OB_SIMIT: { int Y=y-(int)q->h-((T/8+(int)q->x/24)&1); disc(x+6,Y,6,RGB(150,86,32));disc(x+6,Y,4,RGB(214,140,60));disc(x+6,Y,2,RGB(120,80,60)); } break;
    }
}
static void dolmus(int x){ int y=K_GY; rect(x-1,y-67,122,60,C_INK);rect(x,y-66,120,57,RGB(64,130,210));rect(x,y-28,120,9,C_WHITE);for(int i=0;i<4;i++)rect(x+6+i*26,y-58,22,20,RGB(150,196,222));rect(x+34,y-60,24,51,RGB(34,60,110));text_c(x+82,y-27,"DOLMUŞ",C_INK,1);rect(x+115,y-20,5,6,RGB(255,250,200));for(int i=0;i<2;i++){disc(x+22+i*76,y-7,9,C_INK);disc(x+22+i*76,y-7,4,RGB(150,152,166));} }
void kosu_draw(void){
    char b[64]; static const u32 G0[3]={RGB(84,166,232),RGB(92,66,140),RGB(12,14,40)},G1[3]={RGB(200,232,246),RGB(255,150,96),RGB(46,44,96)}; int gece=ktema==2;
    grad(17,170,G0[ktema],G1[ktema]);
    if(gece)for(int i=0;i<40;i++){uint32_t h=khsh((uint32_t)i+7);px((int)(h%W),20+(int)((h>>12)%60),C_WHITE);} else disc(120,ktema?74:44,ktema?15:11,ktema?RGB(255,214,130):RGB(255,240,170));
    { u32 c=mix(G1[ktema],C_INK,gece?150:80); int of=(int)(kpos*.12f); for(int x=0;x<W;x++){ uint32_t h=khsh((uint32_t)((x+of)/21)); rect(x,112-(int)(h%34),1,70,c); } int m=(700-of%760); oval(m,104,24,18,c);rect(m-34,54,3,60,c);rect(m+32,54,3,60,c);rect(m-33,49,1,6,c);rect(m+33,49,1,6,c); }
    { float p=kpos*.8f; int i0=(int)(p/140)-1; for(int i=i0;i<i0+6;i++){ uint32_t h=khsh((uint32_t)(i+500)); int x=(int)(i*140-p); dukkan(x,h,gece);
        if(h>>20&1){ int gx=x+136; person(gx,K_GY-22,2,-1,(h>>21&1)?P_EAT:P_STAND,T+(int)(h&63),izleyen(h)); if(h>>22&1){rect(gx-18,K_GY-60,5,9,C_INK);if((T+(int)(h&63))%50<4)disc(gx-17,K_GY-57,4,C_WHITE);} } } }      // yayini telefona ceken izleyiciler
    rect(0,K_GY-24,W,24,gece?RGB(70,68,86):RGB(186,178,164)); for(int i=0;i<14;i++){ int x=(int)(i*40-(int)(kpos*.9f)%40); rect(x,K_GY-24,1,24,gece?RGB(58,56,74):RGB(166,158,144)); } rect(0,K_GY-24,W,1,gece?RGB(94,92,112):RGB(206,198,184));
    rect(0,K_GY,W,H-K_GY,gece?RGB(44,42,56):RGB(98,94,106)); rect(0,K_GY,W,2,gece?RGB(94,92,112):RGB(214,206,190)); for(int i=0;i<10;i++){ int x=(int)(i*60-(int)kpos%60); rect(x,K_GY+18,30,3,gece?RGB(120,116,130):RGB(200,196,190)); }
    for(int i=0;i<K_N;i++)if(ko[i].on&&(ko[i].t==OB_TEZGAH||ko[i].t==OB_CUKUR))kobj(ko+i);
    int dx=kscr(K_GOAL*K_M+34); if(kend&&kwin&&kend<60)dx+=(60-kend)*(60-kend)/8;
    if(dx<W+20)dolmus(dx);
    for(int i=0;i<K_N;i++)if(ko[i].on&&ko[i].t!=OB_TEZGAH&&ko[i].t!=OB_CUKUR&&ko[i].t!=OB_HALI)kobj(ko+i);
    // garson
    { int gx=garson_x(),zip=0; if(kend&&!kwin)gx=K_PX-46; for(int i=0;i<K_N;i++)if(ko[i].on&&ko[i].t<=OB_KEDI&&ko[i].t!=OB_HALI){ int a=kscr(ko[i].x),w=KW[ko[i].t]; float t=(gx-(a-34))/(float)(w+68); if(t>0&&t<1){int z=(int)(sinf(t*3.1416f)*(KH[ko[i].t]+22)); if(z>zip)zip=z;} }
      if(gx>-40){ if(kdur>0){ person(gx,K_GY-zip,2,1,P_FALL,T,KWAIT); for(int q=0;q<3;q++){float a=T*.12f+q*2.1f;disc(gx+44+(int)(cosf(a)*14),K_GY-32+(int)(sinf(a)*5),2,C_YEL);} }
          else { person(gx,K_GY-zip,2,1,kend?P_STAND:P_WALK,T*2,KWAIT); rect(gx+14,K_GY-zip-50,11,15,C_WHITE);for(int i=0;i<4;i++)rect(gx+16,K_GY-zip-47+i*3,7-(i&1)*2,1,RGB(120,120,130)); if(T/24&1||kend)text_c(gx+6,K_GY-zip-80,kend&&!kwin?"HESABI ÖDE!":"HESAP!",C_RED,1); } }
      else { rect_a(2,K_GY-52,46,14,C_INK,170);text(6,K_GY-48,"< HESAP!",C_RED,1); } }
    // genc
    { int Y=K_GY-(int)ky; Look k=genc(); oval(K_PX,K_GY+1,14-(int)(ky/9)>5?14-(int)(ky/9):5,2,gece?RGB(34,32,44):RGB(120,114,120));
      if(kend&&!kwin)person(K_PX+6,Y,2,1,P_FALL,T,k);
      else if(!(kend&&kwin&&kend<78)&&!(kinv&&(T/4&1))){ int X=K_PX+(kend&&kwin?(105-kend)*2:0);
        if(kflip>11)person(X,Y-14,2,1,P_FALL,T,k); else if(kflip>0)person(X+4,Y-18,2,-1,P_FALL,T,k);
        else if(kslide)person(X-18,Y+1,2,-1,P_FALL,T,k); else person(X,Y,2,1,ky>0&&kvy!=0?P_CARRY:P_WALK,ky>0&&kvy!=0?5:(int)(kpos*.32f),k); } }
    for(int i=0;i<K_N;i++)if(ko[i].on&&ko[i].t==OB_HALI)kobj(ko+i);
    if(kpl.st>=2){ int Y=K_GY-(kpl.hi?46:12); oval((int)kpl.x,Y,8,(T/3&1)?3:2,C_INK);oval((int)kpl.x,Y,7,(T/3&1)?2:1,C_WHITE); }
    if(kspd>5.4f)for(int i=0;i<8;i++){ int Y=60+rr(0,170),X=rr(0,W); rect(X,Y,24+rr(0,30),1,C_WHITE); }
    // gostergeler
    rect_a(4,20,124,28,C_INK,130); snprintf(b,sizeof b,"HESAP %d TL",resto_bill);text(9,24,b,C_YEL,1);
    { int m=K_GOAL-(int)(kpos/K_M); snprintf(b,sizeof b,"DOLMUŞA %d M",m>0?m:0);text(9,36,b,C_WHITE,1); }
    { int f=(int)(kgap*1.6f); rect(158,24,164,10,C_INK);rect(160,26,f>160?160:f<0?0:f,6,kgap<26?C_RED:kgap<55?C_YEL:C_GRN);text_c(240,38,"GARSONLA ARANDAKİ MESAFE",C_WHITE,1); }
    rect(8,K_GY+22,82,8,C_INK);rect(9,K_GY+23,kbr>0?(int)(kbr*.8f):0,6,kbr>30?C_GRN:C_RED);text(96,K_GY+23,"{O} DEPAR",C_WHITE,1);
    text_r(W-8,K_GY+23,"{X} ZIPLA (x2)  AŞAĞI: KAY  {S} TEZGAH DEVİR",C_WHITE,1);
    task_draw(4,52);
    if(kpl.st==1&&(T/5&1)){ rect_a(150,150,180,16,C_INK,180);text_c(240,154,kpl.hi?"TABAK YÜKSEKTEN! KAY!":"TABAK ALÇAKTAN! ZIPLA!",C_RED,1); }
    fx_draw();
    facecam(20,kend&&!kwin?FC_HIT:kgap<30?FC_PANIC:kbr<25?FC_TIRED:FC_RUN,255);
    if(ksay>0){ int n=text_w(ksays,2); int c=n>300?1:2; n=text_w(ksays,c); rect_a(240-n/2-8,90,n+16,c==2?26:16,C_INK,180);text_c(240,c==2?96:94,ksays,kend&&!kwin?C_RED:C_YEL,c); }
    live_bar();
}
