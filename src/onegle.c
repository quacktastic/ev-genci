// ONEGLE: rastgele yabancilar, her biri ayri bir mini oyun. Sure bitmeden devam et. Asagi: SONRAKI.
#include "game.h"
#include <stdio.h>
#include <string.h>
int om_score,om_kisi,om_gec,om_hafiza,om_kombo,om_ucube; const char*om_why;
enum { M_YALAN,M_BAKIS,M_DAYI,M_BURUN,M_SS,M_HEYKEL,M_DUA,M_DIL,M_BALON,M_GEC,M_TEKRAR,M_GULME,M_N };
enum { S_ARA,S_BAGLAN,S_OYUN,S_SONUC };
enum { A_GOZLUK=1,A_BIYIK=2,A_SAKAL=4,A_UZUN=8,A_MASKE=16,A_SAPKA=32,A_KEL=64,A_KARANLIK=128,A_UCUBE=256 };   // ucube turu: acc>>9
enum { YM_DUZ,YM_GUL,YM_KIZ,YM_SAS,YM_KIRP };
static const char*const EMIR[M_N]={"YALANINI HATIRLA!","GÖZÜNÜ KAÇIRMA!","AYNISINI YAP!","SUÇÜSTÜ YAKALA!","GÜLERKEN ÇEK!","SAKIN KIPIRDAMA!","DOĞRU DUAYI ET!","ONUN DİLİNDE KONUŞ!","BALONLARI PATLAT!","","NE DEMİŞTİN?","SAKIN GÜLME!"};
static const char*const IPUCU[M_N]={"HEP AYNI MESLEĞE UYAN CEVABI SEÇ","SAĞ / SOL İLE ORTADA TUT","{X} {O} {S} {T} SIRASINI TEKRARLA","PARMAK BURNA GİRİNCE {X}","GÜLÜMSEYİNCE {X}","HİÇBİR TUŞA BASMA, KANMA!","SÖYLEDİĞİNE UYAN DUAYI SEÇ","BAYRAĞA BAK, DOĞRU KELİMEYİ SEÇ","ÜSTÜNDEKİ TUŞA BAS","","BU KİŞİYE HANGİ YALANI SÖYLEDİN?","SAÇMALARKEN {X} BASILI TUT, SONRA BIRAK NEFES AL"};
enum { U_UZAYLI,U_AT,U_PATATES,U_TENCERE,U_UCGOZ,U_VAMPIR,U_TERS,U_MUMYA,U_TAVUK,U_KOCA,U_N };
static const struct{const char*ad,*sel[1],*num[2];}UCB[U_N]={
 {"UZAYLI",{"DÜNYALI, WİFİ ŞİFRESİ NE?"},{"BİP BİP BLUP BLUP!","GEZEGENDE KİRA ÇOK!"}},{"AT KAFA",{"ARPA VAR MI ABİ?"},{"İHİHİHİHİ!","KİŞ KİŞ KİŞNERİM!"}},
 {"PATATES",{"BEN PATATESİM ABİ."},{"KIZARTMA BENİ!","PÜRE OLUYORUM!"}},{"TENCERE KAFA",{"TENCERE KAFAMA SIKIŞTI!"},{"DAN DAN DAN!","İÇERİSİ KARANLIK!"}},
 {"ÜÇ GÖZLÜ",{"GÖZ DOKTORU ÜÇ KAT ALDI."},{"GÖZÜM GÖZÜMÜ GÖRDÜ!","HANGİSİYLE KIRPSAM?"}},{"VAMPİR",{"KANSIZLIĞIM VAR ABİ."},{"SARIMSAKLI LAHMACUN!","DİŞİM DÜŞTÜ, MUHAHA!"}},
 {"TERS ADAM",{"SEN NİYE TERS DURUYORSUN?"},{"BEYNİM KULAĞIMDA!","TAVANA DÜŞTÜM!"}},{"MUMYA",{"TUVALET KAĞIDI BİTTİ ABİ."},{"SARMA OLDUM SARMA!","ÜÇ BİN YILDIR UYKUSUZUM!"}},
 {"TAVUK ADAM",{"GIT GIT, NASILSIN ABİ?"},{"GIT GIT GIDAAAK!","YUMURTLUYORUM ABİ!"}},{"KOCA KAFA",{"FİLTREM BOZULDU ABİ!"},{"KAFAM KAPIDAN GEÇMİYOR!","BÖÖÖ BÖÖÖ BÖÖÖ!"}}};
#define NLIE 6
static const char*const YALAN[NLIE]={"DİZİDE FİGÜRANIM, ÇAY GETİRİYORUM.","ŞİRKET KURDUM, YATIRIMCIYIM.","BERBERİM, DÜKKANIM VAR.","LOKANTADA BULAŞIKÇIYIM.","DOLMUŞ ŞOFÖRÜYÜM BABACIM.","EMLAKÇIYIM, EV SATIYORUM."};
static const struct{const char*q,*c[NLIE];}SORU[]={
 {"GÜNÜN NASIL GEÇİYOR ABİ?",{"SETTE 12 SAAT BEKLİYORUM.","TOPLANTIDAN TOPLANTIYA.","SAÇ KES, SAKAL KES.","KÖPÜK İÇİNDEYİM BÜTÜN GÜN.","SON DURAK, SONRA BAŞTAN.","ANAHTAR TAŞI, EV GEZDİR."}},
 {"KAÇ PARA KAZANIYORSUN?",{"GÜNDE 400 LİRA, BİR DE ROL.","BORSA ÇIKARSA ÇOK, DÜŞERSE AZ.","TIRAŞ BAŞI ALIYORUM.","TABAK BAŞI VERİYORLAR.","YOLCU NE UZATIRSA.","SATIŞTAN KOMİSYON."}},
 {"NİYE BU KADAR YORGUNSUN?",{"YÖNETMEN KIRK KERE ÇEKTİRDİ.","ORTAKLARLA KAVGA ETTİM.","BAYRAM TIRAŞI, SIRA BİTMİYOR.","TENCERENİN DİBİ ÇIKMADI.","TRAFİKTE KALDIM ÜÇ SAAT.","ASANSÖRSÜZ BEŞİNCİ KAT."}},
 {"KULAKLIK NİYE TAKIYORSUN?",{"YÖNETMENİ DUYMAM LAZIM.","BORSAYI CANLI DİNLİYORUM.","TIRAŞ MAKİNESİ KAFA ŞİŞİRİYOR.","TABAK ŞANGIRTISINDAN BIKTIM.","KORNA SESİNDEN BIKTIM.","KİRACILAR DURMADAN ARIYOR."}},
 {"BU YAYINCI KOLTUĞU DEĞİL Mİ?",{"DİZİNİN DEKORUNDAN KALMA.","PATRON KOLTUĞU O.","MÜŞTERİYİ BURADA TIRAŞ EDİYORUM.","LOKANTADAN HURDAYA ÇIKTI.","DOLMUŞTAN SÖKTÜM.","SATTIĞIM EVDEN KALDI."}}};
