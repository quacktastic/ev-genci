// Menu akisi: baslik -> restoran secimi / scooter -> sonuc
#include "game.h"
#include <stdio.h>
#include <string.h>
// bolum haritasi: 4 semt x 3 mekan, sonra ayni semtler gece. Her semtin kapisi yildiz ister.
static const int KAPI[NLEV/3]={0,4,10,17,24,34,44,54};
static int lev_ok(int l){ return l<NLEV&&l<=sv.unlocked&&yildiz_top()>=KAPI[l/3]; }
static int lev_son(void){ int l=sv.unlocked; while(l>0&&!lev_ok(l))l--; return l; }
static const char*unvan(void){ static const struct{int y;const char*a;}U[]={{72,"HESAP PADİŞAHI"},{54,"GECE EFSANESİ"},{36,"SOSYETE KABUSU"},{24,"SAHİL HAYALETİ"},{14,"ÇARŞI BELASI"},{6,"MAHALLE KAÇAĞI"},{0,"ACEMİ KAÇAK"}}; int n=yildiz_top(),i=0; while(n<U[i].y)i++; return U[i].a; }
static void yildizlar(int x,int y,int m){ for(int i=0;i<3;i++)yildiz(x+i*11,y,m>>i&1); }
enum { TITLE,PICK,HELP,RESTO,SCOOT,RESULT,KOSU,YAYIN,ODA,ONEGLE,DUZEN,KLIK };
static int yeniy,benzer; static int scr,sel,lv,paused,res,rt,newrec,fade,unl; static int which;

static void go(int s){ scr=s;rt=0;fade=16;paused=0; if(s==TITLE||s==PICK||s==DUZEN||s==KLIK)music(MENU_SONG); }
void game_init(void){ load_game(); klik_yukle(); scr=TITLE;sel=0;lv=lev_son();T=0;music(MENU_SONG); }

static int looks(void){ int n=0; for(int i=0;i<NHAIR;i++)n+=hair_ok(i); for(int i=0;i<NFIT;i++)n+=fit_ok(i); for(int i=0;i<NAKS;i++)n+=aks_ok(i); return n; }
static int dirp(void){            // tek seferlik yon: 1 asagi/sag, -1 yukari/sol
    static int was; int d=0; if(in.ly>70||in.lx>70)d=1; if(in.ly<-70||in.lx<-70)d=-1;
    int r=0; if(d&&!was)r=d; was=d!=0;
    if(in.pressed&(B_DOWN|B_RIGHT))r=1;
    if(in.pressed&(B_UP|B_LEFT))r=-1;
    if(r)sfx(SFX_MOVE);
    return r;
}
static void yonler(int*dx,int*dy){        // iki eksen ayri; basili tutunca tekrar eder
    static int wx,wy,bek; int x=(in.held&B_RIGHT)||in.lx>70?1:(in.held&B_LEFT)||in.lx<-70?-1:0,y=(in.held&B_DOWN)||in.ly>70?1:(in.held&B_UP)||in.ly<-70?-1:0; if(x)y=0;
    *dx=*dy=0; if(x!=wx||y!=wy){*dx=x;*dy=y;bek=22;} else if((x||y)&&--bek<=0){*dx=x;*dy=y;bek=6;} wx=x;wy=y; }
