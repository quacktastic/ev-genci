// Fragman kurgusu: klipleri, kartlari ve muzigi vurusa gore dizer. kurgu KLIPKLASORU ses.wav > ham rgb0 goruntu (480x272, 60 kare)
#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
enum { SON,BOLUM,KART,KLIP,OZEL };
typedef struct{int tur;const char*ad;float vurus;int bas;const char*yazi;const char*alt;u32 renk;}Sahne;   // BOLUM: bas=sarki, vurus=vurus suresi (sn)
#define R1 RGB(196,40,60)
#define R2 RGB(40,110,190)
#define R3 RGB(20,140,150)
#define R4 RGB(110,50,170)
#define R5 RGB(30,130,80)
static const Sahne L[]={
 {BOLUM,"gizli",.6f,3}, {OZEL,"hesap",2,0}, {OZEL,"tutar",2,1}, {OZEL,"cep",2,2}, {OZEL,"kac",2,3},
 {BOLUM,"kovalamaca",.3949f,4}, {KART,0,2,0,"HESAP LÜTFEN","YE. KAÇ. KURTUL.",R1}, {KLIP,"r_ye",5,50,"YE!"}, {KLIP,"r_kac",6,50,"KAÇ!"}, {KLIP,"k_kos",5,50,"KOŞ!"}, {KLIP,"s_kovala",5,40,"KURTUL!"},
 {BOLUM,"mekan",.3949f,4}, {KART,0,3,0,"12 MEKAN|24 BÖLÜM","",R1}, {KLIP,"v1",2,20}, {KLIP,"v3",2,20}, {KLIP,"v4",2,20}, {KLIP,"v6",2,20}, {KLIP,"v8",2,20}, {KLIP,"v9",2,20}, {KLIP,"w4",4,20,"DUMANA SAKLAN!"}, {KLIP,"w7",4,20,"ANAHTARI BUL!"}, {KLIP,"w8",4,20,"KAMERAYA DİKKAT!"}, {KLIP,"w23",4,20,"GECE TURU!"}, {KLIP,"g_harita",11,16,"YILDIZLARI TOPLA!"},
 {BOLUM,"scooter",.4545f,2}, {KART,0,2,0,"SCOOTER","DÜŞMEDEN GİT!",R2}, {KLIP,"s_turbo",6,40,"TURBO!"}, {KLIP,"s_donus",4,25},
 {BOLUM,"yayin",.4286f,6}, {KART,0,2,0,"YIKA|BULAŞIKLARI!","KAYTARMAK YOK!",R3}, {KLIP,"y_denetim",5,20,"KONTROL VAR!"}, {KLIP,"y_gulus",5,75},
 {BOLUM,"oda",.4800f,7}, {KART,0,1,0,"ODA YAYINI","",R4}, {KLIP,"o_tam",6,25,"TERLİĞİ KAP!"}, {KLIP,"o_seri",3,30}, {KLIP,"o_devrik",3,50,"KAMERA DEVRİLDİ!"}, {KLIP,"o_ko",4,30},
 {BOLUM,"onegle",.4840f,8}, {KART,0,2,0,"ONEGLE","YALANINI UNUTMA!",R5}, {KLIP,"m_yalan",5,14}, {KLIP,"m_burun",4,30,"SUÇÜSTÜ!"},
   {KART,0,2,0,"VE|UCUBELER...","",RGB(30,22,50)}, {KLIP,"m_uzayli",4,18}, {KLIP,"m_at",4,18,"SAKIN GÜLME!"}, {KLIP,"m_tavuk",3,45}, 
 {BOLUM,"kendin",.4545f,2}, {KART,0,3,0,"KENDİ|EV GENCİNİ YAP","",R2}, {KLIP,"g_duzen",9,60},
 {BOLUM,"klik",.4286f,6}, {KART,0,3,0,"KLİK","TAKİPÇİ GELSİN!",RGB(26,92,20)}, {KLIP,"g_klik",8,70}, {KART,0,2,0,"MAĞAZA","YAYINDAN KAZAN, HARCA!",RGB(150,90,20)}, {KLIP,"g_mag",15,8}, {KLIP,"g_bas",6,20,"38 BAŞARIM!"},
 {BOLUM,"kovalamaca",.3949f,4}, {KLIP,"k_kos",1,190,"#5 MOD"}, {KLIP,"m_patates",1,65,"#5 MOD"}, {KLIP,"s_bolge3",1,40,"#5 MOD"}, {KLIP,"y_hediye",1,60,"#5 MOD"}, {KLIP,"w5",1,60,"#24 BÖLÜM"}, {KLIP,"w17",1,60,"#24 BÖLÜM"}, {KLIP,"w10",1,60,"#24 BÖLÜM"}, {KLIP,"w9",1,60,"#24 BÖLÜM"}, {KLIP,"m_koca",1,65,"#SENİN TİPİN"}, {KLIP,"o_turku",1,60,"#SENİN TİPİN"}, {KLIP,"y_su",1,40,"#SENİN TİPİN"}, {KLIP,"m_balon",1,70,"#SENİN TİPİN"}, {KLIP,"m_mumya",1,65,"#0 TL HESAP"}, {KLIP,"s_bolge1",1,40,"#0 TL HESAP"}, {KLIP,"r_ye",1,120,"#0 TL HESAP"}, {KLIP,"m_tencere",1,65,"#0 TL HESAP"},
 {BOLUM,"menu",.5172f,13}, {OZEL,"logo",14,4},
 {BOLUM,"",1.f,0}, {OZEL,"son",4.6f,5}, {SON} };
