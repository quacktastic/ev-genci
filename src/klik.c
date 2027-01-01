// KLIK: oyundaki yayin uygulamasi. Modlarda yaptiklarina gore takipci, abone, bagis ve bildirim uretir;
// yayin kapaliyken de (menude ve oyun kapaliyken) hesap yasamaya devam eder.
#include "game.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
enum { BL_TAKIP,BL_ABONE,BL_HEDIYE,BL_BAGIS,BL_BIRAKTI,BL_KESIT,BL_ROZET,BL_BITTI,BL_BASKIN,BL_LAF,BL_YOKKEN,BL_YARIM,BL_SPONSOR };
enum { T_PANEL,T_YAYIN,T_BILDIRIM,T_ROZET,T_MAGAZA,NTAB };
static u32 kr=88675123u;                                   // oyunun rastgeleligine karismasin
static u32 kz(void){ kr^=kr<<13;kr^=kr>>17;kr^=kr<<5;return kr; }
static int kar(int a,int b){ return a+(int)(kz()%(u32)(b-a+1)); }
static float kf(void){ return (float)(kz()&0xFFFF)/65536.f; }
static const char*const AD[]={"DÖNERCİ 34","GECE KUŞU","ÇAYCI HASAN","SİMİTÇİ 06","TOSUN","BİDON","CANAN","KRAL İZLEYİCİ","EMRE34","PATATES","UYKUSUZ","KOLTUK BEKÇİSİ","TERLİK","ANNENİN OĞLU","PC KASASI","MAHMUT ABİ"};
static const char*const LAF[]={"YİNE Mİ SEN YA","ABİ İŞ BUL ARTIK","BU MU YAYIN YANİ","EGON EKRANA SIĞMIYOR","BAHANE KRALI","ODANI TOPLA ÖNCE","GICIKSIN AMA İZLİYORUM","ANNEN ÇAĞIRIYOR ABİ"};
static const char*const MODAD[]={"HESAP LÜTFEN","SCOOTER","BULAŞIK","ODA YAYINI","ONEGLE"};
static int acik,mod_,kare,bas_tk,bas_tl; static float artik;
static char tost[72]; static int tostt; static u32 tostc;
static int tab,kay,ayt;
int klik_son_tk,klik_son_tl,klik_gel[4],klik_carp=100;
static const char*const SPON[]={"GAZOZ KARDEŞLER","ENERJİ SUYU","MEGA KLAVYE"};

static void kisa(char*b,int n,int v){ if(v>=1000000)snprintf(b,(size_t)n,"%d.%dM",v/1000000,v/100000%10); else if(v>=10000)snprintf(b,(size_t)n,"%d.%dB",v/1000,v/100%10); else snprintf(b,(size_t)n,"%d",v); }   // B: bin
static void bil_yaz(const Bil*q,char*b,size_t n,u32*c){
    const char*a=AD[q->ad%(sizeof AD/sizeof*AD)]; char v[16]; kisa(v,sizeof v,q->say); *c=C_WHITE;
    switch(q->tip){
    case BL_TAKIP: if(q->say>1)snprintf(b,n,"%s VE %d KİŞİ TAKİP ETTİ",a,q->say-1); else snprintf(b,n,"%s TAKİP ETTİ",a); *c=C_KICK;break;
    case BL_ABONE: snprintf(b,n,"%s ABONE OLDU",a);*c=RGB(200,150,255);break;
    case BL_HEDIYE: snprintf(b,n,"%s %d ABONELİK HEDİYE ETTİ",a,q->say);*c=RGB(255,140,200);break;
    case BL_BAGIS: snprintf(b,n,"%s %d TL ATTI",a,q->say);*c=C_YEL;break;
    case BL_BIRAKTI: snprintf(b,n,"%s KİŞİ TAKİBİ BIRAKTI",v);*c=C_RED;break;
    case BL_KESIT: snprintf(b,n,"%s KESİTİN %s İZLENDİ",MODAD[q->ad%5],v);*c=RGB(120,200,255);break;
    case BL_ROZET: snprintf(b,n,"BAŞARIM: %s (+%d TL)",BAS[q->ad%NBAS].ad,BAS[q->ad%NBAS].tl);*c=C_YEL;break;
    case BL_BITTI: snprintf(b,n,"%s BİTTİ: +%s TAKİPÇİ",MODAD[q->ad%5],v);break;
    case BL_BASKIN: snprintf(b,n,"%s %s KİŞİYLE BASKIN ATTI",a,v);*c=RGB(255,160,90);break;
    case BL_LAF: snprintf(b,n,"%s: %s",a,LAF[q->say%(int)(sizeof LAF/sizeof*LAF)]);*c=RGB(255,150,120);break;
    case BL_YOKKEN: snprintf(b,n,"SEN YOKKEN %s TAKİPÇİ GELDİ",v);*c=C_KICK;break;
    case BL_SPONSOR: snprintf(b,n,"SPONSOR %s: %d TL",SPON[q->ad%3],q->say);*c=C_YEL;break;
    default: snprintf(b,n,"YAYINI YARIDA KESTİN: %s KİŞİ GİTTİ",v);*c=C_RED;break; }
}
static void bildir(int tip,int ad,int say){
    memmove(sv.bl+1,sv.bl,sizeof sv.bl-sizeof*sv.bl); sv.bl[0]=(Bil){tip,ad,say}; if(sv.bn<NBIL)sv.bn++; if(sv.okunmadi<99)sv.okunmadi++;
    if(acik&&tostt<20){ bil_yaz(sv.bl,tost,sizeof tost,&tostc);tostt=130; if(tip==BL_ABONE||tip==BL_HEDIYE||tip==BL_BAGIS||tip==BL_ROZET||tip==BL_SPONSOR)sfx(SFX_COIN); }
}
static int kisi(void){ return kar(0,(int)(sizeof AD/sizeof*AD)-1); }
static void takip(int n){ sv.takipci+=n; if(sv.takipci<0)sv.takipci=0; if(sv.takipci>9999999)sv.takipci=9999999; }
static void para(int n){ sv.kazanc+=n; if(sv.kazanc>99999999)sv.kazanc=99999999; sv.para+=n; if(sv.para>99999999)sv.para=99999999; }
static int yuz(int v,int e){ return v*(100+ekip_yuzde(e))/100; }
void bas_bak(void){ for(int i=0;i<NBAS;i++)if(!bas_var(i)&&bas_deger(i)>=BAS[i].hedef){ sv.bas[i>>5]|=1u<<(i&31);para(BAS[i].tl);odul_ver(BAS[i].odul);bildir(BL_ROZET,i,1); } }