static void begin(void){ klik_basla(which); if(which==4){onegle_start();go(ONEGLE);} else if(which==3){oda_start();go(ODA);} else if(which==2){yayin_start();go(YAYIN);} else if(which==0){resto_start(lv);go(RESTO);} else {scooter_start(0,0);go(SCOOT);} }
static const char*const BAHANE[][4]={{"PARAMI GERİ İSTİYORUM!","BİZİ İYİ KARŞILAMADILAR!","YAKIŞTIRAMADIM!","HEMEN İADE!"},{"YOL BOZUKTU, BEN DEĞİL!","SCOOTER'IN SUÇU!","YAKIŞTIRAMADIM!","PAZARTESİ BAŞLICAM, SÖZ!"},{"SEN YAPSANA O ZAMAN!","BU KADAR YETERLİ!","İNTERNET KASIYORDU!","BIKTIM, HEP AYNI HİKAYE!"},{"BIKTIM, HEP AYNI HİKAYE!","HİLE VAR BUNDA!","AKBABALARIN İŞİ BU!","BU KADAR YETERLİ!"},{"BİZ OYUNA GELMEYİZ!","BIKTIM, HEP AYNI HİKAYE!","KAMERA DONDU, SAYILMAZ!","AKBABALARIN İŞİ BU!"}};
static const char*const HAVA[]={"EN KOMİĞİ BENİM!","TESCİLLENDİ BABA!","ÇOK FENA KEYİFLİYİM ÇOK!","PİYASANIN BABASIYIM!"},*const DALGA[]={"AĞLAMA ABİ","BAHANE SAATİ GELDİ","HEP AYNI BAHANE","ZORT GENÇ"},*const PUFLA[]={"EGO TAVAN YİNE","BAŞLADI YİNE HAVAYA","TAMAM KRAL SENSİN"};
static const char*sonsoz="",*sontepki="";
static void finish(int r){
    res=r;newrec=0;unl=0; int h0=looks(); { int*p[]={0,&sc_score,&yy_score,&oy_score,&om_score}; if(which)*p[which]=(int)(*p[which]*zf(.7f,1.5f)+.5f); }      // zorluk carpani
    klik_carp=100;yeniy=benzer=0;
    if(which==0){ sv.st[S_TABAK]+=resto_tabak;sv.st[S_VUR]+=resto_vur;
        if(r==WON){ sv.escapes++;sv.totalbill+=resto_bill; if(resto_bill>sv.enbill[lv]){sv.enbill[lv]=resto_bill;newrec=1;}
            if(++sv.seri>sv.enseri)sv.enseri=sv.seri; klik_carp=100+10*(sv.seri>10?9:sv.seri-1); if(resto_gizli())sv.st[S_GIZLI]++;
            benzer=resto_yildiz();yeniy=benzer&~sv.yildiz[lv];sv.yildiz[lv]|=benzer; if(lv==sv.unlocked&&lv<NLEV-1)sv.unlocked++; if(lv<NLEV-1&&lev_ok(lv+1)&&(yeniy&1||!sv.yildiz[lv+1]))unl=1; }
        else sv.seri=0;
        if(!resto_yaya){sv.st[S_METRE]+=sc_dist;sv.st[S_MAKAS]+=sc_makas;sv.st[S_SIMIT]+=sc_simit;} }
    else if(which==4){ sv.st[S_KISI]+=om_kisi;sv.st[S_UCUBE]+=om_ucube;sv.st[S_YALAN]+=om_hafiza; if(om_score>sv.bestonegle){sv.bestonegle=om_score;newrec=1;} }
    else if(which==3){ sv.st[S_TROL]+=oy_trol;sv.st[S_PATRON]+=oy_kapak; if(oy_score>sv.bestoda){sv.bestoda=oy_score;newrec=1;} }
    else if(which==2){ sv.st[S_HAHA]+=yy_haha;sv.st[S_BAN]+=yy_ban; if(yy_score>sv.bestyayin){sv.bestyayin=yy_score;newrec=1;} }
    else { sv.st[S_METRE]+=sc_dist;sv.st[S_MAKAS]+=sc_makas;sv.st[S_SIMIT]+=sc_simit; if(sc_dist>sv.bestdist)sv.bestdist=sc_dist; if(sc_score>sv.bestscore){sv.bestscore=sc_score;newrec=1;} }
    { const int P[]={resto_bill,sc_score,yy_score,oy_score,om_score}; klik_bitir(P[which],newrec||(which==0&&res==WON),newrec); }
    if(looks()>h0)unl|=2;
    { int iyi=newrec||(which==0&&res==WON); sonsoz=iyi?YSOZ(HAVA):BAHANE[which][rnd()%4]; sontepki=iyi?YSOZ(PUFLA):YSOZ(DALGA); }
    save_game();go(RESULT);music(0);if(newrec)sfx(SFX_WIN);
}
static int kart_x(int i){ return 4+i*67+(i>sel?140:0); }      // secili kart genis
void game_update(const Input*i){
    in=*i;T++;rnd(); if(fade>0)fade--;
    rt++; klik_kare(); if(scr==TITLE||scr==PICK||scr==HELP||scr==RESULT||scr==DUZEN||scr==KLIK)klik_arka();
    switch(scr){
    case TITLE:
        if(in.tpress&&in.ty>150&&in.ty<232){ for(int i=0;i<5;i++)if(in.tx>=kart_x(i)&&in.tx<kart_x(i)+(i==sel?204:64)){ sel=i;in.pressed|=B_X;break; } }
        else sel=(sel+5+dirp())%5;
        if(in.tpress&&in.tx>386&&in.ty>80&&in.ty<150)in.pressed|=B_T; if(in.tpress&&in.tx<100&&in.ty>76&&in.ty<150)in.pressed|=B_S;      // telefona ya da gence dokun
        if(in.pressed&B_S){ sfx(SFX_OK);duzen_ac();go(DUZEN);break; }
        if(in.pressed&B_T){ sfx(SFX_OK);klik_ac();go(KLIK);break; }
        if(in.pressed&(B_X|B_START)){ which=sel;sfx(SFX_OK);if(!which)lv=lev_son();go(which?HELP:PICK); }
        break;
    case DUZEN: case KLIK: { int x,y; yonler(&x,&y); if(rt<3)break; if(scr==DUZEN?duzen_update(x,y):klik_update(x,y)){sfx(SFX_MOVE);go(TITLE);} } break;
    case PICK:
        { int x,y; yonler(&x,&y); if(rt<3)break; int e=lv; if(y)lv+=y; if(x)lv=(lv/3+x)*3; if(in.tpress&&in.ty>=52&&in.ty<214&&in.tx<250){ int k=lv/3*3+(in.ty-52)/54; if(k==lv)in.pressed|=B_X; lv=k; } if(lv<0)lv=0; if(lv>=NLEV)lv=NLEV-1; if(lv!=e)sfx(SFX_MOVE); }
        if(in.pressed&B_S){ static const int SR[]={2,0,1}; sv.zor=SR[sv.zor];save_game();sfx(SFX_MOVE); }
        if(in.pressed&B_O)go(TITLE); else if((in.pressed&B_T)&&lev_ok(lv)){sfx(SFX_OK);go(HELP);} else if(in.pressed&B_X){ if(!lev_ok(lv))sfx(SFX_BAD); else {sfx(SFX_OK); if(sv.escapes)begin(); else go(HELP);} }
        break;
    case HELP: if(in.pressed&(B_LEFT|B_RIGHT)){ static const int SOL[]={1,1,0},SAG[]={2,0,2}; int z=(in.pressed&B_LEFT)?SOL[sv.zor]:SAG[sv.zor]; if(z!=sv.zor){sv.zor=z;save_game();sfx(SFX_MOVE);} }
        if(in.pressed&B_O)go(which?TITLE:PICK); else if(in.pressed&B_X){sfx(SFX_OK);begin();} break;
    case RESTO: case SCOOT: case KOSU: case YAYIN: case ODA: case ONEGLE:
        if(in.pressed&B_START){paused^=1;sfx(SFX_MOVE);break;}
        if(paused){ if(in.pressed&B_X)paused=0; else if(in.pressed&B_O){klik_birak();if(!which){sv.seri=0;save_game();}go(TITLE);} break; }
        if(scr==RESTO){ int r=resto_update(); if(r==WON){ if(resto_yaya){kosu_start(resto_zl(),resto_turbo);go(KOSU);} else {scooter_start(1,resto_turbo);go(SCOOT);} } else if(r)finish(r); }     // kapidan cikinca kovalamaca: yaya ya da scooter
        else if(scr==ONEGLE){ int r=onegle_update(); if(r)finish(r); }
        else if(scr==ODA){ int r=oda_update(); if(r)finish(r); }
        else if(scr==YAYIN){ int r=yayin_update(); if(r)finish(r); }
        else if(scr==KOSU){ int r=kosu_update(); if(r)finish(r); }
        else { int r=scooter_update(); if(r==WON&&!which)resto_bill+=sc_score/20; if(r)finish(which?LOST:r); }
        break;
    case RESULT:
        if(rt<30)break;
        if(in.pressed&B_X){ sfx(SFX_OK); if(which==0&&(unl&1)){lv++;go(PICK);break;} begin(); } else if(in.pressed&B_O)go(TITLE);
        break;
    }
}
static void backdrop(int dishes){
    grad(0,H,RGB(38,24,72),RGB(16,12,34));
    if(dishes)for(int i=0;i<9;i++){ int x=((i*67+T/2)%560)-40,y=30+(i*53)%190; dish(x,y,1,i*5+T/400,1,1); }
    rect_a(0,0,W,H,RGB(22,16,44),120);
}
static void title_draw(void){
    char b[64];
    grad(0,150,RGB(58,34,104),RGB(236,110,90));grad(150,H,RGB(40,30,60),RGB(20,16,34));
    for(int x=0;x<W;x++){ unsigned h=(unsigned)((x+T/6)/17)*2654435761u; h^=h>>13; rect(x,150-18-(int)(h%34),1,20+(int)(h%34),RGB(74,42,92)); }
    rect(0,150,W,2,C_YEL);
    neon(240,20,"EV GENCİ",6);
    text_c(240,76,sel==0?"HESABI ÖDEMEDEN KAÇ!":sel==1?"DÜŞMEDEN SÜR!":sel==2?"KAYTARMAK YOK!":sel==4?"HAYIRDIR, KİME BAKTIN?":"HAHA ÇOK KOMİK!!!",C_WHITE,2);
    person(54,149,2,1,P_WALK,T,genc());text_c(56,66,genc_ad(),C_YEL,1); klik_telefon(404,88);
    static const char*const MOD[]={"HESAP LÜTFEN","SCOOTER","","ODA YAYINI","ONEGLE"},*const KIS[]={"HESAP","SCOOTER","BULAŞIK","ODA","ONEGLE"},*const ALT[]={"YE, KAÇ, KURTUL","KOMBO, TURBO, MAKAS","","TERLİĞİ KAP!","YALANINI UNUTMA!"};
    const int RKR[]={0,sv.bestscore,sv.bestyayin,sv.bestoda,sv.bestonegle};
    for(int i=0;i<5;i++){ int X=kart_x(i),on=sel==i,w=on?204:64,cx=on?X+30:X+32; rect(X,160,w,68,on?C_KICK:RGB(80,70,110));rect(X+2,162,w-4,64,on?RGB(44,38,76):RGB(30,26,48));
        if(on){ if(i==2){text(X+58,166,"YIKA",C_WHITE,2);text(X+58,185,"BULAŞIKLARI!",C_WHITE,2);} else {text(X+58,172,MOD[i],C_WHITE,2); text(X+58,194,ALT[i],C_YEL,1);}
            if(i==0)snprintf(b,sizeof b,"YILDIZ: %d/%d",yildiz_top(),NLEV*3); else snprintf(b,sizeof b,"REKOR: %d PUAN",RKR[i]); text(X+58,210,b,i==2?C_YEL:C_WHITE,1); }
        else text_c(X+32,168,KIS[i],C_DIM,1);
        if(i==4){ rect(cx-26,184,52,34,C_INK);rect(cx-25,185,24,24,RGB(196,184,160));rect(cx+1,185,24,24,RGB(26,24,30));text_c(cx-13,190,"?",T/30&1?C_RED:RGB(60,56,90),2);clip(cx+1,185,24,24);genc_buyuk(cx+13,199,1,FC_CALM,0);clip_off();rect(cx-25,210,24,7,RGB(46,176,116));rect(cx+1,210,24,7,RGB(244,112,76)); }
        else if(i==3){ clip(X+3,178,w-6,47); rect(cx-22,180,44,46,RGB(26,24,30));rect(cx-13,181,26,45,RGB(150,28,40));rect(cx-11,183,22,43,RGB(36,34,42)); genc_buyuk(cx,200,1,FC_CALM,0); clip_off(); }
        else if(i==1){ const u32 M=RGB(74,76,90),L=RGB(130,132,148); rect(cx-20,217,38,4,M);rect(cx-20,217,38,1,L);disc(cx-20,221,4,C_INK);disc(cx-20,221,2,L);disc(cx+19,221,4,C_INK);disc(cx+19,221,2,L);thick(cx+17,217,cx+13,190,3,M);rect(cx+6,188,12,3,M);rect(cx+5,188,4,3,L);person(cx-3,218,1,1,P_STAND,T,genc()); }
        else if(i==0)dish(cx,206,2,(T/90)%22,1,1);
        else { rect(cx-14,180,28,44,C_INK);rect(cx-12,183,24,38,RGB(90,190,220)); rect(cx-9,186,12,7,C_RED);disc(cx-3,189,1,C_WHITE); disc(cx,206,9,C_INK);disc(cx,206,8,C_WHITE);disc(cx,206,5,RGB(214,222,234)); int k=T/40%3; if(k<2){disc(cx-2,204,2,RGB(170,92,40));if(!k)disc(cx+3,208,2,RGB(170,92,40));} for(int q=0;q<3;q++)disc(cx-8+q*8,216-((T/5+q*5)%14),2,RGB(230,246,255)); } }
    text(10,238,"{X} SEÇ",C_WHITE,1);text(70,238,"{S} EV GENCİM",C_WHITE,1);text(168,238,"{T} " KLIK_AD,C_KICK,1);
    { int k=bas_yakin(); if(k>=0){ int d=bas_deger(k),h=BAS[k].hedef; snprintf(b,sizeof b,"%s: %d/%d",BAS[k].ad,d>h?h:d,h);text_r(W-10,238,b,C_YEL,1); } else text_r(W-10,238,"BÜTÜN BAŞARIMLAR TAMAM!",C_KICK,1); }
    text_c(240,256,"KURGU BİR PARODİDİR. HİÇBİR KİŞİ VE MARKAYLA BAĞLANTISI YOKTUR.",RGB(130,120,160),1);
}
static void pick_draw(void){
    char b[96]; int sm=lv/3,gec=lv>=NMEK,top=yildiz_top(),ac=lev_ok(lv); backdrop(0); if(gec)rect_a(0,0,W,H,RGB(10,8,40),110);
    snprintf(b,sizeof b,gec?"GECE: %s":"%s",SEMT[sm&3]); neon(128,gec?14:10,b,gec?2:3); if(sm)text(8,16,"<",C_KICK,2); if(sm<NLEV/3-1)text_r(250,16,">",C_KICK,2);
    text(264,8,unvan(),C_KICK,1);snprintf(b,sizeof b,"%d/%d",top,NLEV*3);yildiz(264,20,1);text(277,21,b,C_YEL,1); if(sv.seri>1){snprintf(b,sizeof b,"SERİ x%d: GELİR +%%%d",sv.seri,10*(sv.seri>10?9:sv.seri-1));text_r(W-10,21,b,RGB(255,140,200),1);}
    snprintf(b,sizeof b,"KAÇIRILAN HESAP: %d TL",sv.totalbill);text(264,34,b,C_DIM,1);
    for(int i=0;i<3;i++){ int l=sm*3+i,Y=52+i*54,on=l==lv,op=lev_ok(l); rect(8,Y,242,50,on?C_KICK:RGB(70,60,100));rect(10,Y+2,238,46,on?RGB(48,42,84):RGB(28,24,46));
        if(op){ text(20,Y+9,RNAME[l%NMEK],on?C_WHITE:RGB(200,200,214),2); yildizlar(20,Y+31,sv.yildiz[l]); if(sv.enbill[l])snprintf(b,sizeof b,"EN İYİ %d TL",sv.enbill[l]); else snprintf(b,sizeof b,"YENİ"); text_r(240,Y+33,b,sv.enbill[l]?C_YEL:C_KICK,1); if(i==2)text(60,Y+33,"SEMTİN PATRONU",C_RED,1); }
        else { text(20,Y+11,"KİLİTLİ",RGB(110,104,140),2); if(top<KAPI[sm]&&l<=sv.unlocked)snprintf(b,sizeof b,"%d YILDIZ DAHA TOPLA",KAPI[sm]-top); else snprintf(b,sizeof b,"ÖNCE %s",RNAME[(l+NMEK-1)%NMEK]); text(20,Y+33,b,C_DIM,1); } }
    rect(258,52,214,158,RGB(28,24,46));frame(258,52,214,158,RGB(70,60,100));
    clip(259,53,212,156);
    { int q=resto_kural(lv),Y=184; resto_dekor(lv,366,64); if(gec)rect_a(259,53,212,90,RGB(10,8,40),90); text(266,60,RPATRON[lv%NMEK],C_YEL,1); rect_a(262,146,206,13,C_INK,160);text(266,149,RSOZ[lv%NMEK],RGB(255,170,140),1);
      if(ac){ const char*sa[3]; char h[32],o[48]; snprintf(h,sizeof h,"%d TL",resto_hedef(lv));resto_ozel(lv,o,sizeof o); sa[0]="KAÇ";sa[1]=h;sa[2]=o; (void)sa;
        yildiz(266,76,sv.yildiz[lv]&1);text(279,77,"KAÇ",C_WHITE,1);yildiz(266,90,sv.yildiz[lv]>>1&1);text(279,91,h,C_WHITE,1);yildiz(266,104,sv.yildiz[lv]>>2&1);rect_a(277,103,text_w(o,1)+4,11,C_INK,150);text(279,105,o,C_WHITE,1);
        int y=164; for(int z=1;z<64;z<<=1)if(q&z){ text(266,y,resto_kural_ad(z),RGB(140,210,255),1);y+=13;} if(!q)text(266,Y-20,"ISINMA TURU, TEHLİKE YOK",C_DIM,1); }
      else text(266,77,"HENÜZ GİREMEZSİN",C_DIM,1); }
    clip_off();
    for(int i=0;i<NLEV/3;i++)rect(68+i*16,218,12,4,i==sm?C_KICK:top>=KAPI[i]?RGB(120,112,160):RGB(54,48,80));
    { static const char*const Z[]={"NORMAL","KOLAY","ZOR"}; snprintf(b,sizeof b,"{S} ZORLUK: %s    {T} NASIL OYNANIR",Z[sv.zor]);text_c(365,217,b,C_WHITE,1); }
    text_c(240,246,ac?"YUKARI/AŞAĞI: MEKAN    SAĞ/SOL: SEMT    {X} GİR    {O} GERİ":"YUKARI/AŞAĞI: MEKAN    SAĞ/SOL: SEMT    {O} GERİ",C_WHITE,1);
}
static void help_draw(void){
    backdrop(0); rect_a(30,14,420,244,C_INK,170);frame(30,14,420,244,C_KICK);
    if(which==0){ text_c(240,26,RNAME[lv%NMEK],C_KICK,2);
        text(48,52,"1. YE",C_YEL,2);
        text(48,72,"SAĞ/SOL SEÇ, {X} BASILI TUT. HER YEMEK FARKLI GÜÇ VERİR.",C_WHITE,1);text(48,85,"GARSON BAKMADAN TAM SON ANDA BIRAK: BONUS!",C_KICK,1);text(48,98,"HAZIRSAN {O} KALK. HESAP GELMEDEN YETİŞ.",C_WHITE,1);
        text(48,118,"2. KAÇ",C_YEL,2);
        text(48,138,"{O} KOŞ   {S} FIRLAT   {T} YERE YAĞ DÖK",C_WHITE,1);text(48,151,"GARSONLARI KAYDIR, İKRAM TOPLA. KAPI KİLİTLİYSE ANAHTARI BUL.",C_WHITE,1);
        text(48,171,"3. KURTUL",C_YEL,2);
        text(48,191,"BAZEN SCOOTER: MAKAS VE TURBOYLA ARAYI AÇ.",C_WHITE,1);
        text(48,204,"BAZEN YAYA: {X} ZIPLA, AŞAĞI KAY, {O} DEPAR, {S} TEZGAH DEVİR.",C_WHITE,1); }
    else if(which==4){ text_c(240,26,"ONEGLE",C_KICK,2);
        text(48,50,"HER YABANCI AYRI BİR OYUN. SÜRE BİTMEDEN DEVAM ET!",C_YEL,1);
        text(48,70,"TANIYAN ÇIKARSA: BİR MESLEK UYDUR, YALANINI BOZMA.",C_WHITE,1);
        text(48,85,"AYNI KİŞİ SONRA GERİ GELİR: NE DEMİŞTİN, HATIRLA!",C_KICK,1);
        text(48,105,"AŞAĞI: SONRAKİ. MASKELİYİ, REKLAMCIYI, KÜFÜRBAZI GEÇ.",C_WHITE,1);
        text(48,120,"DÜZGÜN İNSANI GEÇERSEN SÜREN AZALIR.",C_DIM,1);
        text(48,140,"DİĞERLERİNDE EKRANDA YAZANI YAP:",C_WHITE,1);
        text(48,155,"BAKIŞMA, DAYI TAKLİDİ, SUÇÜSTÜ, FOTOĞRAF, HEYKEL,",C_WHITE,1);
        text(48,170,"DUA, YABANCI DİL, BALON.",C_WHITE,1);
        text(48,190,"UCUBE ÇIKARSA SAKIN GÜLME: SAÇMALARKEN {X} BASILI TUT.",C_YEL,1);
        text(48,208,"BAŞARDIKÇA SÜRE KAZANIRSIN.",C_KICK,1); }
    else if(which==3){ text_c(240,26,"ODA YAYINI",C_KICK,2);
        text(48,50,"CANLI YAYINDASIN, TROLLER SOHBETTEN MASAYA FIRLADI!",C_YEL,1);
        text(48,70,"SOL VEYA {S}: SOLA VUR      SAĞ VEYA {O}: SAĞA VUR",C_WHITE,1);
        text(48,85,"YAKLAŞINCA VUR. ERKEN VURURSAN ISKA!",C_DIM,1);
        text(48,105,"KALPLİ HAYRANA VURMA, HEDİYE GETİRİYOR!",RGB(255,140,190),1);
        text(48,125,"{X} DİSS GÜCÜ DOLUNCA: ODAYI BOŞALT",C_KICK,1);
        text(48,140,"YUKARI: CAMDAKİNİ KOVALA      AŞAĞI: BLENDERIN KAPAĞINI TUT",C_WHITE,1);
        text(48,155,"TUR SONUNDA PATRON: TUŞLARA SIRAYLA BAS, LAFI YAPIŞTIR!",C_WHITE,1);
        text(48,170,"{T} TROLÜ UÇURUNCA ÜSTÜNE LAF: PUAN KATLANIR,",RGB(255,120,190),1);text(48,185,"AMA YARIM SANİYE VURAMAZSIN!",C_DIM,1);
        text(48,203,"EGON BİTERSE YAYIN KAPANIR.",C_RED,1); }
    else if(which==2){ text_c(240,26,"YIKA BULAŞIKLARI!",C_KICK,2);
        text(48,50,"BULAŞIKÇILARIN BAŞINDA DUR, PAS TUTTURMA!",C_YEL,1);
        text(48,68,"SAĞ / SOL: EVYELER ARASINDA KOŞ",C_WHITE,1);
        text(48,83,"{X} BAĞIR: KAYTARANA VE KİRLİ TABAĞA",C_WHITE,1);
        text(48,98,"{O} ONAYLA: TABAK TERTEMİZSE",C_WHITE,1);
        text(48,113,"ÇALIŞANA BAĞIRMA, KÜSER!",C_DIM,1);
        text(48,133,"{T} GÜL: SOHBETE ŞAKA GELİNCE. SONRA {T} ABAN!",C_WHITE,1);
        text(48,148,"{S} BANLA: SOHBETE TROLL GELİNCE",C_WHITE,1);
        text(48,168,"YUKARI: ÇUBUK DOLUNCA KONTROLE GEL",C_KICK,1);
        text(48,188,"ARADA SÜRPRİZ OLAYLAR VAR: KONTROL, HEDİYE, SU, KAPIŞMA.",C_WHITE,1);
        text(48,203,"3 KEZ PAS TUTARSA YAYIN KAPANIR.",C_RED,1); }
    else { text_c(240,26,"SCOOTER",C_KICK,2);
        text(48,54,"SAĞ / SOL: YAT VE YÖN VER    {S} FREN",C_WHITE,1);
        text(48,72,"{X} ZIPLA. HAVADAYKEN TEKRAR {X}: 360 DÖNÜŞ",C_WHITE,1);text(48,85,"DÖNÜŞ BİTMEDEN YERE İNERSEN SENDELERSİN.",C_DIM,1);
        text(48,105,"KOMBO",C_YEL,2);text(48,125,"MAKAS, DÖNÜŞ VE ATLAYIŞ ÇARPANI x8'E KADAR BÜYÜTÜR.",C_WHITE,1);
        text(48,145,"TURBO",C_YEL,2);text(48,165,"ÇUBUK DOLUNCA {O}: ÖNÜNE GELEN ARABAYI UÇUR!",C_WHITE,1);
        text(48,185,"BAĞIŞ GÖREVLERİNİ YAP, BÖLGELERE HAZIR OL.",C_WHITE,1); }
    { static const char*const Z[]={"NORMAL","KOLAY","ZOR"}; const u32 zr[]={C_YEL,C_KICK,C_RED}; int w=which?250:170; rect(240-w/2,219,w,14,RGB(60,52,96)); if(sv.zor!=1)text(240-w/2+4,222,"<",C_WHITE,1); if(sv.zor!=2)text_r(240+w/2-4,222,">",C_WHITE,1);
        char z[64]; snprintf(z,sizeof z,which?"ZORLUK: %s   PUAN x%s":"ZORLUK: %s",Z[sv.zor],sv.zor==1?"0.7":sv.zor==2?"1.5":"1"); text_c(240,222,z,zr[sv.zor],1); }
    text_c(240,242,"{X} BAŞLA    {O} GERİ",C_KICK,1);
}
static void result_draw(void){
    char b[160]; backdrop(0); int win=which?newrec:res==WON;
    const char*h=which?(newrec?"YENİ REKOR!":which>=2?"YAYIN BİTTİ!":"DÜŞTÜN!"):res==WON?"HESAPTAN KAÇTIN!":"YAKALANDIN!";
    text_c(240,24,h,win?C_KICK:C_RED,4);
    if(which==4){ snprintf(b,sizeof b,"%d PUAN",om_score);text_c(240,72,b,C_WHITE,3);text_c(240,102,om_why,C_DIM,1);
        snprintf(b,sizeof b,"KİŞİ %d   GEÇİLEN %d   UCUBE %d   HATIRLANAN YALAN %d   KOMBO x%d",om_kisi,om_gec,om_ucube,om_hafiza,om_kombo);text_c(240,120,b,C_YEL,1);
        snprintf(b,sizeof b,"REKOR %d",sv.bestonegle);text_c(240,136,b,C_WHITE,1); }
    else if(which==3){ snprintf(b,sizeof b,"%d PUAN",oy_score);text_c(240,72,b,C_WHITE,3);text_c(240,102,oy_why,C_DIM,1);
        snprintf(b,sizeof b,"TROL %d    PATRON %d    TAM %d    ÇOCUK %d    KOMBO %d",oy_trol,oy_kapak,oy_tam,oy_cocuk,oy_kombo);text_c(240,120,b,C_YEL,1);
        snprintf(b,sizeof b,"REKOR %d",sv.bestoda);text_c(240,136,b,C_WHITE,1); }
    else if(which==2){ snprintf(b,sizeof b,"%d PUAN",yy_score);text_c(240,72,b,C_WHITE,3);text_c(240,102,yy_why,C_DIM,1);
        snprintf(b,sizeof b,"TUR %d    GÜLÜŞ %d    BAN %d    EN İYİ KOMBO x%d",yy_tur,yy_haha,yy_ban,yy_maxk);text_c(240,120,b,C_YEL,1);
        snprintf(b,sizeof b,"REKOR %d",sv.bestyayin);text_c(240,136,b,C_WHITE,1); }
    else if(which){ snprintf(b,sizeof b,"%d PUAN",sc_score);text_c(240,72,b,C_WHITE,3);text_c(240,102,sc_why,C_DIM,1);
        snprintf(b,sizeof b,"%d METRE    SİMİT %d    MAKAS %d    EN İYİ KOMBO x%d",sc_dist,sc_simit,sc_makas,sc_maxcombo);text_c(240,120,b,C_YEL,1);
        snprintf(b,sizeof b,"REKOR %d",sv.bestscore);text_c(240,136,b,C_WHITE,1); }
    else if(res==WON){ snprintf(b,sizeof b,"%d TL",resto_bill);text_c(240,62,b,C_YEL,3); char o[48],h[40]; resto_ozel(lv,o,sizeof o);snprintf(h,sizeof h,"HESAP %d TL",resto_hedef(lv)); const char*A[3]={"KAÇ",h,o};
        for(int k=0;k<3;k++)if(rt>20+k*14){ int X=90+k*150; yildiz(X-4,90,benzer>>k&1);text_c(X,104,A[k],benzer>>k&1?C_WHITE:C_DIM,1); if(yeniy>>k&1)text(X+10,91,"YENİ",C_KICK,1); }
        if(sv.seri>1){snprintf(b,sizeof b,"SERİ x%d! GELİR +%%%d",sv.seri,klik_carp-100);text_c(240,120,b,RGB(255,140,200),1);}
        int n=lv+1,top=yildiz_top(); if(n<NLEV){ if(lev_ok(n))snprintf(b,sizeof b,"SIRADAKİ: %s%s",RNAME[n%NMEK],n>=NMEK?" (GECE)":""); else snprintf(b,sizeof b,"%s%s İÇİN %d YILDIZ DAHA LAZIM",n>=NMEK?"GECE ":"",SEMT[n/3&3],KAPI[n/3]-top); text_c(240,134,b,lev_ok(n)?C_KICK:C_YEL,1);
            if(lev_ok(n)){snprintf(b,sizeof b,"%s: %s",RPATRON[n%NMEK],RSOZ[n%NMEK]);text_c(240,146,b,C_DIM,1);} } else text_c(240,134,"SON BÖLÜMÜ DE GEÇTİN! ŞEHİRDE ÖDENMEMİŞ HESAP KALMADI.",C_KICK,1); }
    else { snprintf(b,sizeof b,"%d TL",resto_bill);text_c(240,66,b,C_YEL,3);text_c(240,96,"HESABI BULAŞIK YIKAYARAK ÖDÜYORSUN",C_WHITE,1); snprintf(b,sizeof b,"%s: BU SEFER KAÇAMADIN!",RPATRON[lv%NMEK]);text_c(240,112,b,RGB(255,170,140),1);
        int e=resto_hedef(lv)-resto_bill; if(e>0)snprintf(b,sizeof b,"HESAP YILDIZINA %d TL KALMIŞTI",e); else snprintf(b,sizeof b,"HESAP YILDIZI HAZIRDI, BİR KAPI KALMIŞTI!"); text_c(240,128,b,C_YEL,1); }
    if(!which&&res==LOST){ person(200,222,2,1,P_EAT,T,genc());rect(214,200,80,22,RGB(180,186,200));rect(214,198,80,4,C_WHITE);for(int i=0;i<6;i++)oval(280,196-i*4,12,2,i&1?C_WHITE:RGB(214,218,228));for(int i=0;i<5;i++)disc(226+i*9,196-((T/6+i*3)%7),3,RGB(210,236,255)); }
    else person(240,226,2,1,which==1&&!newrec?P_FALL:P_WALK,T,genc());
    if(unl&2)text_c(240,158,"YENİ GÖRÜNÜM AÇILDI! EV GENCİM'E BAK",RGB(255,140,200),1);
    if(rt>25){ int w=text_w(sonsoz,1)+14,x=282; rect(x-1,170,w+2,19,C_INK);rect(x,171,w,17,C_WHITE);rect(x-5,180,6,4,C_WHITE);rect(x+1,172,w-2,15,RGB(90,24,40));text(x+7,176,sonsoz,C_YEL,1); }
    { char v[64]; snprintf(v,sizeof v,KLIK_AD ": %+d TAKİPÇİ",klik_son_tk);text(24,206,v,klik_son_tk>=0?C_KICK:C_RED,1);snprintf(v,sizeof v,"KAZANÇ: %d TL",klik_son_tl);text(24,218,v,C_YEL,1); static const char*const G[]={"BAĞIŞ","ABONE","REKLAM","SPONSOR"}; int Y=186; for(int k=0;k<4;k++)if(klik_gel[k]){snprintf(v,sizeof v,"%s %d",G[k],klik_gel[k]);text_r(W-24,Y,v,C_DIM,1);Y+=12;} }
    if(rt>80){ text(24,176,"SOHBET:",C_KICK,1);text(24,190,sontepki,C_WHITE,1); }
    snprintf(b,sizeof b,"EN YÜKSEK İZLEYİCİ: %d",peak);text_c(240,232,b,C_DIM,1);
    text_c(240,250,which||res!=WON||!(unl&1)?"{X} TEKRAR    {O} ANA MENÜ":"{X} SONRAKİ MEKAN    {O} ANA MENÜ",C_WHITE,1);
}
void game_draw(void){
    switch(scr){
    case TITLE:title_draw();break; case PICK:pick_draw();break; case HELP:help_draw();break;
    case RESTO:resto_draw();break; case SCOOT:scooter_draw();break; case KOSU:kosu_draw();break; case YAYIN:yayin_draw();break; case ODA:oda_draw();break; case ONEGLE:onegle_draw();break; case RESULT:result_draw();break; case DUZEN:duzen_draw();break; case KLIK:klik_draw();break; }
    if(paused){ rect_a(0,0,W,H,C_INK,170);text_c(240,100,"DURAKLADI",C_WHITE,4);text_c(240,146,"{X} DEVAM    {O} ANA MENÜ",C_YEL,1); }
    if(shake>0&&!paused){ int dx=rr(-1,1)*(shake>8?3:1),dy=rr(-1,1)*(shake>8?2:1);         // ekran sarsintisi
        if(dy>0)for(int y=H-1;y>=dy;y--)memcpy(fb+y*W,fb+(y-dy)*W,W*4); else if(dy<0)for(int y=0;y<H+dy;y++)memcpy(fb+y*W,fb+(y-dy)*W,W*4);
        if(dx)for(int y=0;y<H;y++)memmove(fb+y*W+(dx>0?dx:0),fb+y*W+(dx<0?-dx:0),(size_t)(W-(dx<0?-dx:dx))*4); }
    if(fade>0)rect_a(0,0,W,H,C_INK,fade*15);
}