#define NSORU 5
static const char*const TANIDI[]={"SEN YAYINCI MISIN ABİ?","SENİ TİKTOK'TA GÖRDÜM GALİBA?","YÜZÜN ÇOK TANIDIK GELDİ?","SEN EV GENCİ DEĞİL MİSİN?"};
static const struct{const char*s,*c;}DUA[]={{"EVLENİYORUM ABİ!","ALLAH MUTLU MESUT ETSİN!"},{"KPSS'YE GİRDİM, BEKLİYORUM.","İNŞALLAH ATANIRSIN!"},{"YEMEK YİYORDUM TAM.","AFİYET OLSUN!"},{"BUGÜN HASTAYIM BİRAZ.","GEÇMİŞ OLSUN!"},{"YENİ DÜKKAN AÇTIM.","HAYIRLI İŞLER, BOL KAZANÇ!"},{"YARIN ASKERE GİDİYORUM.","HAYIRLI TEZKERELER!"},{"BEBEĞİMİZ OLDU ABİ!","ANALI BABALI BÜYÜSÜN!"},{"BERBERDEN YENİ GELDİM.","SIHHATLER OLSUN!"},{"YENİ EVE TAŞINDIK.","GÜLE GÜLE OTURUN!"},{"MEMLEKETE YOLA ÇIKIYORUM.","HAYIRLI YOLCULUKLAR!"},{"YENİ MONT ALDIM, BAK!","GÜLE GÜLE GİY!"},{"HAPŞUUU!","ÇOK YAŞA!"},{"SANA SARMA YAPTIM ABİ.","ELİNE SAĞLIK!"},{"UYKUM GELDİ, YATIYORUM.","ALLAH RAHATLIK VERSİN!"}};
#define NDUA 14
static const struct{const char*ad,*k[3];}DIL[]={{"ALMANYA",{"HALLO!","DANKE!","TSCHÜSS!"}},{"FRANSA",{"BONJOUR!","MERCI!","AU REVOIR!"}},{"İSPANYA",{"HOLA!","GRACIAS!","ADIOS!"}},{"İTALYA",{"BUONGIORNO!","GRAZIE!","ARRIVEDERCI!"}},{"JAPONYA",{"KONNICHIWA!","ARIGATO!","SAYONARA!"}},{"RUSYA",{"PRIVYET!","SPASIBO!","DO SVIDANIYA!"}},{"İNGİLTERE",{"HELLO!","THANK YOU!","GOODBYE!"}}};
#define NDIL 7
static const char*const DILQ[]={"SELAM VER!","TEŞEKKÜR ET!","VEDALAŞ!"};
static const char*const KANDIR[]={"{X} BAS ÇABUK!","BAĞIŞ GELDİ! {O}","CAMA VURUYORLAR!","{T} KAŞIN KAŞINDI!","SONRAKİ: AŞAĞI!","{S} YANIYOR EV!"};
static const char*const KABA[]={"HAYIRDIR, KİME BAKTIN?","NE BAKIYORSUN LAN?","SANA BAKTIM, HAYIRDIR?"};
#define MSEC(a) a[rnd()%(sizeof a/sizeof*a)]
static const int MB[]={B_X,B_O,B_S,B_T}; static const char*const MI[]={"{X}","{O}","{S}","{T}"};

static int mst,mt,mtip,mson,mson2,mend,mtm,mok,mkombo,mlv,ilkgec; static float msure; static int mkazanc,mpuan; static const char*mdogru;
static struct{uint32_t h;int acc,tur;const char*soz;int sozt,mood,moodt;}my_;     // karsidaki
static const char*msoz; static int msozt,mmood,mmoodt; static const char*mbuyuk; static int mbuyukt; static u32 mbuyukc;
// ortak mini oyun durumu
static int sec_[4],nsec,dogru,adim,nadim,sure1,sure0,yalan_,soru_; static const char*mq; static const char*mopt[4];
static float bp,bv,bitme; static int dz[7],ndz,dzi,dzf; static int elk,elt,yak,yakh; static int kan,kant,kdur;
static struct{int on,b;float x,y,v;u32 c;}bal[12]; static int balc,balp,balk,baln;
static float gul_,nef_; static int gfz,gft,gsay,gbit,gsah,uson; static const char*gyaz;   // gulmeme: gfz 0 sakin, 1 geliyor, 2 numara
static struct{uint32_t h;int acc,yalan,ne;}ani[4]; static int nani;       // yalan soylenenler sonra geri gelir

