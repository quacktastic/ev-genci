// Dikey (9:16) kisa fragman: ustte logo, ortada oyundan 360 piksellik kesit, altta tepki veren genc.
// dikey KLIPKLASORU ses.wav > 360x640 ham rgb0, 60 kare
#define main yatay_main
#include "kurgu.c"
#undef main
typedef struct{int tur;const char*ad;float vurus;int bas,x0;const char*yazi;const char*mod;int yuz,el;}Dk;
static const Dk D[]={
 {BOLUM,"",.3949f,4}, {OZEL,"",2.5f,0}, {OZEL,"",2.5f,1}, {OZEL,"",3,2}, {OZEL,"",4,3},
 {KLIP,"r_kac",6,50,0,"HESABI ÖDEME!","HESAP LÜTFEN",FC_PANIC}, {KLIP,"v1",2,20,90,"12 MEKAN!","HESAP LÜTFEN",FC_HAPPY}, {KLIP,"v4",2,20,90,"12 MEKAN!","HESAP LÜTFEN",FC_HAPPY}, {KLIP,"v6",2,20,90,"12 MEKAN!","HESAP LÜTFEN",FC_HAPPY}, {KLIP,"v8",2,20,90,"12 MEKAN!","HESAP LÜTFEN",FC_HAPPY}, {KLIP,"w23",5,20,60,"24 BÖLÜM!","HESAP LÜTFEN",FC_PANIC}, {KLIP,"k_kos",4,50,40,"KOŞ!","HESAP LÜTFEN",FC_RUN}, {KLIP,"s_turbo",5,40,60,"TURBO!","SCOOTER",FC_HAPPY},
 {KLIP,"y_denetim",4,20,0,"TEMİZ Mİ BU?","YIKA BULAŞIKLARI!",FC_KIZGIN,1}, {KLIP,"y_gulus",4,85,0,"HAHA!","YIKA BULAŞIKLARI!",FC_GULUS,1}, {KLIP,"o_tam",8,35,60,"TERLİĞİ KAP!","ODA YAYINI",FC_KIZGIN,2},
 {BOLUM,"",.4840f,8}, {KLIP,"m_burun",3,40,20,"SUÇÜSTÜ!","ONEGLE",FC_KIZGIN,1}, {KLIP,"m_uzayli",4,18,0,"BU KİM YA?","ONEGLE",FC_PANIC}, {KLIP,"m_at",3,45,0,"SAKIN GÜLME!","ONEGLE",FC_KIZGIN}, {KLIP,"m_tavuk",3,45,0,"GÜLME!!!","ONEGLE",FC_TIRED},
 {BOLUM,"",.4545f,2}, {KLIP,"g_duzen",7,150,0,"SENİN TİPİN!","KENDİ EV GENCİNİ YAP",FC_HAPPY}, {KLIP,"g_klik",5,165,0,"TAKİPÇİ GELDİ!","KLİK",FC_GULUS,1}, {KLIP,"g_mag",9,190,120,"PARAYI HARCA!","MAĞAZA",FC_HAPPY},
 {BOLUM,"",.5172f,13}, {OZEL,"",8,4}, {SON} };
static u32 tuv[640][360];