int klik_taban(void){ int v=yuz(30+sv.takipci/20,E_KAM); return v>50000?50000:v; }      // yayin acilinca gelen izleyici
void klik_basla(int m){ acik=1;mod_=m;kare=0;artik=0;tostt=0;bas_tk=sv.takipci;bas_tl=sv.kazanc;klik_gel[0]=klik_gel[1]=klik_gel[2]=klik_gel[3]=0; }
void klik_olay(int tur,int guc){                            // live_event her cagrildiginda
    if(!acik||guc<2)return; float et=powf((float)(viewers>1?viewers:1),.5f);
    if(tur==CH_GOOD){
        artik+=et*(float)guc*.012f*(.5f+kf())*(float)(100+ekip_yuzde(E_ISIK))/100.f; int n=(int)artik; if(n>0){ artik-=(float)n;takip(n); if(tostt<=0&&kar(0,2)==0)bildir(BL_TAKIP,kisi(),n); }
        int z=kar(0,99);
        if(z<4){ sv.abone++;para(40);klik_gel[1]+=40;bildir(BL_ABONE,kisi(),1); }
        else if(z<7){ int tl=kar(1,10)*(viewers>2000?50:viewers>400?20:5);tl=yuz(tl,E_MIK);para(tl);klik_gel[0]+=tl;bildir(BL_BAGIS,kisi(),tl); }
        else if(z<8&&viewers>150){ int h=viewers>2000?kar(10,50):kar(2,8);sv.abone+=h;para(h*40);klik_gel[1]+=h*40;bildir(BL_HEDIYE,kisi(),h); }
        else if(z<9&&viewers>100){ int b=viewers/kar(2,5);live_kat(b);takip(b/12+1);bildir(BL_BASKIN,kisi(),b); }
    } else if(tur==CH_BAD){ artik-=et*(float)guc*.005f*kf(); int n=artik<0?(int)-artik:0; if(n>0){ artik+=(float)n;takip(-n); if(tostt<=0)bildir(BL_BIRAKTI,0,n); } else if(tostt<=0&&kar(0,3)==0)bildir(BL_LAF,kisi(),kar(0,7)); }
}
void klik_bitir(int skor,int iyi,int rekor){                // yayin sonu: gecmise yaz
    if(!acik)return;
    int b=(int)(sqrtf((float)(skor>0?skor:0))*.12f*(rekor?3.f:iyi?1.5f:1.f)*(float)klik_carp/100.f); takip(b);
    { int sn=kare/60>600?600:kare/60,ab=sv.abone*sn/90,re=(int)((float)yuz((peak+viewers)/2,E_PC)*(float)sn/60.f*.25f*(float)klik_carp/100.f),k=sv.takipci>=50000?2:sv.takipci>=5000?1:0,sp=sv.takipci>=500&&sn>=45?(k==2?2500:k?350:60):0;
      klik_gel[1]+=ab;klik_gel[2]=re;klik_gel[3]=sp;para(ab+re+sp); if(sp)bildir(BL_SPONSOR,k,sp); }
    sv.yayin++;sv.sure+=kare/60;sv.modlar|=1<<mod_; if(peak>sv.tepe)sv.tepe=peak; sv.izlenme+=peak+viewers; if(sv.izlenme<0||sv.izlenme>999999999)sv.izlenme=999999999;
    klik_son_tk=sv.takipci-bas_tk;klik_son_tl=sv.kazanc-bas_tl;
    memmove(sv.yy+1,sv.yy,sizeof sv.yy-sizeof*sv.yy); sv.yy[0]=(Yayin){mod_,skor,peak,klik_son_tk,klik_son_tl,kare/60,sv.takipci}; if(sv.yn<NYAY)sv.yn++;
    sv.isi=iyi?100+(rekor?60:0):klik_son_tk>0?50:-30;       // kesitler doner ya da unutulursun
    acik=0;bildir(BL_BITTI,mod_,klik_son_tk>0?klik_son_tk:0);bas_bak();
}
void klik_birak(void){ if(!acik)return; acik=0;tostt=0; int n=1+(sv.takipci-bas_tk)/4+sv.takipci/200; if(n<1)n=1; if(n>sv.takipci)n=sv.takipci; if(n>0){takip(-n);bildir(BL_YARIM,0,n);} sv.isi=-20;save_game(); }
void klik_arka(void){                                       // menudeyken: son yayinin etkisi surer
    if(++ayt%200)return;
    if(sv.isi>0){ sv.isi-=2; int z=kar(0,99); if(z<30){ int n=1+(int)((float)sv.takipci*.0004f*kf()*(float)sv.isi/50.f); takip(n);bildir(BL_TAKIP,kisi(),n); }
        else if(z<38&&sv.yn){ int iz=kar(3,40)*(sv.yy[0].tepe+20); sv.izlenme+=iz;takip(iz/900+1);bildir(BL_KESIT,sv.yy[0].mod,iz); }
        else if(z<42)bildir(BL_LAF,kisi(),kar(0,7)); bas_bak(); }
    else if(sv.isi<0){ sv.isi++; if(kar(0,99)<15&&sv.takipci>20){ int n=1+(int)((float)sv.takipci*.0005f*kf()); takip(-n);bildir(BL_BIRAKTI,0,n); } }
}
void klik_yukle(void){                                      // oyun kapaliyken gecen sure (en cok bir gun)
    acik=0; long s=(long)time(0); kr^=(u32)s*2654435761u; if(!kr)kr=1;
    if(sv.son>0&&s>sv.son&&sv.takipci>0){ long dk=(s-sv.son)/60; if(dk>1440)dk=1440; int n=(int)((float)sv.takipci*.00002f*(float)dk*(sv.isi>0?2.f:1.f)); if(n>0){takip(n);bildir(BL_YOKKEN,0,n);} }
}
void klik_kare(void){ if(acik)kare++; if(tostt>0)tostt--; }
void klik_tost(void){                                       // canli seridin ortasi
    if(tostt<=0)return; int w=text_w(tost,1)+12,x=212-w/2,y=tostt>120?(tostt-130)*-1-10:tostt<10?tostt-10:0;
    clip(0,0,W,16);rect(x,y+1,w,14,RGB(44,40,70));rect(x,y+1,2,14,tostc);text(x+7,y+5,tost,tostc,1);clip_off();
}