static void msoyle(const char*s,int k){ msoz=s;msozt=95;speak(s,k); }
static void osoy(const char*s){ my_.soz=s;my_.sozt=140;speak(s,0); }
static void myazi(const char*s,u32 c,int t){ mbuyuk=s;mbuyukc=c;mbuyukt=t; }
static int mcarp(void){ int m=1+mkombo/3; return m>8?8:m; }
static void mmo(int m,int t){ mmood=m;mmoodt=t; }
static void ymo(int m,int t){ my_.mood=m;my_.moodt=t; }
static int msec_sure(int k){ int s=k-mlv*12; if(s<k*55/100)s=k*55/100; return (int)(s*zf(1.3f,.8f)); }
static const char*const MBAH[]={"BIKTIM, HER GÜN AYNI HİKAYE!","YA SUS LAN SUS!","YAKIŞTIRAMADIM!","KAMERA DONDU, SAYILMAZ!"},*const MHAVA[]={"BİZ OYUNA GELMEYİZ!","TESCİLLENDİ BABA!","MESAJ İLETİLDİ!"};
static void sonuc(int ok,const char*yaz){ if(msozt<90){ if(!ok)msoyle(YSOZ(MBAH),1); else if(rnd()%3==0)msoyle(YSOZ(MHAVA),0); } 
    mok=ok;mst=S_SONUC;mt=0;mq=0;mpuan=0; if(ok){ mkombo++;om_kisi++;if(my_.acc&A_UCUBE)om_ucube++; if(mcarp()>om_kombo)om_kombo=mcarp(); int p=(ok==2?400:100)*mcarp();om_score+=p; float e=mtip==M_GEC?1.6f:7.6f-mlv*.34f; if(e<2.4f&&mtip!=M_GEC)e=2.4f; if(ok==2)e+=3; e*=zf(1.2f,.85f); msure+=e*60; if(msure>99*60)msure=99*60; mkazanc=(int)(e+.5f);
        myazi(yaz,C_KICK,60);mpuan=p;sfx(ok==2?SFX_WIN:SFX_COIN);mmo(FC_HAPPY,70);live_event(CH_GOOD,ok==2?20:9);ymo(YM_GUL,70); }
    else { mkombo=0;msure-=3*60;mkazanc=-3;myazi(yaz,C_RED,60);sfx(SFX_BAD);shake=10;mmo(FC_HIT,60);live_event(CH_BAD,6);ymo(YM_SAS,60); }
    if(om_kisi&&ok)mlv=om_kisi/4; if(mlv>14)mlv=14;
}
static void yeni_tip(void){          // rastgele yuz
    my_.h=rnd()*2654435761u^rnd(); my_.acc=0; my_.mood=YM_DUZ;my_.moodt=0;my_.soz=0;my_.sozt=0; uint32_t h=my_.h>>4; int r=(int)(h%10);
    if(r<3)my_.acc|=A_UZUN; else { if(h>>5&1)my_.acc|=A_BIYIK; if((h>>6&3)==0)my_.acc|=A_SAKAL; if((h>>8&7)==0)my_.acc|=A_KEL; if((h>>11&3)==0)my_.acc|=A_SAPKA; } if((h>>14&3)==0)my_.acc|=A_GOZLUK;
}
static void ucube_yap(void){ int u; do u=rr(0,U_N-1);while(u==uson); uson=u; my_.acc=A_UCUBE|u<<9; }
static void karistir(int n){ for(int i=n-1;i>0;i--){int j=rr(0,i),t=sec_[i];sec_[i]=sec_[j];sec_[j]=t;} }
static void secenek(int d,int toplam,int n){ nsec=n;sec_[0]=d; for(int i=1;i<n;i++){int a,ok;do{a=rr(0,toplam-1);ok=1;for(int k=0;k<i;k++)if(sec_[k]==a)ok=0;}while(!ok);sec_[i]=a;} karistir(n);dogru=d;sure0=sure1=msec_sure(toplam==NLIE?400:300);mt=0; }
static void soru_yalan(void){        // 0: yalani uydur, sonra ona uyan cevaplar
    if(adim==0){ mq=MSEC(TANIDI);nsec=3;for(int i=0;i<3;i++){int a,ok;do{a=rr(0,NLIE-1);ok=1;for(int k=0;k<i;k++)if(sec_[k]==a)ok=0;}while(!ok);sec_[i]=a;mopt[i]=YALAN[a];}dogru=-1;sure0=sure1=msec_sure(480);mt=0; }
    else { int s;do s=rr(0,NSORU-1);while(s==soru_);soru_=s;mq=SORU[s].q;secenek(yalan_,NLIE,mlv<2?3:4);for(int i=0;i<nsec;i++)mopt[i]=SORU[s].c[sec_[i]]; }
    speak(mq,0);
}
static void soru_dua(void){ int s;do s=rr(0,NDUA-1);while(s==soru_);soru_=s;mq=DUA[s].s;secenek(s,NDUA,mlv<2?3:4);for(int i=0;i<nsec;i++)mopt[i]=DUA[sec_[i]].c;speak(mq,0); }
static void soru_dil(void){ mq=DILQ[adim];secenek(soru_,NDIL,mlv<2?3:4);for(int i=0;i<nsec;i++)mopt[i]=DIL[sec_[i]].k[adim]; }
static void el_kur(void){ int r=(int)(rnd()%100); elk=r<44?1:r<63?2:r<82?3:0; elt=elk==1?52-(mlv>10?10:mlv)*2:elk?40:rr(18,44); yakh=0; }     // 1 burun, 2 kafa, 3 cene
static void oyun_basla(void){
    mst=S_OYUN;mt=0;mdogru=0;adim=0;soru_=-1;mq=0;nsec=0; my_.sozt=0;
    switch(mtip){
    case M_YALAN: nadim=2+(mlv>3);soru_yalan();break;
    case M_TEKRAR: mq="ABİ YİNE BEN! SEN NE İŞ YAPIYORDUN?";secenek(yalan_,NLIE,4);for(int i=0;i<4;i++)mopt[i]=YALAN[sec_[i]];speak(mq,0);break;
    case M_BAKIS: bp=0;bv=(rnd()&1)?.5f:-.5f;bitme=330;break;
    case M_DAYI: ndz=3+mlv/3;if(ndz>6)ndz=6;for(int i=0;i<ndz;i++)dz[i]=rr(0,3);dzi=0;dzf=0;sure0=sure1=70+ndz*52;break;
    case M_BURUN: case M_SS: yak=0;nadim=mtip==M_SS?2:3;sure0=sure1=60*11;el_kur();elk=0;elt=40;break;
    case M_HEYKEL: sure0=sure1=270;kant=50;kan=-1;break;
    case M_DUA: nadim=mlv<3?2:3;soru_dua();break;
    case M_DIL: nadim=mlv<3?2:3;soru_=mlv<3?(int[]){0,1,2,3,6}[rr(0,4)]:rr(0,NDIL-1);soru_dil();break;
    case M_GULME: gul_=0;nef_=100;gfz=0;gft=55;gsay=gbit=gsah=0;gyaz="";nadim=3+(mlv>4)+(mlv>9);break;
    case M_BALON: memset(bal,0,sizeof bal);balc=balp=balk=0;baln=8+(mlv>8?8:mlv)/2;break; }
}
static void baglan(void){
    int t; yeni_tip(); mst=S_BAGLAN;mt=0;sfx(SFX_OK);
    if(nani>0&&ani[0].ne<=om_kisi){ t=M_TEKRAR;my_.h=ani[0].h;my_.acc=ani[0].acc;yalan_=ani[0].yalan;memmove(ani,ani+1,sizeof ani-sizeof*ani);nani--; }
    else if(om_kisi==0&&mson<0)t=M_YALAN;
    else if(uson<0&&om_kisi>=2)t=M_GULME;          // ilk ucube erken gelsin
    else { int k=0; do{ int z=(int)(rnd()%100); t=z<22?M_GEC:z<40?M_GULME:rr(0,8); }while((t==mson||t==mson2)&&++k<40); }
    mson2=mson;mson=t;mtip=t; my_.tur=0;
    if(t==M_GULME||((t==M_YALAN||t==M_DUA||t==M_BALON||t==M_HEYKEL||t==M_DIL)&&om_kisi&&rnd()%100<22))ucube_yap();
    switch(t){
    case M_YALAN: osoy("BİR SANİYE... SENİ TANIYORUM!");ymo(YM_SAS,60);break;
    case M_TEKRAR: osoy("AA ABİ, YİNE SEN!");ymo(YM_GUL,60);break;
    case M_BAKIS: my_.acc=(my_.acc&~(A_UZUN|A_GOZLUK))|A_BIYIK;osoy(MSEC(KABA));ymo(YM_KIZ,9999);break;
    case M_DAYI: my_.acc=A_BIYIK|A_KEL;osoy("BÖYLE YAPABİLİYOR MUSUN YEĞENİM?");break;
    case M_BURUN: osoy("...");my_.sozt=0;break;
    case M_SS: osoy("ABİ SENİ ÇOK SEVİYORUM! FOTOĞRAF!");ymo(YM_GUL,50);break;
    case M_HEYKEL: my_.soz=0;break;
    case M_DUA: osoy("SELAM ABİ, NASILSIN?");ymo(YM_GUL,50);break;
    case M_DIL: osoy("???");break;
    case M_GULME: osoy(UCB[my_.acc>>9].sel[0]);break;
    case M_BALON: osoy("PARTİ VAR BURADA! VUHUUU!");ymo(YM_GUL,9999);break;
    case M_GEC: my_.tur=rr(0,3); if(my_.tur==0){my_.acc|=A_MASKE;osoy("...");} else if(my_.tur==1){my_.acc|=A_KARANLIK;osoy("KAMERAM BOZUK, SEN AÇ.");} else if(my_.tur==2)osoy("UCUZ TAKİPÇİ LAZIM MI?"); else {ymo(YM_KIZ,9999);osoy("#@!$ %&#! @#$!");} break; }
}
void onegle_start(void){
    om_ucube=0;uson=-1;om_score=om_kisi=om_gec=om_hafiza=0;om_kombo=1;om_why="";mson=mson2=-1;mend=mtm=mkombo=mlv=nani=ilkgec=0;mdogru=0;msure=60*60*zf(1.3f,.8f)+ekip_yuzde(E_NET)*60;msozt=mbuyukt=0;mmo(FC_CALM,0);memset(&my_,0,sizeof my_);mq=0;
    fx_reset();live_reset();music(8);mst=S_ARA;mt=0;msoyle("GEÇELİM BAKALIM, KİM VAR?",0);
}
static int secim(void){               // -1 yok, 0 yanlis, 1 dogru
    int b=-1; for(int i=0;i<nsec;i++)if(in.pressed&MB[i]){b=i;break;}
    mdogru=0; for(int i=0;i<nsec;i++)if(dogru>=0&&sec_[i]==dogru)mdogru=mopt[i];
    if(--sure1<=0)return 0; if(b<0||mt<10)return -1; if(dogru<0){yalan_=sec_[b];return 1;} return sec_[b]==dogru;
}
static void sonraki(void){           // asagi: gec
    if(mst==S_BAGLAN||mst==S_OYUN){ if(mtip==M_GEC){ om_gec++;ilkgec=1;msoyle((rnd()&1)?"İŞİ YOK, İŞ ÇIKARTIYOR!":"SENİ GEÇİYORUM EZİK!",1);sonuc(1,"İYİ GEÇTİN!"); } else { mkombo=0;msure-=2*60;mkazanc=-2;pop_add(120,90,C_RED,"AYIP OLDU... -2 SN");sfx(SFX_THROW);mst=S_ARA;mt=0;mq=0; } }
}
int onegle_update(void){
    live_tick();fx_tick();mtm++;mt++; if(msozt>0)msozt--; if(my_.sozt>0)my_.sozt--; if(mbuyukt>0)mbuyukt--; if(mmoodt>0)mmoodt--; if(my_.moodt>0&&--my_.moodt==0)my_.mood=YM_DUZ;
    if(mend)return --mend==0?LOST:RUNNING;
    if(mst!=S_SONUC)msure-=1; if(msure>0&&msure<600&&(int)msure%60==0)sfx(SFX_MOVE);
    if(msure<=0){ msure=0;mend=150;om_why="SÜRE BİTTİ, BAĞLANTI KOPTU";sfx(SFX_LOSE);music(0);shake=12;myazi("BAĞLANTI KOPTU!",C_RED,150);mmo(FC_HIT,200);mq=0;return RUNNING; }
    int asagi=in.pressed&B_DOWN;
    switch(mst){
    case S_ARA: if(mt>(mlv>5?26:38))baglan(); break;
    case S_BAGLAN: if(asagi&&mt>8){sonraki();break;}
        if(mtip==M_GEC){ int s=msec_sure(170); if(mt>=s){ static const char*const F[]={"MASKELİ KORKUTTU!","KARANLIKTAN BÖÖ!","REKLAM YEDİN!","KÜFÜR YEDİN!"}; msoyle("NE ALAKA LAN BU?",1);sfx(SFX_BIG);sonuc(0,F[my_.tur]); } }
        else if(mt>78||(mt>25&&(in.pressed&B_X)&&mtip!=M_HEYKEL))oyun_basla(); break;
    case S_OYUN: if(asagi&&mtip!=M_HEYKEL){sonraki();break;}
        switch(mtip){
        case M_YALAN: { int r=secim(); if(r==0){ osoy("YALAN SÖYLEME, ALLAH ÇARPAR!");ymo(YM_KIZ,80);sonuc(0,adim==0?"DONDUN KALDIN!":"YALANIN ÇIKTI!"); } else if(r==1){ for(int i=0;i<nsec;i++)if(sec_[i]==yalan_)msoyle(mopt[i],0); sfx(SFX_OK);mmo(FC_RUN,40);
                if(++adim>nadim){ if(nani<4){ani[nani].h=my_.h;ani[nani].acc=my_.acc;ani[nani].yalan=yalan_;ani[nani].ne=om_kisi+rr(3,5);nani++;} sonuc(1,"İNANDI!");my_.soz="TAMAM ABİ, BENZETMİŞİM.";my_.sozt=70; } else soru_yalan(); } break; }
        case M_TEKRAR: { int r=secim(); if(r==1){om_hafiza++;msoyle(YALAN[yalan_],0);sonuc(2,"HAFIZA MAŞALLAH!");} else if(r==0){osoy("GEÇEN BAŞKA DEMİŞTİN AMA!");sonuc(0,"YALANIN ÇIKTI!");ymo(YM_KIZ,80);} break; }
        case M_DUA: { int r=secim(); if(r==1){ for(int i=0;i<nsec;i++)if(sec_[i]==dogru)msoyle(mopt[i],0); sfx(SFX_OK);ymo(YM_GUL,60);if(++adim>=nadim)sonuc(1,"HAYIR DUASI ALDIN!");else soru_dua(); } else if(r==0){osoy("NE ALAKA ABİ YA?");sonuc(0,"YANLIŞ DUA!");} break; }
        case M_DIL: { int r=secim(); if(r==1){ for(int i=0;i<nsec;i++)if(sec_[i]==dogru)msoyle(mopt[i],0); sfx(SFX_OK);ymo(YM_GUL,60);if(++adim>=nadim)sonuc(1,"DİL BİLİYOR ADAM!");else soru_dil(); } else if(r==0)sonuc(0,"ANLAMADI Kİ!"); break; }
        case M_BAKIS: { int d=0; if((in.held&B_LEFT)||in.lx<-40)d=-1; if((in.held&B_RIGHT)||in.lx>40)d=1; float z=(1+mlv*.055f)*zf(.8f,1.2f); bv+=bp*.0016f*z+(rf()-.5f)*.34f*z+d*.17f; if(mt%70==0)bv+=((rnd()&1)?1.25f:-1.25f)*z; bv*=.972f; bp+=bv; bitme-=1;
            if(mt%110==60)osoy(MSEC(KABA)); if(bp>100||bp<-100){osoy("KORKTUN DEĞİL Mİ?");sonuc(0,"GÖZÜNÜ KAÇIRDIN!");} else if(bitme<=0){msoyle("HAYIRDIR KARDEŞ?",1);sonuc(1,"O KAÇIRDI!");} break; }
        case M_DAYI: if(dzf==0){ int h=mlv>6?22:30; if(mt%h==1){ if(dzi<ndz){sfx(NOTA(60+dz[dzi]*3));ymo(dz[dzi]==0?YM_GUL:dz[dzi]==1?YM_KIRP:dz[dzi]==2?YM_SAS:YM_KIZ,h-6);dzi++;} else {dzf=1;dzi=0;mt=0;} } }
            else { int b=-1;for(int i=0;i<4;i++)if(in.pressed&MB[i])b=i; if(--sure1<=0){osoy("UYUDUN MU YEĞENİM?");sonuc(0,"GEÇ KALDIN!");} else if(b>=0){ if(b==dz[dzi]){sfx(NOTA(60+b*3));mmo(b==0?FC_HAPPY:b==1?FC_TIRED:b==2?FC_PANIC:FC_KIZGIN,16);if(++dzi>=ndz){osoy("HELAL LAN, TEBRİK ETTİM!");sonuc(1,"DAYI ONAYLADI!");}} else {osoy("OLMADI YEĞENİM!");sonuc(0,"YAPAMADIN!");} } } break;
        case M_BURUN: case M_SS: { int ss=mtip==M_SS; if(--sure1<=0){sonuc(0,ss?"FOTOĞRAF ÇIKMADI!":"KAÇIRDIN!");break;}
            if(--elt<=0){ if(elk==1&&!yakh&&!ss)sfx(SFX_BLOCK); int e=elk; el_kur(); if(e)elk=0,elt=rr(16,44); if(ss)ymo(elk==1?YM_GUL:elk==2?YM_KIRP:elk==3?YM_SAS:YM_DUZ,elt); }
            if((in.pressed&B_X)&&mt>8){ if(elk==1&&!yakh){ yakh=1;yak++;elt=22;sfx(SFX_HIT);shake=4;if(ss){kdur=10;msoyle("SS AL, TAKİP ET!",0);} else msoyle((yak&1)?"KARIŞTIRMA BE BURNUNU!":"GÖRDÜM GÖRDÜM, AYIP!",1); if(!ss)ymo(YM_SAS,22); if(yak>=nadim){ if(!ss)osoy("KAŞINDI ABİ YA...");sonuc(1,ss?"ÇOK GÜZEL ÇIKTI!":"SUÇÜSTÜ!"); } }
                else if(!yakh){ sure1-=90;pop_add(120,80,C_RED,ss?"BULANIK ÇIKTI!":"BURNU DEĞİL Kİ!");sfx(SFX_BAD);mkombo=mkombo>0?mkombo-1:0; } } break; }
        case M_GULME: { int tut=(in.held&B_X)&&!gbit; const char*const*nm=UCB[my_.acc>>9].num; if(!(in.held&B_X))gbit=0;
            if(--gft<=0){ if(gfz==0){gfz=1;gft=mlv>6?18:26;gsah=mlv>1&&rnd()%100<24;sfx(SFX_MOVE);ymo(YM_SAS,gft);}
                else if(gfz==1&&!gsah){gfz=2;gft=rr(42,64)+(mlv>8?8:mlv);gyaz=nm[gsay&1];speak(gyaz,1);sfx(SFX_BIG);shake=5;ymo(YM_GUL,gft);}
                else { if(gfz==2)gsay++; gfz=0;gft=rr(46,84); if(gsay>=nadim){msoyle("BUNA MI GÜLECEĞİM? BAYAT!",0);sonuc(1,"GÜLMEDİN, HELAL!");break;} } }
            if(tut){ nef_-=gfz==2?1.05f:1.25f; if(nef_<=0){nef_=0;gbit=1;gul_+=22;sfx(SFX_BAD);pop_add(360,80,C_RED,"NEFES BİTTİ!");} }
            else { nef_+=1.5f;if(nef_>100)nef_=100; if(gfz==2)gul_+=(1.55f+mlv*.04f)*zf(.75f,1.25f); else if(gul_>0)gul_-=.12f; }
            if(gul_>=100){ msoyle("HA HA HA HA HA HA!",2);sonuc(0,"DAYANAMADIN, GÜLDÜN!");mmo(FC_GULUS,80);ymo(YM_GUL,80); } break; }
        case M_HEYKEL: if(--kant<=0){kan=rr(0,5);kant=rr(48,80);sfx((kan&1)?SFX_COIN:SFX_BELL);if(kan==2)shake=6;} if(mt>22&&(in.pressed&(B_X|B_O|B_S|B_T|B_UP|B_DOWN|B_LEFT|B_RIGHT|B_L|B_R)))sonuc(0,"KIPIRDADIN!"); else if(--sure1<=0){msoyle("SENDEN HEYKEL BİLE OLMAZ!",0);sonuc(1,"HEYKEL PES ETTİ!");} break;
        case M_BALON: { int ar=36-(mlv>10?10:mlv)*2; if(mt%ar==1&&balc<baln){ for(int i=0;i<12;i++)if(!bal[i].on){ static const u32 C[]={RGB(230,60,80),RGB(70,140,240),RGB(250,190,50),RGB(150,90,220),RGB(70,200,110)}; bal[i].on=1;bal[i].b=rr(0,3);bal[i].x=rr(26,216);bal[i].y=176;bal[i].v=.78f+mlv*.035f+rf()*.25f;bal[i].c=C[rnd()%5];balc++;break; } }
            int b=-1;for(int i=0;i<4;i++)if(in.pressed&MB[i])b=i; if(b>=0){ int k=-1; for(int i=0;i<12;i++)if(bal[i].on&&bal[i].b==b&&bal[i].y<172&&(k<0||bal[i].y<bal[k].y))k=i; if(k>=0){bal[k].on=0;balp++;burst((int)bal[k].x,(int)bal[k].y,12,bal[k].c);sfx(SFX_HIT);if(balp%4==1)msoyle("PATLATIN BALONLARI!",1);} else {sfx(SFX_BAD);balk++;pop_add(120,90,C_RED,"O TUŞ YOK!");} }
            int var=0; for(int i=0;i<12;i++)if(bal[i].on){var=1;bal[i].y-=bal[i].v;if(bal[i].y<40){bal[i].on=0;balk++;sfx(SFX_SQUAWK);}} if(balk>2)sonuc(0,"BALONLAR KAÇTI!"); else if(!var&&balc>=baln){msoyle("BASKIN YOLLUYORUM ŞİMDİ!",1);sonuc(1,"PARTİ BİTTİ!");} break; }
        } break;
    case S_SONUC: if(kdur>0)kdur--; if(mt>(mok?62:80)||(mt>24&&asagi)){mst=S_ARA;mt=0;} break;
    }
    if(kdur>0&&mst==S_OYUN)kdur--;
    return RUNNING;
}