static void koy(int y0,int h,int x0){ for(int y=0;y<h;y++)memcpy(tuv[y0+y],fb+y*W+x0,360*4); }     // fb'den tuvale
static void isin(int cx,int cy,u32 a,u32 b,float d){
    rect(0,0,W,H,a);
    for(int i=0;i<28;i++){ float q=i*.2244f+d; thick(cx,cy,cx+(int)(cosf(q)*560),cy+(int)(sinf(q)*560),i&1?18:7,b); }
}
static void ust(const char*mod){
    grad(0,120,RGB(40,24,78),RGB(96,46,110)); neon(240,34,"EV GENCİ",5);
    int sc=text_w(mod,3)>340?2:3; kalin(240,sc==3?86:90,mod,C_YEL,sc); rect(0,117,W,3,C_KICK); koy(0,120,60);
}
static void altk(const Dk*d,int f){
    int g=d->yuz==FC_GULUS;
    isin(240,150,g?RGB(90,44,130):RGB(30,26,52),g?RGB(120,60,170):RGB(42,36,72),T*.012f); rect(0,0,W,3,C_KICK);
    genc_buyuk(240,150+(g?(T/4&1)*4:(T/22&1)),6,d->yuz,d->el);
    int sc=text_w(d->yazi,5)>330?4:5; kalin(240+(f<8?((f&1)?3:-3):0),18,d->yazi,C_WHITE,sc); koy(392,248,60);
}
static void sehir_dikey(int oy,int hh,int f,int n){
    u32 a=RGB(58,34,104),b=RGB(236,110,90);
    for(int y=0;y<hh;y++){ int q=y-oy; rect(0,y,W,1,q<430?mix(a,b,q*255/430):RGB(26,20,44)); }
    for(int x=0;x<W;x++){ unsigned h=(unsigned)((x+T/2)/17)*2654435761u; h^=h>>13; int t=400-(int)(h%60)+oy,y1=430+oy; if(t<0)t=0; if(y1>t)rect(x,t,1,y1-t,RGB(74,42,92)); }
    rect(0,430+oy,W,3,C_YEL); neon(240,(int)(-60+190*cik(f/14.f))+oy,"EV GENCİ",7);
    if(f>30)kalin(240,215+oy,"24 BÖLÜM",C_WHITE,5);
    if(f>60)kalin(240,265+oy,"SENİN TİPİN",C_WHITE,5);
    if(f>90)kalin(240,315+oy,"0 TL HESAP",C_YEL,5);
    int d=20+f*2; Look g=genc(); g.shirt=C_WHITE;g.hair=RGB(60,40,30);g.fl=F_WAITER;
    person(d-80,470+oy,3,1,P_WALK,T*2,g); person(d,470+oy,3,1,P_WALK,T*2,genc());
    if(f>110){ kalin(240,500+oy,"PS VITA VE PC",C_KICK,2); text_c(240,530+oy,"KURGU BİR PARODİDİR.",C_DIM,1); text_c(240,543+oy,"HİÇBİR KİŞİ VE MARKAYLA BAĞLANTISI YOKTUR.",C_DIM,1); }
    if(f>n-14)rect_a(0,0,W,H,RGB(0,0,0),(f-n+14)*18);
}
static void bant(int k,int f,int n){          // tam ekran kartlar: uc bolge ayri cizilir
    static const int Y0[3]={0,120,392},HH[3]={120,272,248};
    if(f==0){ if(k==0)sfx(SFX_BELL); if(k==1||k==3)sfx(SFX_BIG); }
    if(k==2&&f==20)sfx(SFX_BAD);
    if(k==4){ if(f==14)sfx(SFX_BIG); if(f==30||f==60||f==90)sfx(SFX_COIN); }
    for(int b=0;b<3;b++){ int oy=-Y0[b];
        if(k==0){ rect(0,0,W,H,RGB(48,18,26));
            for(int j=0;j<8;j++)for(int i=0;i<16;i++)rect(i*32,430+j*32+oy,32,32,(i+j)&1?RGB(200,46,52):RGB(236,232,220));
            int y=(int)(-160+420*cik(f/12.f))+oy; rect(170,y,140,190,C_INK);rect(174,y+4,132,182,C_WHITE);text_c(240,y+16,"HESAP",R1,3);
            for(int i=0;i<6;i++){rect(188,y+52+i*16,60,5,RGB(180,180,190));rect(264,y+52+i*16,28,5,RGB(180,180,190));}
            rect(188,y+158,104,8,R1); kalin(240,150+oy,"HESAP GELDİ",C_WHITE,5); }
        else if(k==1){ rect(0,0,W,H,C_WHITE); kalin(240,200+oy,"TOPLAM",C_DIM,4); kalin(240,270+oy,"1459 TL",R1,f<4?8:7); if(f>18)thick(90,350+oy,390,354+oy,7,R1); }
        else if(k==2){ rect(0,0,W,H,RGB(20,18,32)); kalin(240,110+oy,"CEPTE:",C_DIM,5); if(f>20)kalin(240,170+oy,"0 TL",C_YEL,9); person(240,600+oy,10,1,P_STAND,200,genc()); }
        else if(k==3){ int q=f/3&1; isin(240,330+oy,q?R1:RGB(230,120,30),q?RGB(230,120,30):R1,0); genc_buyuk(240+(f&1)*4-2,330+oy,8,FC_PANIC,0); kalin(240+(f&1)*3,120+oy,"KAÇ!",C_WHITE,12); }
        else sehir_dikey(oy,HH[b],f,n);
        koy(Y0[b],HH[b],60); }
}
int main(int c,char**v){
    if(c<3)return 1;
    kd=v[1]; memset(&sv,0,sizeof sv); double t0=0,vs=1,vb=0; int kare=0; static int16_t ses[48000*60]; float env=0;
    for(const Dk*s=D;s->tur!=SON;s++){
        if(s->tur==BOLUM){ t0+=vb*vs;vb=0;vs=s->vurus;music(0);{int16_t z[1];audio_render(z,1);}music(s->bas);continue; }
        vb+=s->vurus; int son=(int)((t0+vb*vs)*60+.5),n=son-kare; Klip*k=s->tur==KLIP?klip(s->ad):0;
        if(k&&s->bas+n>k->n)fprintf(stderr,"  KISA %s: %d kare eksik\n",s->ad,s->bas+n-k->n);
        int bsonu=s[1].tur==BOLUM||s[1].tur==SON;
        for(int f=0;f<n;f++,kare++){ T++;
            if(k){ ac(k,s->bas+f); if(f<7)yakinlas(1+.10f*(7-f)/7); if(f<5)rect_a(0,0,W,H,C_WHITE,(5-f)*34); koy(120,272,s->x0); ust(s->mod); altk(s,f); } else bant(s->bas,f,n);
            fwrite(tuv,4,360*640,stdout);
            int16_t m[800]; audio_render(m,800); int16_t*o=ses+kare*800; const int16_t*ks=k&&s->bas+f<k->n?k->ses+(s->bas+f)*800:0;
            for(int i=0;i<800;i++){ int p=f*800+i,q=n*800-p; float a=ks?ks[i]*.95f:0; if(p<200)a*=p/200.f; if(q<400)a*=q/400.f;
                float e=fabsf(a); env+=(e-env)*(e>env?.01f:.00012f); float d=env/7000; if(d>1)d=1;
                float b=m[i]*(k?.85f-.40f*d:.9f); if(bsonu&&q<600)b*=q/600.f;
                float x=(a+b)/32768; x=x>.7f?.7f+(x-.7f)/(1+(x-.7f)*3.2f):x<-.7f?-.7f+(x+.7f)/(1-(x+.7f)*3.2f):x; o[i]=(int16_t)(x*30000); } } }
    fprintf(stderr,"%5.2f sn (%d kare)\n",kare/60.,kare); FILE*f=fopen(v[2],"wb"); wav(f,ses,kare*800); fclose(f); return 0;
}