typedef struct{char ad[24];int n;u32**kare;int*m;int16_t*ses;}Klip; static Klip K[80]; static int nk; static const char*kd;
static Klip*klip(const char*ad){ for(int i=0;i<nk;i++)if(!strcmp(K[i].ad,ad))return K+i; char p[600];snprintf(p,600,"%s/%s.klp",kd,ad);FILE*f=fopen(p,"rb");if(!f){fprintf(stderr,"klip yok: %s\n",p);exit(3);} Klip*k=K+nk++;snprintf(k->ad,24,"%s",ad);int32_t n,m;if(fread(&n,4,1,f)!=1)exit(3);k->n=n;k->kare=malloc(n*sizeof(u32*));k->m=malloc(n*4);k->ses=malloc(n*1600);
    for(int i=0;i<n;i++){ if(fread(&m,4,1,f)!=1)exit(3);k->m[i]=m;k->kare[i]=malloc(m*8);if(fread(k->kare[i],8,m,f)!=(size_t)m||fread(k->ses+i*800,2,800,f)!=800)exit(3); } fclose(f);return k; }
static void ac(Klip*k,int i){ if(i>=k->n)i=k->n-1; u32*o=fb,*q=k->kare[i]; for(int a=0;a<k->m[i];a++){u32 n=q[a*2],c=q[a*2+1];while(n--)*o++=c;} }
static void yakinlas(float z){ static u32 t[W*H]; memcpy(t,fb,sizeof t); for(int y=0;y<H;y++){int b=(int)((y-H/2)/z+H/2);for(int x=0;x<W;x++)fb[y*W+x]=t[b*W+(int)((x-W/2)/z+W/2)];} }
static float cik(float t){ t=t<0?0:t>1?1:t; return 1-(1-t)*(1-t)*(1-t); }
static void kalin(int cx,int y,const char*s,u32 c,int sc){ for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)if(a||b)text_c(cx+a*sc*2/3,y+b*sc*2/3,s,C_INK,sc); text_c(cx,y,s,c,sc); }
static void serit(const char*s,int f,int n){ int sr=n<74?n:74; if(f>=sr)return; int w=text_w(s,4)+36; float g=cik(f/9.f),c=f>sr-8?(f-sr+8)/8.f:0; int x=(int)(-w+(w+0)*g-(w+20)*c*c); for(int i=0;i<38;i++)rect(x-20,212+i,w+20-i/3,1,C_INK); for(int i=0;i<30;i++)rect(x-20,216+i,w+14-i/3,1,C_KICK); text_c(x+w/2-4,217,s,C_WHITE,4); }
static void kart(const Sahne*s,int f){ rect(0,0,W,H,s->renk); u32 k=mix(s->renk,C_INK,60); for(int i=-8;i<14;i++)for(int y=0;y<H;y++){int x=i*60+y/2+(T*2)%60;rect(x,y,30,1,k);}
    rect(0,0,W,22,C_INK);rect(0,H-22,W,22,C_INK); char b[64];snprintf(b,64,"%s",s->yazi);char*i=strchr(b,'|'); int z=f<2?2:f<4?1:0,sar=f<8?((f&1)?3:-3):0;
    if(i){*i=0;kalin(240+sar,62,b,C_WHITE,6+z);kalin(240-sar,120,i+1,C_YEL,(text_w(i+1,6)>460?5:6)+z*0);} else kalin(240+sar,s->alt[0]?88:108,b,C_WHITE,(text_w(b,6)>450?5:7-(text_w(b,7)>460))+z); if(s->alt[0]&&f>7)kalin(240,i?186:160,s->alt,i?C_WHITE:C_YEL,3); }