// ---- Uygulama ekrani ----
void klik_ac(void){ mag_ac();tab=sv.okunmadi?T_BILDIRIM:T_PANEL;kay=0; }
int klik_update(int dx,int dy){                             // 1: cik
    if(dx){ tab=(tab+dx+NTAB)%NTAB;kay=0;sfx(SFX_MOVE); }
    if(in.tpress&&in.ty>=30&&in.ty<50){ int t=(in.tx-8)/93; if(t>=0&&t<NTAB&&t!=tab){tab=t;kay=0;sfx(SFX_MOVE);} }
    int en=tab==T_YAYIN?sv.yn-6:tab==T_BILDIRIM?sv.bn-11:tab==T_ROZET?(NBAS+1)/2-4:0; if(en<0)en=0;
    if(dy){ kay+=dy; if(kay<0)kay=0; if(kay>en)kay=en; }
    if(tab==T_MAGAZA)mag_update(dy);
    if(tab==T_BILDIRIM)sv.okunmadi=0;
    if(in.pressed&B_O){ save_game();return 1; } return 0;
}
static void kutu(int x,int y,int w,const char*ad,const char*v,u32 c){ rect(x,y,w,38,RGB(28,31,36));rect(x,y,2,38,c);text(x+9,y+6,ad,C_DIM,1);text(x+9,y+19,v,c,2); }
void klik_telefon(int x,int y){                             // menudeki telefon
    char b[16]; rect(x-1,y-1,38,62,C_INK);rect(x,y,36,60,RGB(60,62,76));rect(x+2,y+4,32,50,RGB(14,16,18));rect(x+12,y+56,12,2,C_INK);
    rect(x+8,y+9,20,16,C_KICK); for(int i=0;i<5;i++)rect(x+15+i,y+12+i,1,9-i*2,C_INK);                  // oynat isareti
    kisa(b,sizeof b,sv.takipci);text_c(x+18,y+31,b,C_WHITE,1);text_c(x+18,y+42,"TKP",C_DIM,1);
    if(sv.okunmadi){ snprintf(b,sizeof b,"%d",sv.okunmadi);int w=text_w(b,1)+6; rect(x+36-w/2,y-5+(T/20&1),w,11,C_RED);text_c(x+36,y-3+(T/20&1),b,C_WHITE,1); }
}
void klik_draw(void){
    static const char*const TAB[]={"PANEL","YAYINLAR","BİLDİRİMLER","BAŞARIMLAR","MAĞAZA"}; char b[96],v[24];
    rect(0,0,W,H,RGB(14,16,18)); rect(0,0,W,26,RGB(22,25,28));text(10,6,KLIK_AD,C_KICK,2);
    text_r(W-12,5,genc_ad(),C_WHITE,1);kisa(v,sizeof v,sv.takipci);snprintf(b,sizeof b,"%s TAKİPÇİ",v);text_r(W-12,15,b,C_DIM,1);
    for(int i=0;i<NTAB;i++){ int x=8+i*93; rect(x,31,90,17,i==tab?RGB(40,46,52):RGB(22,25,28)); if(i==tab)rect(x,47,90,2,C_KICK); text_c(x+45,36,TAB[i],i==tab?C_WHITE:i==T_MAGAZA&&mag_ucuz()?C_YEL:C_DIM,1); }
    kisa(v,sizeof v,sv.para);snprintf(b,sizeof b,"CÜZDAN: %s TL",v);text_c(240,9,b,C_YEL,1);
    if(tab==T_PANEL){
        kisa(v,sizeof v,sv.takipci);kutu(10,56,110,"TAKİPÇİ",v,C_KICK);kisa(v,sizeof v,sv.abone);kutu(125,56,110,"ABONE",v,RGB(200,150,255));kisa(v,sizeof v,sv.tepe);kutu(240,56,110,"EN ÇOK İZLEYEN",v,RGB(120,200,255));kisa(v,sizeof v,sv.kazanc);snprintf(b,sizeof b,"%s TL",v);kutu(355,56,115,"KAZANÇ",b,C_YEL);
        snprintf(b,sizeof b,"%d",sv.yayin);kutu(10,99,110,"YAYIN",b,C_WHITE);snprintf(b,sizeof b,"%d SA %d DK",sv.sure/3600,sv.sure/60%60);kutu(125,99,110,"SÜRE",b,C_WHITE);kisa(v,sizeof v,sv.izlenme);kutu(240,99,110,"İZLENME",v,C_WHITE);
        snprintf(b,sizeof b,"%d/%d",yildiz_top(),NLEV*3);kutu(355,99,115,"KAÇIŞ YILDIZI",b,C_YEL);
        rect(10,142,460,104,RGB(22,25,28));text(18,148,"TAKİPÇİ GRAFİĞİ (SON YAYINLAR)",C_DIM,1);
        if(sv.yn<2)text_c(240,194,"GRAFİK İÇİN EN AZ İKİ YAYIN YAP",C_DIM,1);
        else { int lo=sv.yy[0].son,hi=lo; for(int i=0;i<sv.yn;i++){if(sv.yy[i].son<lo)lo=sv.yy[i].son;if(sv.yy[i].son>hi)hi=sv.yy[i].son;} if(hi==lo)hi++; int px_=0,py=0;
            for(int i=0;i<sv.yn;i++){ const Yayin*y=&sv.yy[sv.yn-1-i]; int X=64+i*390/(sv.yn-1),Y=234-(int)((float)(y->son-lo)/(float)(hi-lo)*66); if(i)thick(px_,py,X,Y,2,C_KICK); px_=X;py=Y; }
            for(int i=0;i<sv.yn;i++){ int X=64+i*390/(sv.yn-1),Y=234-(int)((float)(sv.yy[sv.yn-1-i].son-lo)/(float)(hi-lo)*66); disc(X,Y,2,C_WHITE); }
            kisa(v,sizeof v,hi);text(16,165,v,C_DIM,1);kisa(v,sizeof v,lo);text(16,231,v,C_DIM,1); }
    } else if(tab==T_YAYIN){
        if(!sv.yn)text_c(240,140,"HENÜZ YAYIN YOK. BİR MOD OYNA!",C_DIM,1);
        for(int i=0;i<6&&i+kay<sv.yn;i++){ const Yayin*y=&sv.yy[i+kay]; int Y=56+i*32; rect(10,Y,460,29,RGB(22,25,28));rect(10,Y,2,29,y->tk>=0?C_KICK:C_RED);
            text(20,Y+6,MODAD[y->mod%5],C_WHITE,1);snprintf(b,sizeof b,"%d DK %d SN",y->sure/60,y->sure%60);text(20,Y+18,b,C_DIM,1);
            snprintf(b,sizeof b,y->mod?"%d PUAN":"%d TL HESAP",y->skor);text(140,Y+6,b,C_YEL,1);kisa(v,sizeof v,y->tepe);snprintf(b,sizeof b,"%s İZLEYEN",v);text(140,Y+18,b,C_DIM,1);
            snprintf(b,sizeof b,"%+d TAKİPÇİ",y->tk);text_r(460,Y+6,b,y->tk>=0?C_KICK:C_RED,1);snprintf(b,sizeof b,"%d TL",y->tl);text_r(460,Y+18,b,C_DIM,1); }
    } else if(tab==T_BILDIRIM){
        if(!sv.bn)text_c(240,140,"BİLDİRİM YOK. YAYIN AÇ DA GELSİNLER!",C_DIM,1);
        for(int i=0;i<11&&i+kay<sv.bn;i++){ int Y=55+i*17; u32 c; bil_yaz(&sv.bl[i+kay],b,sizeof b,&c); rect(10,Y,460,15,i&1?RGB(18,21,24):RGB(24,27,31));rect(10,Y,2,15,c);text(20,Y+4,b,c,1); }
    } else if(tab==T_MAGAZA)mag_draw();
    else for(int i=0;i<8&&i+kay*2<NBAS;i++){ int k=i+kay*2,X=10+(i&1)*233,Y=53+i/2*48,var=bas_var(k),d=bas_deger(k),h=BAS[k].hedef; if(d>h||var)d=h; if(d<0)d=0;
        rect(X,Y,227,45,RGB(22,25,28));disc(X+19,Y+18,12,var?C_YEL:RGB(50,54,60));disc(X+19,Y+18,9,var?RGB(230,150,40):RGB(36,40,45));text_c(X+20,Y+15,var?"*":"?",var?C_WHITE:C_DIM,1);
        text(X+38,Y+5,BAS[k].ad,var?C_YEL:C_WHITE,1);text(X+38,Y+16,BAS[k].ne,C_DIM,1); kisa(v,sizeof v,BAS[k].tl); const char*o=odul_ad(BAS[k].odul); snprintf(b,sizeof b,*o?"%s TL + %s":"%s TL",v,o);text(X+38,Y+27,b,*o?RGB(255,140,200):RGB(200,180,110),1);
        if(!var){ char v2[16];kisa(v,sizeof v,d);kisa(v2,sizeof v2,h);snprintf(b,sizeof b,"%s/%s",v,v2);text_r(X+222,Y+5,b,C_DIM,1); } rect(X+6,Y+38,215,4,C_INK);rect(X+6,Y+38,(int)(215.f*(float)d/(float)h),4,var?C_YEL:C_KICK); }
    text_c(240,257,tab==T_PANEL?"SAĞ/SOL: SEKME    {O} GERİ":tab==T_MAGAZA?"SAĞ/SOL: SEKME    YUKARI/AŞAĞI: SEÇ    {X} AL, GİY    {O} GERİ":"SAĞ/SOL: SEKME    YUKARI/AŞAĞI: KAYDIR    {O} GERİ",C_DIM,1);
}