// ---- Cizim ----
static int zx,zy,zs,zters; static void Z(int x,int y,int w,int h,u32 c){ if(zters)y=2-y-h; rect(zx+x*zs,zy+y*zs,w*zs,h*zs,c); }
static void yabanci(int cx,int cy,int s,uint32_t h,int acc,int mood){       // onden rastgele yuz
    static const u32 TEN[]={RGB(244,206,172),RGB(232,184,146),RGB(206,152,112),RGB(168,116,82)},SAC[]={RGB(36,28,30),RGB(84,54,36),RGB(150,96,50),RGB(214,176,90),RGB(150,150,158),RGB(128,46,40)},GIY[]={RGB(196,60,60),RGB(60,110,190),RGB(70,150,100),RGB(220,170,60),RGB(130,90,170),RGB(90,96,110)};
    u32 t=TEN[h>>17&3],c=SAC[(h>>19)%6],g=GIY[(h>>22)%6],sh=mix(t,RGB(120,50,40),56),d=mix(c,C_INK,70); zx=cx;zy=cy;zs=s;
    if(acc&A_UZUN)Z(-11,-9,22,26,d);
    Z(-15,14,30,16,g);Z(-15,14,6,16,mix(g,C_INK,60));Z(-4,10,8,6,sh); if(h>>25&1)for(int i=0;i<4;i++)Z(-15,17+i*3,30,1,mix(g,C_WHITE,70));
    Z(-9,1,2,4,sh);Z(7,1,2,4,sh);Z(-8,-7,16,18,t);Z(-7,11,14,1,sh);
    if(!(acc&A_KEL)){Z(-9,-11,18,5,c);Z(-8,-12,15,1,c);Z(-9,-7,2,(acc&A_UZUN)?14:5,c);Z(7,-7,2,(acc&A_UZUN)?14:5,c);Z(-6,-7,(int)(h>>26&3)*2+4,2,c);} else {Z(-9,-4,1,5,c);Z(8,-4,1,5,c);Z(-3,-6,3,1,mix(t,C_WHITE,90));}
    if(acc&A_SAPKA){Z(-10,-13,20,6,mix(g,C_INK,40));Z(-12,-8,24,2,mix(g,C_INK,90));}
    if(acc&A_MASKE){ Z(-9,-11,18,23,RGB(40,42,50));Z(-10,-6,20,14,RGB(40,42,50));for(int i=0;i<8;i++)Z(-8+(i*5)%15,-9+(i*7)%19,3,2,RGB(62,72,58));Z(-7,-1,14,4,t); }
    // goz, kas
    int k=mood==YM_KIZ?1:mood==YM_SAS?-2:0; if(!(acc&A_MASKE)){Z(-6,-3+k,4,1,d);Z(2,-3+k,4,1,d);if(k==1){Z(-4,-1,2,1,d);Z(2,-1,2,1,d);}}
    if(mood==YM_GUL){Z(-6,1,1,1,C_INK);Z(-5,0,2,1,C_INK);Z(-3,1,1,1,C_INK);Z(2,1,1,1,C_INK);Z(3,0,2,1,C_INK);Z(5,1,1,1,C_INK);} else if(mood==YM_KIRP||(T+(int)(h&127))%170<5){Z(-6,1,4,1,C_INK);Z(2,1,4,1,C_INK);}
    else {Z(-6,0,4,mood==YM_SAS?3:2,C_WHITE);Z(2,0,4,mood==YM_SAS?3:2,C_WHITE);int b=mood==YM_DUZ?(T/50+(int)(h&3))%3-1:0;Z(-5+b,0,2,2,C_INK);Z(3+b,0,2,2,C_INK);}
    if(acc&A_GOZLUK){Z(-7,-1,6,1,C_INK);Z(-7,3,6,1,C_INK);Z(-7,-1,1,5,C_INK);Z(-2,-1,1,5,C_INK);Z(1,-1,6,1,C_INK);Z(1,3,6,1,C_INK);Z(1,-1,1,5,C_INK);Z(6,-1,1,5,C_INK);Z(-1,0,2,1,C_INK);}
    if(acc&A_MASKE)return;
    Z(-1,2,2,3,sh); if(acc&A_SAKAL){Z(-8,6,16,6,d);Z(-8,2,1,5,d);Z(7,2,1,5,d);Z(-6,12,12,1,d);} if(acc&A_BIYIK)Z(-4,5,8,2,d);
    if(mood==YM_GUL){Z(-4,7,8,3,RGB(120,30,40));Z(-4,7,8,1,C_WHITE);} else if(mood==YM_SAS)Z(-2,7,4,4,RGB(120,30,40)); else if(mood==YM_KIZ){Z(-4,8,8,1,RGB(120,30,40));Z(-4,9,1,1,RGB(120,30,40));Z(3,9,1,1,RGB(120,30,40));} else if(my_.sozt>40&&(T/6&1))Z(-2,7,4,2,RGB(120,30,40)); else Z(-3,8,6,1,RGB(170,86,80));
}
static void goz(int x,int y,int g,int b,int m){ if(m==YM_GUL){Z(x,y+1,1,1,C_INK);Z(x+1,y,g-2,1,C_INK);Z(x+g-1,y+1,1,1,C_INK);return;} Z(x,y,g,b,C_WHITE);Z(x+(g-2)/2+((T/40)%3-1)*(g>3),y+(b-2)/2,2,2,C_INK); }
static void agiz(int x,int y,int w,int m,int kon){ if(m==YM_GUL){Z(x,y,w,4,RGB(110,24,36));Z(x,y,w,1,C_WHITE);Z(x+w/2-1,y+2,3,4,RGB(240,110,130));} else if(kon||m==YM_SAS)Z(x+1,y,w-2,3,RGB(110,24,36)); else Z(x,y,w,1,RGB(110,24,36)); }
static void ucube(int cx,int cy,int s,uint32_t h,int u,int m){          // kostumlu, filtreli, uzayli... hepsi hayal urunu
    static const u32 GIY[]={RGB(196,60,60),RGB(60,110,190),RGB(70,150,100),RGB(220,170,60),RGB(130,90,170),RGB(90,96,110)}; u32 g=GIY[(h>>22)%6]; int k=my_.sozt>40&&(T/6&1),sal=m==YM_GUL?(T/4&1)*2-1:0;
    if(u==U_TERS){ zters=1;yabanci(cx,cy+4,s,h,A_BIYIK,m==YM_GUL?YM_GUL:YM_SAS);zters=0;return; }
    zx=cx;zy=cy;zs=s;
    if(u!=U_TAVUK){Z(-15,14,30,16,u==U_MUMYA?RGB(226,220,200):u==U_VAMPIR?RGB(24,20,30):u==U_UZAYLI?RGB(150,160,180):g);Z(-4,10,8,6,u==U_UZAYLI?RGB(80,170,70):u==U_UCGOZ?RGB(130,80,180):RGB(200,150,112));}
    switch(u){
    case U_UZAYLI: { u32 y=RGB(104,206,88),d=RGB(66,150,60); Z(-7,-14+sal,1,4,d);Z(6,-14-sal,1,4,d);Z(-8,-15+sal,3,2,C_YEL);Z(5,-15-sal,3,2,C_YEL);Z(-10,-11,20,14,y);Z(-8,3,16,5,y);Z(-5,8,10,4,y);Z(-10,-11,3,14,d); Z(-8,-4,6,6,C_INK);Z(2,-4,6,6,C_INK);Z(-7,-3,2,2,C_WHITE);Z(3,-3,2,2,C_WHITE);Z(-1,4,1,1,d);Z(1,4,1,1,d);agiz(-3,7,6,m,k);break; }
    case U_AT: { u32 a=RGB(150,100,60),d=RGB(96,60,36); Z(-8,-15,3,5,a);Z(5,-15,3,5,a);Z(-7,-11,14,12,a);Z(-2,-14,4,12,d);Z(-6,1,12,6,a);Z(-8,5+(m==YM_GUL),16,8,RGB(206,164,124));Z(-5,7,2,2,d);Z(3,7,2,2,d);goz(-8,-6,4,4,m==YM_GUL?0:m);goz(4,-6,4,4,m==YM_GUL?0:m);if(m==YM_GUL||k){Z(-6,10,12,4,C_WHITE);for(int i=0;i<5;i++)Z(-4+i*2,10,1,4,RGB(170,160,150));Z(-6,12,12,1,RGB(110,24,36));}else Z(-5,11,10,1,d);break; }
    case U_PATATES: { u32 p=RGB(206,160,92),d=RGB(160,116,60); Z(-9,-12,17,4,p);Z(-11,-9,22,19,p);Z(-9,10,19,4,p);Z(-11,-3,3,11,d);Z(-6,-10,2,1,d);Z(6,-8,2,2,d);Z(7,6,2,1,d);Z(-7,9,2,1,d);Z(0,11,2,1,d);Z(-1,-15,1,4,RGB(70,170,80));Z(0,-15,3,2,RGB(70,170,80));goz(-6,-3+sal,4,3,m);goz(3,-3-sal,4,3,m);agiz(-4,4,9,m,k);break; }
    case U_TENCERE: { u32 c=RGB(170,176,190),d=RGB(110,116,130); Z(-8,3,16,9,RGB(222,170,130));agiz(-4,7,8,m,k);Z(-10,-12+sal,20,15,c);Z(-10,-12+sal,4,15,d);Z(7,-11+sal,1,12,C_WHITE);Z(-12,2+sal,24,2,d);Z(-15,-6+sal,5,3,C_INK);Z(10,-6+sal,5,3,C_INK);Z(-4,-15+sal,8,3,d);Z(-2,0,1,3,C_INK);if((T/20)%3==0){Z(12,-13,3,1,C_YEL);Z(-15,-12,3,1,C_YEL);}break; }
    case U_UCGOZ: { u32 y=RGB(168,110,214),d=RGB(120,70,170); Z(-9,-11,18,23,y);Z(-9,-11,3,23,d);Z(-11,-13,4,5,d);Z(7,-13,4,5,d);goz(-7,-1+sal,5,4,m==YM_GUL?0:m);goz(2,-1-sal,5,4,m==YM_GUL?0:m);if((T/50)%4)goz(-3,-8,6,5,0);else Z(-3,-5,6,1,C_INK);agiz(-4,6,8,m,k);break; }
    case U_VAMPIR: { u32 t=RGB(222,220,232); Z(-15,6,6,12,RGB(170,24,44));Z(9,6,6,12,RGB(170,24,44));Z(-8,-9,16,21,t);Z(-10,-1,2,4,t);Z(8,-1,2,4,t);Z(-9,-12,18,5,C_INK);Z(-9,-8,3,5,C_INK);Z(6,-8,3,5,C_INK);Z(-1,-7,2,3,C_INK);Z(-6,-3,4,1,C_INK);Z(2,-3,4,1,C_INK);if(m==YM_GUL){goz(-6,0,4,2,m);goz(2,0,4,2,m);}else{Z(-6,0,4,2,RGB(230,50,60));Z(2,0,4,2,RGB(230,50,60));Z(-5,0,2,2,C_INK);Z(3,0,2,2,C_INK);}agiz(-4,6,8,m,k);Z(-3,7,1,3,C_WHITE);if(m!=YM_GUL)Z(2,7,1,3,C_WHITE);break; }
    case U_MUMYA: { u32 b=RGB(236,230,212),d=RGB(196,188,164); Z(-9,-12,18,25,b);for(int i=0;i<8;i++)Z(-9+(i&1)*4,-10+i*3,14,1,d);for(int i=0;i<5;i++)Z(-15+(i&1)*5,16+i*3,24,1,d);Z(-8,-3,16,5,RGB(70,60,56));goz(-6,-2,4,3,m==YM_GUL?0:m);goz(2,-2,4,3,m==YM_GUL?0:m);if(m==YM_GUL||k)agiz(-4,6,8,m,k);Z(9,4,2,9+(T/14&3),b);Z(11,12+(T/14&3),3,2,b);break; }
    case U_TAVUK: { u32 w=RGB(246,240,226),d=RGB(210,200,180); Z(-15,13,30,17,w);for(int i=0;i<6;i++)Z(-13+i*5,17+(i&1)*4,3,2,d);if(m==YM_GUL){Z(-19,8+sal*3,5,14,w);Z(14,8-sal*3,5,14,w);}Z(-9,-10,18,24,w);Z(-4,-15,3,5,C_RED);Z(-1,-14,3,4,C_RED);Z(2,-13,3,3,C_RED);Z(-6,-4,12,9,RGB(222,170,130));goz(-5,-3,4,3,m==YM_GUL?0:m);goz(1,-3,4,3,m==YM_GUL?0:m);Z(-3,1,6,2,RGB(250,170,40));Z(-2,m==YM_GUL||k?5:3,4,2,RGB(226,130,30));Z(-2,8,2,4,C_RED);Z(1,8,2,4,C_RED);break; }
    default: { u32 t=RGB(240,196,160),d=RGB(204,146,112); int b=m==YM_GUL?2:0; Z(-13-b,-14,26+b*2,17,t);Z(-9,3,18,9,t);Z(-13-b,-14,26+b*2,3,RGB(70,46,34));Z(-13-b,-11,4,4,RGB(70,46,34));goz(-11-b,-6+sal,8,7,0);goz(3+b,-6-sal,8,7,0);Z(-1,1,2,2,d);agiz(-2,6,4,m,k);break; } }
}
static void bayrak(int i,int x,int y,int w,int h){
    static const u32 B3[4][3]={{RGB(20,20,24),RGB(220,30,40),RGB(255,206,0)},{RGB(30,60,170),C_WHITE,RGB(220,40,50)},{RGB(200,30,40),RGB(250,196,20),RGB(200,30,40)},{RGB(20,140,70),C_WHITE,RGB(210,40,50)}};
    rect(x-1,y-1,w+2,h+2,C_INK);
    if(i<0){ rect(x,y,w,h,RGB(214,28,38));int r=h/3;disc(x+w*2/5,y+h/2,r,C_WHITE);disc(x+w*2/5+r/3,y+h/2,r*4/5,RGB(214,28,38));rect(x+w*2/3-1,y+h/2-1,r/2+1,r/2+1,C_WHITE); }
    else if(i==0||i==2){ int a=i==2?h/4:h/3;rect(x,y,w,h,B3[i][1]);rect(x,y,w,a,B3[i][0]);rect(x,y+h-a,w,a,B3[i][2]); }
    else if(i==1||i==3){ rect(x,y,w,h,B3[i][1]);rect(x,y,w/3,h,B3[i][0]);rect(x+w-w/3,y,w/3,h,B3[i][2]); }
    else if(i==4){ rect(x,y,w,h,C_WHITE);disc(x+w/2,y+h/2,h*3/10,RGB(200,20,50)); }
    else if(i==5){ rect(x,y,w,h/3,C_WHITE);rect(x,y+h/3,w,h/3,RGB(30,70,180));rect(x,y+h/3*2,w,h-h/3*2,RGB(210,40,50)); }
    else { rect(x,y,w,h,RGB(20,40,120));clip(x,y,w,h);thick(x,y,x+w,y+h,h/5,C_WHITE);thick(x+w,y,x,y+h,h/5,C_WHITE);rect(x+w/2-w/8,y,w/4,h,C_WHITE);rect(x,y+h/2-h/6,w,h/3,C_WHITE);rect(x+w/2-w/14,y,w/7,h,RGB(200,20,40));rect(x,y+h/2-h/10,w,h/5,RGB(200,20,40));clip_off(); }
}
static void yabanci_oda(void){
    static const u32 D[]={RGB(196,184,160),RGB(150,170,190),RGB(190,160,170),RGB(160,180,150),RGB(120,120,140)}; uint32_t h=my_.h; u32 d=D[(h>>7)%5]; rect(4,34,234,136,d);rect(4,130,234,40,mix(d,C_INK,50));
    if(h>>10&1){rect(18,44,46,40,RGB(110,80,60));rect(21,47,40,34,RGB(170,210,240));rect(40,47,2,34,RGB(110,80,60));} else {rect(16,60,60,3,RGB(110,76,50));for(int i=0;i<7;i++)rect(19+i*8,46+(int)((h>>i)&3),6,14-(int)((h>>i)&3),i%3==0?RGB(190,60,60):i%3==1?RGB(60,100,170):RGB(220,190,90));}
    if(h>>11&1){rect(184,40,4,20,RGB(80,80,90));rect(172,58,28,14,RGB(250,220,140));} else {rect(178,46,38,48,RGB(90,60,50));rect(181,49,32,42,mix(d,RGB(255,120,80),120));}
    if(h>>12&1){rect(190,120,40,50,RGB(120,84,60));rect(194,124,32,3,RGB(90,60,40));}
}
static void altyazi(int x,const char*s,u32 c);
static void video_sol(void){
    clip(4,34,234,136);
    if(mst==S_ARA){ for(int i=0;i<260;i++){int g=rr(20,110);rect(4+rr(0,230),34+rr(0,132),5,2,RGB(g,g,g));} rect_a(36,88,170,28,C_INK,200);text_c(121,94,"YABANCI ARANIYOR",C_WHITE,1);for(int i=0;i<3;i++)disc(109+i*12,108,(T/10%3)==i?3:2,(T/10%3)==i?C_KICK:C_DIM);clip_off();return; }
    if(my_.acc&A_KARANLIK){ rect(4,34,234,136,RGB(10,9,14));if(T/30&1){rect(108,94,8,4,C_WHITE);rect(126,94,8,4,C_WHITE);rect(111,95,2,2,C_INK);rect(129,95,2,2,C_INK);} if(mst==S_SONUC&&!mok)yabanci(121,96,5,my_.h,my_.acc&~A_KARANLIK,YM_SAS);clip_off();return; }
    yabanci_oda(); int s=4,cy=96,cx=121; if(mtip==M_BAKIS&&mst==S_OYUN){s=mt>180?5:4;cx+=(T/2&1);} if(mtip==M_GEC&&my_.tur==0){int y=mt/12;s=4+(mst==S_BAGLAN?(y>8?3:y>4?1:0):2);cx=86+mt/3;if(cx>121)cx=121;}
    int donuk=mtip==M_HEYKEL&&mst==S_OYUN; int bob=donuk?0:(T/22&1); if(mtip==M_BALON)bob=(T/6&1)*4;
    int t0=T; if(donuk)T=60; if(my_.acc&A_UCUBE){ if(mtip==M_GULME&&mst==S_OYUN&&gfz==2){s=5;cx+=(int)(sinf(T*.35f)*16);cy+=(int)(sinf(T*.7f)*6)-14;} ucube(cx,cy+bob,s,my_.h,my_.acc>>9,my_.mood); }
    else yabanci(cx,cy+bob,s,my_.h,my_.acc,my_.mood);
    T=t0; if(my_.acc&A_UCUBE&&mst!=S_SONUC){ const char*a=UCB[my_.acc>>9].ad;int w=text_w(a,1)+8;rect(6,36,w,12,RGB(150,50,190));text(10,38,a,C_WHITE,1); }
    if(mtip==M_GULME&&mst==S_OYUN&&gfz){ if(gfz==1)text_c(121,142,"GELİYOR...",C_YEL,2);else altyazi(121,gyaz,(T/4&1)?C_YEL:C_WHITE); }
    if(mtip==M_BURUN&&mst==S_OYUN&&elk){ static const int EX[]={0,121,152,121},EY[]={0,108,56,136}; static const u32 TEN[]={RGB(244,206,172),RGB(232,184,146),RGB(206,152,112),RGB(168,116,82)}; u32 t=TEN[my_.h>>17&3]; int x=EX[elk]+(T/4&1)*2,y=EY[elk]; thick(x+30,176,x+10,y+14,13,C_INK);rect(x,y+2,20,18,C_INK);rect(x-3,y-2,9,12,C_INK);thick(x+30,176,x+10,y+14,10,mix(t,C_INK,40));rect(x+2,y+4,16,14,t);rect(x-1,y,5,8,t);if(elk==1)rect(x-1,y-2,4,4,mix(t,C_INK,60)); }
    if(mtip==M_BALON&&mst==S_OYUN)for(int i=0;i<12;i++)if(bal[i].on){ int x=(int)(bal[i].x+sinf((T+i*20)*.06f)*4),y=(int)bal[i].y; line(x,y+15,x,y+30,C_WHITE);oval(x,y,13,16,C_INK);oval(x,y,12,15,bal[i].c);rect(x-7,y-9,3,5,mix(bal[i].c,C_WHITE,130));text_c(x+1,y-6,MI[bal[i].b],C_WHITE,2); }
    if(mtip==M_DIL){ bayrak(soru_<0?0:soru_,170,42,60,36); if(soru_<0||mst==S_BAGLAN){rect(169,41,62,38,RGB(60,56,80));text_c(200,54,"?",C_WHITE,2);} else text_c(200,82,DIL[soru_].ad,C_WHITE,1); }
    if(mtip==M_DAYI&&mst==S_OYUN&&dzf==0&&dzi>0&&my_.moodt>0){ rect(92,40,58,30,C_INK);rect(94,42,54,26,C_YEL);rect(96,44,50,22,RGB(40,34,66));text_c(122,49,MI[dz[dzi-1]],C_WHITE,2); }
    if(kdur>4)rect_a(4,34,234,136,C_WHITE,190);
    if(donuk){ rect_a(60,38,122,13,C_INK,170);text_c(121,41,"HEYKEL Mİ BU YA?",C_WHITE,1); }
    clip_off();
}
static void altyazi(int x,const char*s,u32 c){ int w=text_w(s,1)+8; if(w>230)w=230; rect_a(x-w/2,153,w,13,C_INK,215);text_c(x,156,s,c,1); }
void onegle_draw(void){
    char b[64]; rect(0,17,W,H-17,RGB(236,238,242));
    rect(0,17,W,15,RGB(206,214,230));rect(4,19,96,13,C_WHITE);disc(12,25,3,C_RED);{ rect(18,20,80,11,RGB(60,64,90));text(22,22,"ONEGLE",C_WHITE,1); } rect(104,19,190,11,RGB(60,64,90));text(109,21,"ONEGLE  YABANCILARLA KONUŞ!",C_WHITE,1);
    // sure
    { int sn=(int)(msure/60),az=msure<600; rect(300,18,176,13,RGB(40,36,62)); rect(302,20,(int)(msure>3600?130:msure*130/3600),9,az?((T/8&1)?C_WHITE:C_RED):msure<1200?C_YEL:C_GRN); snprintf(b,sizeof b,"%d SN",sn);text_r(473,21,b,az?C_RED:C_WHITE,1); }
    rect(3,33,236,138,C_INK);rect(241,33,236,138,C_INK); video_sol();
    clip(242,34,234,136);rect(242,34,234,136,RGB(18,16,22));for(int x=246;x<476;x+=14)rect(x,34,4,136,RGB(26,24,32));rect(322,42,84,140,C_INK);rect(324,44,80,136,RGB(78,74,92));rect(324,44,6,136,RGB(190,30,44));rect(398,44,6,136,RGB(190,30,44));for(int i=0;i<4;i++)rect(400,70+i*14,3,3,C_YEL);
    { int m=mtip==M_GULME&&mst==S_OYUN?((in.held&B_X)&&!gbit?FC_KIZGIN:gbit?FC_TIRED:gfz==2||gul_>70?FC_HAPPY:FC_CALM):mmoodt>0?mmood:msozt>40?FC_RUN:msure<600?FC_PANIC:mtip==M_BAKIS&&mst==S_OYUN?FC_KIZGIN:FC_CALM; genc_buyuk(364,98,3,m,mst==S_SONUC&&mok==2?2:0); } clip_off();
    snprintf(b,sizeof b,"%d",om_score);rect_a(242,34,text_w(b,2)+9,19,C_INK,150);text(246,37,b,C_WHITE,2); if(mcarp()>1){snprintf(b,sizeof b,"X%d",mcarp());text_r(472,38,b,mcarp()>4?RGB(255,110,190):C_YEL,2);}
    snprintf(b,sizeof b,"%d KİŞİ",om_kisi);text_r(472,56,b,C_WHITE,1);
    // site dugmeleri ve sohbet
    { int yan=mtip==M_GEC&&mst==S_BAGLAN&&!ilkgec&&(T/6&1); rect(4,174,78,24,yan?C_WHITE:RGB(46,176,116));text_c(43,178,"SONRAKİ",yan?C_INK:C_WHITE,1);text_c(43,188,"AŞAĞI",yan?C_INK:RGB(200,255,226),1); rect(85,174,44,24,RGB(244,112,76));text_c(107,182,"DUR",C_WHITE,1); rect(132,174,52,24,RGB(214,218,228));bayrak(mtip==M_DIL&&mst==S_OYUN&&soru_>=0?soru_:-1,146,179,22,14);rect(187,174,51,24,RGB(214,218,228));disc(212,185,8,RGB(255,190,90));disc(212,182,8,RGB(60,40,34));disc(212,187,6,RGB(255,206,130)); }
    rect(242,174,234,24,RGB(40,36,62)); text(247,177,mst==S_ARA?"BAĞLANTI KESİLDİ.":"BAĞLANTI KURULDU.",mst==S_ARA?C_RED:C_KICK,1);text(247,188,mst==S_ARA?"YENİ YABANCI BEKLENİYOR...":nani?"BİRİ GERİ GELEBİLİR, YALANINI UNUTMA!":"YABANCIYLA KONUŞUYORSUN.",C_WHITE,1);
    rect(0,201,W,H-201,RGB(24,21,40));
    if(my_.sozt>0&&my_.soz&&mst!=S_ARA&&!mq)altyazi(121,my_.soz,C_WHITE);
    if(msozt>0&&msoz&&!mend&&!mq)altyazi(359,msoz,C_YEL);
    if(mst==S_BAGLAN&&!mend){ if(mtip==M_GEC){ if(!ilkgec){ text_c(240,214,"BU TİPİ HEMEN GEÇ!",C_RED,2);text_c(240,240,"AŞAĞI: SONRAKİ",C_WHITE,1); } else text_c(240,226,"KİM BU YA?",C_DIM,2); } else { text_c(240,210,EMIR[mtip],C_KICK,3);text_c(240,242,IPUCU[mtip],C_WHITE,1); } }
    if(mst==S_ARA&&!mend)text_c(240,226,"GEÇELİM BAKALIM...",C_DIM,2);
    if(mst==S_OYUN&&!mend){
        if(mq){ rect_a(0,149,W,23,C_INK,225);rect(0,149,4,23,C_KICK);text_c(240,154,mq,C_WHITE,2); rect(0,201,W*sure1/sure0,3,sure1<sure0*3/10?((T/5&1)?C_WHITE:C_RED):C_YEL);
            for(int i=0;i<nsec;i++){ int x=4+(i&1)*238,y=206+(i>>1)*33; rect(x,y,234,30,RGB(80,72,120));rect(x+1,y+1,232,28,RGB(40,35,66));text(x+8,y+8,MI[i],C_WHITE,2);text(x+28,y+11,mopt[i],C_WHITE,1); }
            if(mtip==M_YALAN&&adim==0&&om_kisi<4)text_c(359,252,"BİR YALAN UYDUR, SONRA UNUTMA!",C_YEL,1); }
        else if(mtip==M_BAKIS){ rect(60,214,360,18,C_INK);rect(62,216,356,14,RGB(150,40,50));rect(120,216,240,14,RGB(200,160,50));rect(180,216,120,14,RGB(50,150,80));int x=240+(int)(bp*1.78f);disc(x,223,12,C_INK);disc(x,223,11,C_WHITE);disc(x,223,5,RGB(80,50,30));disc(x,223,2,C_INK);rect(60,238,(int)(360*bitme/330),4,C_KICK);text_c(240,250,"< SOL     GÖZÜNÜ ORTADA TUT     SAĞ >",C_WHITE,1); }
        else if(mtip==M_DAYI){ text_c(240,208,dzf?"SIRA SENDE!":"DAYIYI İZLE...",dzf?C_KICK:C_YEL,2); for(int i=0;i<ndz;i++){int x=240-(ndz-1)*17+i*34;rect(x-14,228,28,26,dzf&&i<dzi?C_KICK:dzf&&i==dzi?C_WHITE:RGB(70,62,110));rect(x-12,230,24,22,RGB(40,34,66));text_c(x+1,234,(dzf&&i<dzi)?MI[dz[i]]:"?",C_WHITE,2);} if(dzf)rect(0,201,W*sure1/sure0,3,C_YEL); }
        else if(mtip==M_BURUN||mtip==M_SS){ rect(0,201,W*sure1/sure0,3,sure1<200?C_RED:C_YEL);text_c(240,210,mtip==M_SS?"GÜLÜMSEYİNCE {X}":"PARMAK BURNUNA GİRİNCE {X}",C_WHITE,2);for(int i=0;i<nadim;i++){disc(240-(nadim-1)*14+i*28,244,10,C_INK);disc(240-(nadim-1)*14+i*28,244,8,i<yak?C_KICK:RGB(70,62,110));} }
        else if(mtip==M_GULME){ int tut=(in.held&B_X)&&!gbit; text_c(240,206,gfz==2?"{X} BASILI TUT, GÜLME!":gfz==1?"HAZIR OL...":tut?"BIRAK, NEFES AL!":"NEFES AL...",gfz==2?((T/5&1)?C_WHITE:C_RED):gfz==1?C_YEL:C_KICK,2);
            text(24,230,"GÜLME",C_WHITE,1);rect(64,228,392,11,C_INK);rect(66,230,(int)(388*(gul_>100?100:gul_)/100),7,gul_>70?((T/4&1)?C_WHITE:C_RED):C_YEL); text(24,245,"NEFES",C_WHITE,1);rect(64,243,392,11,C_INK);rect(66,245,(int)(388*nef_/100),7,nef_<30?C_RED:RGB(90,180,255));
            for(int i=0;i<nadim;i++)disc(240-(nadim-1)*8+i*16,263,4,i<gsay?C_KICK:RGB(70,62,110)); }
        else if(mtip==M_HEYKEL){ rect(0,201,W*sure1/sure0,3,C_KICK); if(kan>=0&&kant>14){int z=(T/3&1)*2;rect(90+z,212,300,40,(T/4&1)?C_RED:C_YEL);rect(93+z,215,294,34,RGB(40,34,66));text_c(240+z,225,KANDIR[kan],C_WHITE,2);} else text_c(240,226,"KIPIRDAMA...",C_DIM,2); }
        else if(mtip==M_BALON){ snprintf(b,sizeof b,"PATLAYAN %d / %d",balp,baln);text_c(240,212,b,C_YEL,2);snprintf(b,sizeof b,"KAÇAN %d / 3",balk);text_c(240,238,b,balk>1?C_RED:C_WHITE,1); }
    }
    if(mst==S_SONUC&&!mend){ snprintf(b,sizeof b,"%s%d SANİYE",mkazanc>0?"+":"",mkazanc);text_c(240,mpuan||mdogru?210:222,b,mkazanc>0?C_KICK:C_RED,3); if(mpuan){snprintf(b,sizeof b,"+%d PUAN",mpuan);text_c(240,242,b,C_YEL,2);} else if(mdogru&&!mok){text_c(240,238,"DOĞRUSU:",C_DIM,1);text_c(240,251,mdogru,C_WHITE,1);} }
    if(mend){ snprintf(b,sizeof b,"%d KİŞİYLE KONUŞTUN",om_kisi);text_c(240,224,b,C_YEL,2); }
    if(mbuyukt>0){ int s=3; rect_a(0,102,W,34,C_INK,205);rect(0,102,W,1,mbuyukc);rect(0,135,W,1,mbuyukc);text_c(240,109,mbuyuk,mbuyukc,s); }
    fx_draw();live_bar();
}