static void sehir(void){ grad(0,190,RGB(58,34,104),RGB(236,110,90));grad(190,H,RGB(40,30,60),RGB(20,16,34)); for(int x=0;x<W;x++){unsigned h=(unsigned)((x+T/2)/17)*2654435761u;h^=h>>13;rect(x,190-22-(int)(h%40),1,24+(int)(h%40),RGB(74,42,92));} rect(0,190,W,2,C_YEL); }
static void ozel(int k,int f,int n){
    switch(k){
    case 0: grad(0,H,RGB(70,24,30),RGB(24,10,20)); rect(0,196,W,76,RGB(236,232,220));for(int i=0;i<16;i++)for(int j=0;j<3;j++)if((i+j)&1)rect(i*32,196+j*26,32,26,RGB(200,46,52)); dish(110,220,2,0,0,100);dish(370,220,2,1,0,100); { int y=(int)(-90+206*cik(f/14.f));rect(196,y,88,104,C_INK);rect(199,y+3,82,98,C_WHITE);rect(207,y+10,66,14,C_INK);text_c(240,y+13,"HESAP",C_WHITE,1);for(int i=0;i<5;i++){rect(207,y+32+i*10,40,3,RGB(170,170,180));rect(255,y+32+i*10,18,3,RGB(170,170,180));}rect(207,y+86,66,5,R1); } if(f>16)kalin(240,40,"HESAP GELDİ.",C_WHITE,5); if(f==0)sfx(SFX_BELL); break;
    case 1: rect(0,0,W,H,C_WHITE); { int s=f<3?9:f<6?8:7; text_c(240,40,"TOPLAM",RGB(150,150,175),3); kalin(240,100,"1459 TL",R1,s); if(f>20){thick(90,176,390,180,6,R1);} } if(f==0){sfx(SFX_BIG);} break;
    case 2: rect(0,0,W,H,RGB(20,18,32)); person(120,250,7,1,P_STAND,200,genc()); kalin(325,70,"CEPTE:",C_DIM,4); if(f>18)kalin(325,120,"0 TL",C_YEL,8); if(f==18)sfx(SFX_BAD); break;
    case 3: { int p=f>30; rect(0,0,W,H,p?((f/3&1)?R1:RGB(230,120,30)):RGB(20,18,32)); if(p)for(int i=0;i<28;i++){float a=i*.2244f;thick(240,136,240+(int)(cosf(a)*400),136+(int)(sinf(a)*400),i&1?14:4,(f/3&1)?RGB(230,120,30):R1);} genc_buyuk(240+(p?(f&1)*4-2:0),p?120:128,p?5:4,p?FC_PANIC:FC_CALM,0); if(p)kalin(240+(f&1)*3,194,"KAÇ!",C_WHITE,8); if(f==30)sfx(SFX_BIG); break; }
    case 4: { sehir(); int d=(f*2)%720-30; { Look g=genc();g.shirt=C_WHITE;g.pants=RGB(30,30,40);g.hair=RGB(60,40,30);g.fl=F_WAITER; person(d-56,212,2,1,P_WALK,T*2,g);person(d-104,212,2,1,P_WALK,T*2+7,g); } person(d,212,2,1,P_WALK,T*2,genc());
        int y=(int)(-70+100*cik(f/16.f)); neon(240,y,"EV GENCİ",7); if(f>40)kalin(240,98,"HESABI ÖDEMEDEN KAÇ!",C_WHITE,3); if(f>90)kalin(240,226,"PS VITA VE PC",C_KICK,2); if(f>120)text_c(240,252,"KURGU BİR PARODİDİR. HİÇBİR KİŞİ VE MARKAYLA BAĞLANTISI YOKTUR.",C_DIM,1); if(f==16)sfx(SFX_BIG); if(f==40)sfx(SFX_COIN); if(f>n-14)rect_a(0,0,W,H,RGB(0,0,0),(f-n+14)*18); break; }
    default: rect(0,0,W,H,RGB(0,0,0)); if(f<34)break; { int g=f>=165; rect(0,0,W,H,g?RGB(60,30,90):RGB(16,14,24)); if(g)for(int i=0;i<28;i++){float a=i*.2244f+T*.02f;thick(240,120,240+(int)(cosf(a)*400),120+(int)(sinf(a)*400),i&1?16:6,RGB(90,44,130));} genc_buyuk(240,112+(g?(T/4&1)*4:0),5,g?FC_GULUS:FC_CALM,g?1:0); if(f<135)kalin(240,226,"BULAŞIKLAR BİTTİ Mİ?",C_WHITE,3); else if(g)kalin(240+(T/3&1)*3,222,"HAHA ÇOK KOMİK!!!",C_YEL,4); if(f==40)speak("BULAŞIKLAR BİTTİ Mİ BİTTİ Mİ?",0); if(f==165){sfx(SFX_BIG);speak("HA HA HA HA HA HA HA HA",2);} if(f>n-12)rect_a(0,0,W,H,RGB(0,0,0),(f-n+12)*21); } break;
    }
}
static void wav(FILE*f,const int16_t*b,int n){ uint32_t v; uint16_t h; fwrite("RIFF",1,4,f);v=36+n*2;fwrite(&v,4,1,f);fwrite("WAVEfmt ",1,8,f);v=16;fwrite(&v,4,1,f);h=1;fwrite(&h,2,1,f);fwrite(&h,2,1,f);v=48000;fwrite(&v,4,1,f);v=96000;fwrite(&v,4,1,f);h=2;fwrite(&h,2,1,f);h=16;fwrite(&h,2,1,f);fwrite("data",1,4,f);v=n*2;fwrite(&v,4,1,f);fwrite(b,2,(size_t)n,f); }
int main(int c,char**v){ if(c<3)return 1; kd=v[1]; memset(&sv,0,sizeof sv); double t0=0,vs=1,vb=0; int kare=0; static int16_t ses[48000*120]; float env=0;
    for(const Sahne*s=L;s->tur!=SON;s++){ if(s->tur==BOLUM){ t0+=vb*vs;vb=0;vs=s->vurus; music(0);{int16_t z[1];audio_render(z,1);} music(s->bas); fprintf(stderr,"%5.2f sn  %s\n",kare/60.,s->ad); continue; }
        vb+=s->vurus; int son=(int)((t0+vb*vs)*60+.5),n=son-kare; Klip*k=s->tur==KLIP?klip(s->ad):0; if(k&&s->bas+n>k->n)fprintf(stderr,"  KISA %s: %d kare eksik\n",s->ad,s->bas+n-k->n);
        int mon=s->yazi&&s->yazi[0]=='#'; int bsonu=s[1].tur==BOLUM||s[1].tur==SON;
        for(int f=0;f<n;f++,kare++){ T++; if(k){ ac(k,s->bas+f); if(f<7)yakinlas(1+.10f*(7-f)/7); if(s->yazi&&!mon)serit(s->yazi,f,n); if(f<5)rect_a(0,0,W,H,C_WHITE,(5-f)*34); if(mon){ rect_a(0,96,W,80,C_INK,190);rect(0,96,W,2,C_KICK);rect(0,174,W,2,C_KICK);kalin(240,112,s->yazi+1,C_WHITE,7); } }
            else if(s->tur==KART){ if(f==0)sfx(SFX_BIG); kart(s,f); if(f<4)rect_a(0,0,W,H,C_WHITE,(4-f)*50); } else ozel(s->bas,f,n);
            fwrite(fb,4,W*H,stdout); int16_t m[800]; audio_render(m,800); int16_t*o=ses+kare*800; const int16_t*ks=k&&s->bas+f<k->n?k->ses+(s->bas+f)*800:0;
            for(int i=0;i<800;i++){ int p=f*800+i,q=n*800-p; float a=ks?ks[i]*(mon?.45f:.95f):0; if(p<200)a*=p/200.f; if(q<400)a*=q/400.f; float e=fabsf(a); env+=(e-env)*(e>env?.01f:.00012f); float d=env/7000;if(d>1)d=1; float b=m[i]*(k?.85f-.40f*d:.9f); if(bsonu&&q<600)b*=q/600.f; float x=(a+b)/32768; x=x>.7f?.7f+(x-.7f)/(1+(x-.7f)*3.2f):x<-.7f?-.7f+(x+.7f)/(1-(x+.7f)*3.2f):x; o[i]=(int16_t)(x*30000); } } }
    fprintf(stderr,"%5.2f sn  bitti (%d kare)\n",kare/60.,kare); FILE*f=fopen(v[2],"wb"); wav(f,ses,kare*800); fclose(f); return 0; }
