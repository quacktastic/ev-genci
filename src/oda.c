// Oda yayini: troller ekrandan odaya firlar, Genc yayin masasindan kalkmadan terlikle saga sola ucurur. Her turun ayri olayi, sonunda patronla laf dalasi var.
#include "game.h"
#include <stdio.h>
#include <string.h>
int oy_score,oy_kapak,oy_tam,oy_kombo,oy_cocuk,oy_trol; const char*oy_why;
static const struct{const char*s,*c;}LAF[]={            // satasma, kapak
 {"SAKALINDA KUŞ BESLİYORSUN!","SENİNKİNE SİNEK BİLE KONMUYOR!"},
 {"YAYININ ÇOK SIKICI!","ÜÇ SAATTİR NİYE İZLİYORSUN?"},
 {"KAMERAN PATATES GİBİ!","PATATESSE GEL KIZARTALIM!"},
 {"SCOOTER'DAN DÜŞMÜŞSÜN!","BEN KALKTIM, SEN YERDE KALDIN!"},
 {"HESABI ÖDEMEDEN KAÇMIŞSIN!","SENİNKİNİ DE GARSONA YAZDIRDIM!"},
 {"BULAŞIKLARI KİM YIKAYACAK?","SÜNGER HAZIR, SENİ BEKLİYOR!"},
 {"İNTERNETİN KAPLUMBAĞA!","KAPLUMBAĞA SENİ İKİ TUR GEÇTİ!"},
 {"SESİN KARGA GİBİ!","KARGAYLA DÜET YAPARIZ, SEN DİNLE!"},
 {"SAÇIN SÜPÜRGEYE DÖNMÜŞ!","GEL DE SENİ KAPIYA SÜPÜREYİM!"},
 {"BU KOLTUK SENİ TAŞIMAZ!","SEN AYAKTA KAL, KOLTUK BENİM!"},
 {"DART TAHTASINI VURAMAZSIN!","ON İKİDEN VURDUM, ADI DA SENSİN!"},
 {"PARA İÇİN YAYIN AÇIYORSUN!","TABİİ Kİ DE PARA İÇİN YAPIYORUM!"},
 {"KLAVYEN PİS OLMUŞ!","SENİN YAZDIKLARIN KADAR DEĞİL!"},
 {"ODAN ÇOK DAĞINIK!","SENİN KAFANA GÖRE OTEL ODASI!"},
 {"OYUNDA HEP ÖLÜYORSUN!","SEN DAHA OYUNU AÇAMADIN!"},
 {"KULAKLIĞIN BOZUK GALİBA!","BOZUK DEĞİL, SENİ SESSİZE ALDIM!"},
 {"ESPRİLERİN BAYAT!","BAYAT EKMEK BİLE SENDEN TAZE!"},
 {"TAKİBİ BIRAKTIM, GİDİYORUM!","KAPIYI KAPAT, CEREYAN YAPIYOR!"},
 {"BİRAZ SPORA GİT!","HER GÜN GARSONDAN KAÇIYORUM YA!"},
 {"UYKUN MU GELDİ ABİ?","SEN YAZINCA ESNEME TUTUYOR!"},
 {"ÇAYIN SOĞUDU!","SENİN LAFIN ÇAYDAN SOĞUK!"},
 {"BENİM İZLEYİCİM DAHA ÇOK!","İKİ KİŞİSİNİZ, BİRİ DE SENSİN!"},
 {"TÜRKÜ SÖYLEME ARTIK!","SAZ BENDE, SÖZ DE BENDE!"},
 {"SENİ BANLATACAĞIM!","BAN TUŞU BENDE, HADİ GÜLE GÜLE!"},
 {"TİŞÖRTÜN ESKİMİŞ!","TİŞÖRT ESKİ, LAF YENİ BABACIM!"},
 {"BEN SENDEN ZEKİYİM!","O ZEKAYLA ŞİFRENİ Mİ UNUTTUN?"},
 {"PERDEN NİYE KAPALI?","SENİ GÖRMEYEYİM DİYE ÇEKTİM!"},
 {"YEMEKTE NE VAR ABİ?","SANA LAF VAR, DOYARSIN!"},
 {"SORUNUZU ANLAYAMADIM.","FİŞİNİ ÇEKERSEM ANLARSIN!"},      // son dordu yapay zekanin
 {"BEN BİR YAPAY ZEKAYIM.","BEN DE DOĞAL ZEKAYIM BABACIM!"},
 {"LÜTFEN KİBAR OLUNUZ.","SEN ÖNCE BİR İNSAN OL!"},
 {"HATA 404: LAF BULUNAMADI.","BENDE LAF BİTMEZ, AL SANA!"}};
#define NYZ 4
#define NL ((int)(sizeof LAF/sizeof*LAF))
static const struct{const char*ad;Look k;}RK[]={
 {"KLAVYE DELİKANLISI",{RGB(236,190,152),RGB(90,60,40),RGB(90,110,150),0,0,F_PHONES,0}},
 {"SPOİLERCİ",{RGB(244,204,168),RGB(200,120,50),RGB(70,150,120),0,0,0,0}},
 {"YAPAY ZEKA",{RGB(170,180,200),RGB(90,100,124),RGB(60,110,190),0,0,0,99}},
 {"ZIRTAPOZ DAYI",{RGB(214,160,120),RGB(170,170,178),RGB(130,100,70),0,0,0,0}},
 {"ÇAKMA YAYINCI",{RGB(238,184,146),RGB(240,220,120),RGB(210,60,100),0,0,F_PHONES,0}},
 {"SPAMCI NURİ",{RGB(198,146,108),RGB(34,28,30),RGB(230,150,40),0,0,0,0}},
 {"SAHTE BAĞIŞÇI",{RGB(236,190,152),RGB(60,40,32),RGB(60,60,80),0,0,F_WAITER,0}},
 {"KÜSKÜN TAKİPÇİ",{RGB(244,204,168),RGB(150,60,50),RGB(150,100,190),0,0,F_LONG,0}},
 {"ATARLI PROFESÖR",{RGB(236,196,160),RGB(210,210,216),RGB(80,70,60),0,0,0,0}}};
#define NR 9
static const char*const VUR[]={"AL!","OTUR!","SUS LAN SUS!","BOŞ YAPMA!","MESAJ İLETİLDİ!","HADİ EVİNE!","NASIL?","SEN GEL KARDEŞİM!"};
static const char*const YEDI[]={"HEDEF BEN MİYİM LAN?","NİYE LAN?","YAKIŞTIRAMADIM!","LAG GİRDİ, SAYILMAZ!"};
#define OSEC(a) a[rnd()%(sizeof a/sizeof*a)]
enum { O_GIRIS,O_DALGA,O_PGEL,O_PATRON,O_KAPAK };
enum { E_TROL,E_HIZLI,E_TENCERE,E_KAYPAK,E_DAYI,E_HAYRAN,E_BOMBA,E_DOMATES,NTIP };      // hayrana vurulmaz, digerlerine vurulur
enum { M_YOK,M_SPAM,M_KARANLIK,M_TURKU,M_MINIK,M_DEVRIK,M_DOMATES,M_OKUL,M_BELGESEL,M_BLENDER,NOLAY };
enum { S_TERLIK,S_TAVA,S_YAGMUR };                                                      // eldeki silah
static const char*const OLAY[]={"TROLLER ODAYA GİRDİ!","SPAM BASKINI!","ELEKTRİK GİTTİ!","TÜRKÜ GECESİ!","MİNİK TROLLER!","KAMERA DEVRİLDİ!","DOMATES YAĞMURU!","OKUL DAĞILDI!","BELGESEL AÇILDI!","BLENDER ÇALIŞIYOR!"};
static const char*const OLAYA[]={"SAĞA SOLA VUR, YANINA YAKLAŞTIRMA!","HIZLI VE KALABALIKLAR!","SADECE GÖZLERİ GÖRÜNÜYOR!","HER VURUŞ BİR NOTA!","KÜÇÜK AMA ÇOKLAR!","SAĞ YİNE SAĞ, SOL YİNE SOL!","VUR, GERİ GİTSİN!","CAMA VURUP KAÇIYORLAR: YUKARI BAS!","HAYVANLAR EKRANDAN FIRLADI!","TAŞARKEN AŞAĞI BAS, KAPAĞI TUT!"};
static const char*const IPUCU[]={"","HIZLI!","2 KERE VUR!","ÖBÜR YANA ZIPLAR!","ABAN ABAN!","HAYRAN: VURMA!","BOMBA: VUR!","GERİ YOLLA!"};
#define OX 240
#define FY 222                       // trollerin yurudugu masa ustu
#define TEMAS 59                     // trol bu kadar yaklasirsa Gence carpar
#define ALT 232                      // oyun alaninin alt siniri
static const int OB[]={B_X,B_O,B_S,B_T}; static const char*const OI[]={"{X}","{O}","{S}","{T}"};
typedef struct{int on,tip,yan,can,t,it,hop,s;float x,v;Look k;}En;
static En en[14];
static struct{int t,s,cam,yap;float x,y,vx,vy,z;Look k;}uc[10]; static int ucn;          // ucan troller; cam: kameraya yapisan
static int ost,ot,otm,our_,oend,oolay,otorba[NOLAY],okota,odogan,obekle,oyan,ogor[NTIP];
static float omoral,ohype; static int okomb,odur,oyavas,oq,oyon,ovurt,obekt,osend,osilah,osilt,opan,oferyat,onota,olxp;
static int obo,obohak,okib; static int obl,oblv,olazer,oflas; static u32 osplc; static int okidtur,okid,okidt,okidv,osplat,oterlt,osoru,oseq[10],oseqn,oseqi,ofaz,ofazn,oson_[8],osn,osure,okalan,opx,opt,ohan,osalla;
static const char*obuyuk; static int obuyukt; static u32 obuyukc; static const char*osoz; static int osozt;

static struct{const char*ad,*s;u32 c;}osoh[6]; static int osohn;                         // ekrandaki sohbet: en alttaki en yeni
static const char*const OAD[]={"EMRE34","TOSUN","KRAL01","CANAN","GECEKUŞU","PATATES","NURİ","AYÇA","BİDON"};
static void osohbet(const char*s,u32 c){ osoh[osohn%6].ad=OAD[rnd()%9];osoh[osohn%6].s=s;osoh[osohn%6].c=c;osohn++; }
static const char*const TMSJ[][3]={{"EZİK!","SIKILDIM","BU NE YA"},{"SPAM SPAM","ALO ALO","RT RT RT"},{"VURAMAZSIN","KAFAM SERT","GEL GEL"},{"TUTAMAZSIN","HOPPALA","BENİ BUL"},{"GENÇLER...","BAK HELE","ESKİDEN..."},{"SEVİYORUZ","GELİYORUM","HEDİYEM VAR"},{"HEDİYE AL :)","AÇSANA ABİ","SÜRPRİZ!"},{"YUHHH!","AL DOMATES","BÖÖÖ!"}};
static const char*const IYI[]={"HAHAHA","GICIK YA","KAPAK!","EGO TAVAN","ÖLDÜM YA","TERLİK :D"}; static const char*const SELAM[]={"SELAM ABİ","BAŞLADI MI","ÇAY VAR MI","ABİ NABER","İLK BEN"};
static void osoyle(const char*s,int ses){ osoz=s;osozt=70;speak(s,ses); }
static void oyazi(const char*s,u32 c,int t){ obuyuk=s;obuyukc=c;obuyukt=t; }
static void ogec(int s){ ost=s;ot=0; }
static int ocarp(void){ int m=1+okomb/8; return m>8?8:m; }
static int OY(int y){ return oolay==M_DEVRIK&&(ost==O_DALGA||ost==O_PGEL||ost==O_PATRON)?17+ALT-y:y; }   // devrik kamerada yazilar da yerini bulsun
static void omor(float d){ omoral+=d<0?d*zf(.65f,1.35f):d; if(omoral>100)omoral=100;
    if(omoral<=0&&!oend){ omoral=0;oend=170;oy_why="EGON YERLE BİR, YAYINI KAPATTIN";shake=16;sfx(SFX_LOSE);music(0);oyazi("YAYIN KAPANDI!",C_RED,170);cam_mood(FC_HIT,200);live_event(CH_BAD,20); } }
static void ohyp(float d){ int e=ohype<100; ohype+=d;if(ohype>100)ohype=100; if(e&&ohype>=100){sfx(SFX_BELL);pop_add(OX,OY(178),RGB(255,120,190),"{X} SERİ DİSS HAZIR!");} }
static int omenzil(void){ return osilah==S_TAVA?144:110; }
static Look okilik(int tip){ static const u32 Y[]={RGB(110,200,90),RGB(90,180,120),RGB(150,205,80)},G[]={RGB(90,60,150),RGB(200,70,80),RGB(60,90,170),RGB(190,120,40)};
    Look k={Y[rnd()%3],RGB(40,70,40),G[rnd()%4],RGB(50,46,70),C_INK,0,0};
    if(tip==E_HIZLI){k.skin=RGB(255,190,60);k.hair=RGB(170,80,20);k.shirt=RGB(230,80,40);} if(tip==E_KAYPAK){k.skin=RGB(190,120,235);k.hair=RGB(80,40,120);k.shirt=RGB(60,190,200);}
    if(tip==E_DAYI){k.skin=RGB(230,110,90);k.hair=RGB(90,30,30);k.shirt=RGB(70,60,60);} if(tip==E_HAYRAN||tip==E_BOMBA){k.skin=RGB(244,204,168);k.hair=RGB(110,64,40);k.shirt=RGB(255,130,180);k.fl=(rnd()&1)?F_LONG:0;} return k; }
static En* oekle(int tip,int yan){
    for(int i=0;i<14;i++)if(!en[i].on){ En*e=en+i; memset(e,0,sizeof*e); e->on=1;e->tip=tip;e->yan=yan;e->x=OX+yan*(tip==E_DOMATES?250:212);
        float v=(1.6f+(our_>14?14:our_)*.17f)*zf(.86f,1.13f); static const float HZ[]={1,1.75f,.95f,1.15f,.62f,1.05f,1.2f,1.9f}; e->v=v*HZ[tip]; e->can=tip==E_TENCERE||tip==E_KAYPAK?2:tip==E_DAYI?4:1; e->s=tip==E_DAYI?3:2;
        if(oolay==M_MINIK&&tip!=E_HAYRAN&&tip!=E_BOMBA&&tip!=E_DOMATES){e->s=1;e->v*=1.15f;} e->k=okilik(tip); if(oolay==M_BELGESEL&&tip<E_HAYRAN)e->k.fit=100+tip; if(ogor[tip]<2){ogor[tip]++;e->it=100;} static const char*const HAY[]={"GIT GIT GIDAK","KUŞ KAÇTI!","KAPLUMBAĞA!","VRAK VRAK","TİMSAH MI O?"}; osohbet(e->k.fit>=100?HAY[tip]:TMSJ[tip][rnd()%3],tip==E_HAYRAN?RGB(255,140,190):RGB(255,120,90)); return e; }
    return 0;
}
static int osecim(void){                 // turun tiplerini agirliga gore sec: her tur yeni bir tip katilir
    int r=our_,a[NTIP]={50,r>0?16:0,r>0||odogan>6?15:0,r>0?15:0,r>1?8:0,9,r>1?8:0,r>0?7:0};
    if(oolay==M_SPAM){a[E_HIZLI]=90;a[E_DAYI]=0;} if(oolay==M_DOMATES)a[E_DOMATES]=110; if(oolay==M_MINIK){a[E_DAYI]=0;a[E_TENCERE]=0;a[E_DOMATES]=0;} if(oolay==M_KARANLIK){a[E_BOMBA]=0;a[E_DOMATES]=0;}
    if(oolay==M_BELGESEL){a[E_BOMBA]=a[E_DOMATES]=0;a[E_HIZLI]=a[E_TENCERE]=a[E_KAYPAK]=30;a[E_DAYI]=14;}
    if(oolay==M_TURKU){a[E_HIZLI]=a[E_DOMATES]=a[E_BOMBA]=a[E_DAYI]=0;}
    int top=0; for(int i=0;i<NTIP;i++)top+=a[i]; int q=(int)(rnd()%(unsigned)top); for(int i=0;i<NTIP;i++){ if(q<a[i])return i; q-=a[i]; } return 0;
}
static void odogur(void){                // kume kume gelirler: tek, pes pese, iki yandan
    if(--obekle>0||odogan>=okota)return; static int kume,ayni; if(kume<=0){ kume=rr(1,our_>1?5:3);ayni=(int)(rnd()%3); oyan=(rnd()&1)?1:-1; }
    int tip=osecim(); if(ayni!=0)oyan=-oyan; if(ayni==2&&rnd()%3==0)oyan=-oyan; if(!oekle(tip,oyan))return; odogan++;kume--;
    int ara=(tip==E_HAYRAN||tip==E_DAYI)?46:rr(17,30)-(our_>12?12:our_); if(oolay==M_MINIK||oolay==M_SPAM)ara=ara*2/3; if(ara<9)ara=9; if(kume<=0)ara+=rr(18,40)-(our_>8?8:our_)*3; if(our_>5&&ara<12&&kume>0)ara=rr(8,12); if(oolay==M_TURKU)ara=30; obekle=(int)(ara*zf(1.25f,.88f));
}
static void otur(void){ oolay=our_==0?M_YOK:otorba[(our_-1)%(NOLAY-1)]; okota=16+(our_>10?10:our_)*3; if(oolay==M_MINIK||oolay==M_SPAM)okota=okota*4/3; if(oolay==M_OKUL)okota=okota*3/4; obl=0;oblv=rr(60,120); if(oolay==M_OKUL)okidv=50; odogan=0;obekle=10;okid=0;onota=0;opt=0;
    if(our_>0&&(our_-1)%(NOLAY-1)==NOLAY-2)for(int i=NOLAY-2;i>0;i--){int j=rr(0,i),t=otorba[i];otorba[i]=otorba[j];otorba[j]=t;}
    ogec(O_GIRIS); if(oolay==M_TURKU)music(0); else music(7); sfx(SFX_BELL); if(oolay==M_KARANLIK||oolay==M_DEVRIK){shake=14;sfx(SFX_BIG);} }
void oda_start(void){
    oy_score=oy_kapak=oy_tam=oy_kombo=oy_cocuk=oy_trol=0;oy_why="";our_=okomb=oend=osn=0;omoral=100;ohype=25;odur=oyavas=oq=ovurt=obekt=osend=osilah=osilt=opan=oferyat=osplat=oterlt=osalla=0;oyon=1;osozt=obuyukt=0;otm=0;olxp=0;okidv=0;obo=obohak=okib=0;obl=olazer=oflas=0;
    memset(en,0,sizeof en);memset(uc,0,sizeof uc);memset(ogor,0,sizeof ogor); for(int i=0;i<8;i++)oson_[i]=-1; for(int i=0;i<NOLAY-1;i++)otorba[i]=i+1; for(int i=NOLAY-2;i>0;i--){int j=rr(0,i),t=otorba[i];otorba[i]=otorba[j];otorba[j]=t;}
    osohn=0;for(int i=0;i<5;i++)osohbet(SELAM[i],RGB(150,210,255)); fx_reset();live_reset();osoyle("KRAL GELDİ, SUSUN!",0);otur();
}
static void oucur(float x,int y,int yan,int s,Look k,int cam){ int i=ucn++%10; uc[i].t=1;uc[i].s=s;uc[i].x=x;uc[i].y=y;uc[i].vx=yan*(5.5f+rf()*4);uc[i].vy=-5-rf()*4;uc[i].k=k;uc[i].cam=cam;uc[i].z=s;uc[i].yap=0; }
static int okameradolu(void){ for(int i=0;i<10;i++)if(uc[i].t&&uc[i].cam)return 1; return 0; }
static void oeksil(int hasar,const char*s){ if(obo>0){hasar=hasar*8/5;s="TERLİĞİ KENDİN YEDİN!";} obo=obohak=okib=0; hasar=hasar*(100-ekip_yuzde(E_KOL))/100;omor(-hasar);okomb=0;ovurt=0;osend=14;shake=9;sfx(SFX_BAD);cam_mood(FC_HIT,45);pop_add(OX,OY(178),C_RED,"%s",s);if(rnd()%2)osoyle(OSEC(YEDI),0);live_event(CH_BAD,4); }
static void ooldu(En*e,int tam){          // trol ucar
    e->on=0;oy_trol++;okomb++;obohak=80;if(okomb>oy_kombo)oy_kombo=okomb; int p=(tam?35:20)*ocarp()*(4+okib)/4*(100+ekip_yuzde(E_TER))/100;oy_score+=p; if(tam)oy_tam++;
    pop_add((int)e->x,OY(FY-34*e->s),tam?C_KICK:C_YEL,tam?"TAM! +%d":"+%d",p);burst((int)e->x,OY(FY-18*e->s),tam?14:8,tam?C_KICK:C_YEL);
    if(e->tip==E_BOMBA){burst((int)e->x,OY(170),24,RGB(255,140,40));sfx(SFX_BIG);shake=10;}
    if(e->tip!=E_DOMATES)oucur(e->x,FY,e->yan,e->s,e->k,e->tip!=E_BOMBA&&rnd()%9==0&&!okameradolu());
    ohyp(tam?4.4f:2.8f);omor(.12f);odur=tam?5:3;shake=tam?7:4;sfx(tam?SFX_BIG:SFX_HIT);
    if(oolay==M_TURKU){ static const signed char M[]={7,7,8,7,5,3,5,7,8,7,5,3,1,3,1,0,0,3,5,7,8,10,8,7,5,7,5,3,1,3,1,0}; sfx(NOTA(57+M[onota++&31])); }
    if(okomb%20==0){ pop_add(OX,OY(178),RGB(255,120,190),"%d KOMBO!",okomb);sfx(SFX_WIN);cam_mood(FC_GULUS,70);speak("HA HA HA",2);live_event(CH_GOOD,12); } else if(oy_trol%6==3)osohbet(OSEC(IYI),C_KICK); else if(oy_trol%6==0){osoyle(OSEC(VUR),1);cam_mood(FC_KIZGIN,40);}
    if(ost==O_DALGA&&odogan>=okota){ int k=0;for(int i=0;i<14;i++)if(en[i].on)k++; if(!k){oyavas=40;shake=12;} }
}
static void overgec(En*e,int tam){        // tek vurus
    if(e->tip==E_HAYRAN){ e->on=0;oucur(e->x,FY,e->yan,e->s,e->k,0);oeksil(9,"O HAYRANINDI!"); return; }
    if(--e->can<=0){ ooldu(e,tam); return; }
    sfx(SFX_HIT);odur=3;shake=4;burst((int)e->x,OY(FY-50),8,C_WHITE);oy_score+=5*ocarp();
    if(e->tip==E_TENCERE){ e->k.fl=64; e->x+=e->yan*52;sfx(SFX_BELL);pop_add((int)e->x,OY(130),C_WHITE,"TANG!"); }
    else if(e->tip==E_KAYPAK){ e->hop=24;sfx(SFX_JUMP); }
    else e->x+=e->yan*9;
    if(e->x<14)e->x=14; if(e->x>466)e->x=466;
}
static void ovur(int yon){
    oyon=yon;ovurt=11;obekt=6; int R=omenzil(),n=0; En*yk=0; float yd=999;
    for(int tur=0;tur<2&&!yk;tur++)for(int i=0;i<14;i++){ En*e=en+i; if(!e->on||e->hop||e->yan!=yon||(e->tip==E_HAYRAN)!=tur)continue; float d=fabsf(e->x-OX); if(d<=R+(e->s>2?12:0)&&d<yd){yd=d;yk=e;} }   // once trol, yoksa hayran
    if(!yk){ obekt=17;ovurt=17;okomb=okomb/2;sfx(SFX_THROW);pop_add(OX+yon*96,OY(160),C_DIM,"ISKA"); return; }
    if(osilah==S_TAVA&&yk->tip!=E_HAYRAN){ for(int i=0;i<14;i++){ En*e=en+i; if(e!=yk&&e->on&&!e->hop&&e->yan==yon&&e->tip!=E_HAYRAN&&fabsf(e->x-OX)<=R){overgec(e,0);n++;} } sfx(SFX_BELL); }
    int dom=yk->tip==E_DOMATES; overgec(yk,yd<82);
    if(dom||osilah==S_YAGMUR){ En*uz=0; float ud=0; for(int i=0;i<14;i++){ En*e=en+i; if(e->on&&!e->hop&&e->yan==yon&&e->tip!=E_HAYRAN&&fabsf(e->x-OX)>ud){ud=fabsf(e->x-OX);uz=e;} } if(uz){ overgec(uz,0); oterlt=8*yon; } }
    (void)n;
}
static const char*const CIMRI[]={"GÖZÜN MÜ AÇILDI? PARALAR AKIYOR!","BU KADAR MI? CİMRİ!","EN ÇITIRINDAN YOLLA!"};
static void ohediye(void){ int q=(int)(rnd()%3); if(omoral<45)q=0; okomb++; oy_score+=50*ocarp(); sfx(SFX_WIN);cam_mood(FC_HAPPY,60);live_event(CH_GOOD,8);
    if(q==0){omor(18);pop_add(OX,OY(178),C_KICK,"ÇAY GELDİ: EGO +18");} else if(q==1){osilah=S_TAVA;osilt=60*9;pop_add(OX,OY(178),C_YEL,"TAVA! UZAĞA VURUR");} else {osilah=S_YAGMUR;osilt=60*9;pop_add(OX,OY(178),C_YEL,"TERLİK YAĞMURU!");} osoyle(OSEC(CIMRI),0);osohbet("NANKÖR YA",C_DIM); }
static void oferyat_(void){ ohype=0;oferyat=46;shake=18;sfx(SFX_BIG);sfx(SFX_WIN);speak("DİNLE ŞİMDİ BENİ",1);cam_mood(FC_KIZGIN,80);oyazi("SERİ DİSS!!!",RGB(255,120,190),46);live_event(CH_GOOD,20);
    for(int i=0;i<14;i++)if(en[i].on){ if(en[i].tip==E_HAYRAN)continue; en[i].can=1;ooldu(en+i,0); } odur=8;okid=0; }
static const char*const CAMDAN[]={"KİLİTLİCEM KAPIYI!","BURASI KONSER YERİ DEĞİL!","CAMA VURMAYIN LAN!","HADİ EVİNİZE!"};
static void ococuk(void){                // camdaki: yukari basilmazsa domates atar, lazer tutar ya da gizlice fotograf ceker
    int ok=oolay==M_OKUL,sure=ok?125:190;
    if(!okid){ if(our_>0&&ost==O_DALGA&&oolay!=M_KARANLIK&&oolay!=M_BLENDER&&--okidv<=0){okid=1;okidt=0;okidtur=(int)(rnd()%3);okidv=ok?rr(45,90):rr(380,680);sfx(SFX_BLOCK);} return; }
    okidt++; if(okid==1){ if(okidt%40==20)sfx(SFX_BLOCK); if(okidt>sure){ okid=3;okidt=0;omor(ok?-5:-6);cam_mood(FC_HIT,40);
            if(okidtur==0){osplat=150;osplc=RGB(206,40,44);sfx(SFX_BIG);pop_add(OX,OY(178),C_RED,"KAMERAYA DOMATES!");} else if(okidtur==1){olazer=130;sfx(SFX_SQUAWK);pop_add(OX,OY(178),C_KICK,"ODAYA LAZER TUTTULAR!");} else {oflas=50;sfx(SFX_BELL);pop_add(OX,OY(178),C_YEL,"GİZLİCE FOTOĞRAF ÇEKTİ!");} } } else if(okidt>(ok?22:40))okid=0;
}
static void oblender(int yeni){          // blender olayi: tasarken kapagi tutmazsan patlar
    if(oolay!=M_BLENDER)return; if(!obl){ if(--oblv<=0){obl=1;sfx(SFX_SQUAWK);} return; }
    obl++; if(obl%12==0){sfx(SFX_BLOCK);shake=2;}
    if(yeni&B_DOWN){ obl=0;oblv=rr(130,230);int p=60*ocarp();oy_score+=p;pop_add(OX+90,150,C_YEL,"KAPAK TUTTU +%d",p);sfx(SFX_OK);ohyp(8);osoyle("BİRAZ TUZU EKSİK!",0); }
    else if(obl>105){ obl=0;oblv=rr(170,280);osplat=170;osplc=RGB(250,226,214);sfx(SFX_BIG);shake=18;omor(-8);cam_mood(FC_HIT,50);pop_add(OX,178,C_RED,"BLENDER PATLADI!");burst(OX+92,150,40,RGB(250,226,214));osoyle("BLENDER BOZUK, BENDE HATA YOK!",0);osohbet("ÖLDÜM YA",C_KICK); }
}
static void osoruyap(void){ int s,tek; int yz=RK[our_%NR].k.fit==99; do{ s=yz?rr(NL-NYZ,NL-1):rr(0,NL-NYZ-1);tek=1;for(int i=0;i<8;i++)if(oson_[i]==s)tek=0; }while(!tek); oson_[osn++&7]=s;osoru=s; }
static void odizi(void){ oseqn=3+ofaz+(our_>8?4:our_/2); if(oseqn>8)oseqn=8; oseqi=0; for(int i=0;i<oseqn;i++){ do oseq[i]=rr(0,3); while(i>1&&oseq[i]==oseq[i-1]&&oseq[i]==oseq[i-2]); } osure=(int)((70+oseqn*(27-(our_>8?8:our_)))*zf(1.35f,.82f)); okalan=osure; }
static const char*const BOBUR[]={"TÜRKİYE'NİN EN KOMİĞİ BENİM!","TESCİLLENDİ BABA!","PİYASANIN BABASIYIM!","ÇOK FENA KEYİFLİYİM ÇOK!","SEN KİMSİN Kİ?"};
static void oboburlen(void){             // Ustune Laf: puan katlanir ama yarim saniye vuramaz
    obohak=0;obo=30;obekt=26; if(okib<4)okib++; int p=40*ocarp()*okib;oy_score+=p;pop_add(OX,OY(200),RGB(255,120,190),"KİBİR X%d +%d",okib,p);
    osoyle(OSEC(BOBUR),1);omor(1);ohyp(5);sfx(SFX_WIN);live_event(CH_GOOD,6);osohbet((rnd()&1)?"EGO TAVAN":"GICIK YA",C_KICK);
}
int oda_update(void){
    live_tick();fx_tick(); if(obuyukt>0)obuyukt--; if(osozt>0)osozt--; if(osplat>0)osplat--; if(olazer>0)olazer--; if(oflas>0)oflas--;
    if(oend)return --oend==0?LOST:RUNNING;
    int an=in.lx<-90?-1:in.lx>90?1:0,yeni=in.pressed; if(an&&an!=olxp)yeni|=an<0?B_LEFT:B_RIGHT; olxp=an; if(in.tpress&&ost==O_DALGA)yeni|=in.ty<110&&okid==1?B_UP:in.tx<W/2?B_LEFT:B_RIGHT;
    if(odur>0){ odur--;oq|=yeni; return RUNNING; }                      // vurus aninda dunya bir an durur, basilan tus kaybolmaz
    if(oyavas>0){ oyavas--; if(oyavas%3){ oq|=yeni; return RUNNING; } }
    yeni|=oq;oq=0; ot++;otm++;
    if(obo>0)obo--; if(obohak>0)obohak--; if(ovurt>0)ovurt--; if(obekt>0)obekt--; if(osend>0)osend--; if(oferyat>0)oferyat--; if(osalla>0)osalla--; if(oterlt)oterlt+=oterlt>0?-1:1;
    if(osilt>0&&--osilt==0){osilah=S_TERLIK;pop_add(OX,OY(178),C_DIM,"TERLİĞE DEVAM");}
    for(int i=0;i<10;i++)if(uc[i].t){ uc[i].t++; if(uc[i].cam){ if(!uc[i].yap){ uc[i].z+=.42f;uc[i].x+=((ost==O_KAPAK?OX:(i&1)?110:350)-uc[i].x)*.12f;uc[i].y+=(236-uc[i].y)*.1f; if(uc[i].z>6){uc[i].yap=1;uc[i].t=1;shake=10;sfx(SFX_BLOCK);} } else { if(uc[i].t>14)uc[i].y+=(uc[i].t-14)*.55f; if(uc[i].t>46)uc[i].t=0; } }
        else { uc[i].x+=uc[i].vx;uc[i].y+=uc[i].vy;uc[i].vy+=.42f; if(uc[i].x<-60||uc[i].x>W+60||uc[i].t>70)uc[i].t=0; } }
    switch(ost){
    case O_GIRIS: if(ot%40==20)osohbet(OSEC(SELAM),RGB(150,210,255)); if(ot>95||(ot>30&&(yeni&(B_X|B_LEFT|B_RIGHT|B_O|B_S))))ogec(O_DALGA); break;
    case O_DALGA: {
        static int bek,bekt; int b=0; if(yeni&(B_LEFT|B_S))b=-1; else if(yeni&(B_RIGHT|B_O))b=1; if(b){bek=b;bekt=9;} else if(bekt>0)bekt--;       // erken basis kisa sure beklenir
        if((yeni&B_X)&&ohype>=100)oferyat_();
        else if((yeni&B_T)&&obohak&&!osend&&!obo)oboburlen();
        else if(bekt>0&&!obekt&&!osend){ bekt=0;ovur(bek); if(oend)break; }
        if((yeni&B_UP)&&okid==1){ okid=2;okidt=0;oy_cocuk++;int p=60*ocarp();oy_score+=p;pop_add(146,OY(60),C_YEL,"BUM! +%d",p);sfx(SFX_HIT);shake=5;osoyle(OSEC(CAMDAN),1);ohyp(6); }
        oblender(yeni); if(oend)break; ococuk(); if(oend)break; if(oolay==M_TURKU&&ot%30==0)sfx(SFX_BLOCK);
        odogur(); int kalan=0;
        for(int i=0;i<14;i++){ En*e=en+i; if(!e->on)continue; kalan++; e->t++; if(e->it>0)e->it--;
            if(e->hop){ if(--e->hop==0){ e->yan=-e->yan;e->x=OX+e->yan*134; } else e->x+=-e->yan*(134+104)/24.f; continue; }
            if(e->t<16&&e->tip!=E_DOMATES)continue; e->x-=e->yan*e->v; float d=fabsf(e->x-OX);
            if(e->tip==E_HAYRAN){ if(d<TEMAS+7){e->on=0;burst(OX,OY(170),16,RGB(255,130,180));ohediye();} continue; }
            if(d<TEMAS){ int h=e->tip==E_BOMBA?18:e->tip==E_DAYI?20:e->tip==E_DOMATES?7:10; e->on=0; if(e->tip==E_BOMBA){burst((int)(OX+e->yan*50),OY(180),30,RGB(255,140,40));sfx(SFX_BIG);} else if(e->tip!=E_DOMATES)oucur(e->x,FY,e->yan,e->s,e->k,0); oeksil(h,e->tip==E_BOMBA?"BOMBAYMIŞ!":e->tip==E_DOMATES?"ŞLAP!":"OF!"); if(oend)return RUNNING;
                for(int k=0;k<14;k++)if(en[k].on&&!en[k].hop&&fabsf(en[k].x-OX)<122)en[k].x+=en[k].yan*42; } }
        if(odogan>=okota&&!kalan){ okid=0;obl=0;opan=(rnd()&1)?1:-1;osoruyap();ofaz=0;ofazn=our_<1?1:our_<4?2:3;opx=262;ogec(O_PGEL);sfx(SFX_SQUAWK);shake=8;music(4); }
        break; }
    case O_PGEL: if(opx>122){opx-=4;if(ot%12==0){shake=5;sfx(SFX_BLOCK);}} if(ot==50)speak(LAF[osoru].s,0); if(ot>120||(ot>55&&(yeni&B_X))){odizi();ogec(O_PATRON);} break;
    case O_PATRON: {
        int b=-1; for(int i=0;i<4;i++)if(yeni&OB[i]){b=i;break;}
        okalan--; if(b>=0){ if(b==oseq[oseqi]){ oseqi++;okomb++;if(okomb>oy_kombo)oy_kombo=okomb;oy_score+=25*ocarp();oyon=opan;ovurt=9;opt=12;odur=2;shake=5;sfx(SFX_HIT);burst(OX+opan*(opx-14),OY(rr(110,170)),9,C_YEL);pop_add(OX+opan*110+rr(-30,30),OY(rr(90,130)),(oseqi&1)?C_YEL:RGB(255,140,200),"%s",OSEC(VUR)); }
            else { okalan-=24;osalla=12;okomb=okomb/2;sfx(SFX_BAD); } }
        if(oseqi>=oseqn){ if(++ofaz>=ofazn){ oy_kapak++;int p=500+our_*150;oy_score+=p;pop_add(OX,70,C_YEL,"KAPAK BONUSU +%d",p);oucur(OX+opan*opx,FY,opan,4,RK[our_%NR].k,1);ogec(O_KAPAK);ohan=0;odur=12;oyavas=24;shake=18;sfx(SFX_BIG);speak(LAF[osoru].c,1);cam_mood(FC_GULUS,170);live_event(CH_GOOD,40);omor(12);ohyp(12); } else { odur=8;shake=12;sfx(SFX_BIG);opx=156;odizi();pop_add(OX,OY(178),C_KICK,"BİR DAHA!"); } }
        else if(okalan<=0){ oeksil(17,"LAFI YEDİN!");opx=100; if(!oend)odizi(); }
        if(opx>122)opx-=2; if(opx<122)opx+=1; if(opt>0)opt--;
        break; }
    case O_KAPAK: if(ot%14==0)osohbet(OSEC(IYI),C_KICK); if(ot==60){oyazi("HAHA ÇOK KOMİK!!!",C_YEL,90);speak("HA HA HA HA HA HA HA HA",2);}
        if(ot>60&&(yeni&B_T)){ ohan++;oy_score+=20;pop_add(rr(90,390),rr(50,150),(ohan&1)?C_YEL:RGB(255,140,200),"HA!");shake=3;ohyp(1.5f); }
        if(ot>150||(ot>75&&(yeni&B_X))){ obuyukt=0;our_++;otur(); } break;
    }
    return RUNNING;
}

// ---- Cizim ----
static void ohayvan(int x,int y,int u,int g,int ters,int t,const Look*k){       // belgeselden cikanlar: tavuk, kus, kaplumbaga, kurbaga, timsah
    int tip=k->fit-100,a=(t/4&1);
    for(int c=1;c>=0;c--){
#define R(dx,dy,w,h,cl) { int X=g>0?x+(dx)*u:x-((dx)+(w))*u,Y=y+(ters?-22-(dy)-(h):(dy))*u; if(c)rect(X-1,Y-1,(w)*u+2,(h)*u+2,C_INK); else rect(X,Y,(w)*u,(h)*u,cl); }
        const u32 SR=RGB(255,176,40),YS=RGB(70,170,80);
        if(tip==E_TROL){ R(-3+a,-4,1,4,SR) R(2-a,-4,1,4,SR) R(-7,-14,12,10,C_WHITE) R(-10,-17,4,7,RGB(226,220,210)) R(2,-21,6,9,C_WHITE) R(3,-24,4,3,C_RED) R(8,-18,3,2,SR) R(6,-15,2,3,C_RED) R(-4,-11,6,4,RGB(214,206,196)) if(!c)R(5,-19,1,2,C_INK) }
        else if(tip==E_HIZLI){ R(-6,-22,11,7,RGB(70,150,240)) R(-10,-21,4,3,RGB(40,96,190)) R(3,-25,6,6,RGB(70,150,240)) R(9,-23,3,2,SR) R(-4,a?-28:-17,6,6,RGB(40,96,190)) R(-3,-17,6,2,C_WHITE) if(!c)R(6,-24,1,2,C_INK) }
        else if(tip==E_TENCERE){ u32 v=RGB(150,200,110); R(-6+a,-3,3,3,v) R(3-a,-3,3,3,v) R(6,-10,5,5,v) if(k->fl&64){ R(-7,-9,13,6,RGB(240,176,160)) R(-7,-6,13,2,C_WHITE) } else { R(-9,-9,16,6,RGB(92,120,60)) R(-7,-13,12,4,RGB(120,150,70)) R(-4,-15,6,2,RGB(120,150,70)) if(!c){R(-5,-11,3,4,RGB(70,92,46))R(1,-11,3,4,RGB(70,92,46))} } if(!c)R(9,-9,1,2,C_INK) }
        else if(tip==E_KAYPAK){ u32 v=RGB(96,214,80); R(-8,-4,5,4,v) R(3,-4,5,4,v) R(-7,-11,14,8,v) R(-5,-15,4,4,v) R(2,-15,4,4,v) if(!c){R(-4,-14,2,2,C_INK)R(3,-14,2,2,C_INK)R(-4,-7,9,1,RGB(150,40,60))R(-4,-5,8,2,RGB(200,240,170))} }
        else { R(-14+a,-3,3,3,YS) R(3-a,-3,3,3,YS) R(-18,-8,5,3,YS) R(-14,-11,20,8,YS) R(6,-13-a,13,4,YS) R(6,-8,13,3,YS) if(!c){for(int i=0;i<4;i++){R(7+i*3,-9,1,1,C_WHITE)R(-12+i*4,-12,2,1,RGB(40,120,60))}R(6,-14-a,2,2,C_YEL)R(7,-14-a,1,2,C_INK)R(-12,-5,17,2,RGB(200,220,130))} }
#undef R
    }
}
static void ociz(int x,int y,int s,int g,int poz,int t,Look k){
    if(k.fit>=100){ ohayvan(x,y,s==1?1:s==2?2:s,g,poz==P_FALL,t,&k); return; } person(x,y,s,g,poz,t,k);
    if(k.fit==99&&poz!=P_FALL){ rect(x-5*s,y-27*s,10*s,8*s,C_INK);u32 m=T/40&1?RGB(90,220,255):C_KICK;rect(x+(g>0?-1:-4)*s,y-25*s,2*s,2*s,m);rect(x+(g>0?3:0)*s-(g>0?0:0),y-25*s,2*s,2*s,m);for(int i=0;i<4;i++)rect(x-3*s+i*2*s,y-21*s-((T/4+i)%3)*s/2,s,s,m);rect(x-s/2,y-36*s,s,5*s,C_INK);disc(x,y-36*s,s+1,T/10&1?C_RED:C_YEL); }
}
static void oekran(int yan){              // masadaki iki ekran: troller buradan firlar. sol: sohbet, sag: oyun
    int x0=yan<0?0:W-58; u32 z=RGB(16,40,30); rect(x0+(yan<0?16:22),190,20,14,C_INK);rect(x0+(yan<0?6:12),202,40,5,C_INK);
    rect(x0,112,58,80,C_INK);rect(x0+(yan<0?0:3),115,55,74,z);
    if(yan<0){ for(int i=0;i<8;i++){ int y=118+((i*9-T/3)%72+72)%72; if(y<184){rect(5,y,8,4,i%3?C_KICK:RGB(255,120,190));rect(16,y,18+(i*13)%18,4,RGB(120,170,140));} } }
    else for(int i=0;i<5;i++){ int k=((T+i*15)%75)/2; if(k>2)frame(W-28-k/2-3,152-k,k+6,k*2,mix(z,RGB(90,190,255),50+k*4)); }
    int p=0; for(int i=0;i<14;i++)if(en[i].on&&en[i].yan==yan&&en[i].t<16&&en[i].tip!=E_DOMATES)p=16-en[i].t; if(p)rect_a(x0,112,58,80,C_WHITE,p*12);
}
static void oscene(void){
    int cos=ocarp()>4&&(T/8&1); u32 d1=RGB(168,162,150),d2=RGB(132,126,118); if(cos){d1=mix(d1,RGB(255,90,170),70);d2=mix(d2,RGB(120,60,200),70);}
    grad(17,186,d1,d2);
    // cam, tul
    rect(118,24,58,86,RGB(110,104,100));{int g=our_%3;rect(122,28,50,78,okid?RGB(255,244,196):g==1?RGB(255,190,120):g==2?RGB(60,70,120):RGB(200,224,244));rect(146,28,2,78,RGB(170,164,156));}
    if(okid==1||okid==2){ int y=okid==2?80+okidt*3:110-(okidt<18?okidt:18)*2+((okidt/10)&1); clip(122,28,50,78); disc(140,y,10,C_INK);disc(140,y,9,RGB(236,190,152));rect(131,y-10,18,6,RGB(70,40,30));rect(136,y-1,2,3,C_INK);rect(143,y-1,2,3,C_INK);rect(130,y+9,21,40,RGB(60,130,210)); if(okid==1){ int h=y-10-(okidt/8&1)*3; if(okidtur==0){int k=okidt>90?6:4;disc(160,h,k,C_RED);rect(159,h-k,2,3,C_KICK);} else if(okidtur==1){rect(155,h,10,4,C_INK);rect(164,h+1,2,2,C_KICK);} else {rect(155,h-5,8,13,C_INK);rect(156,h-3,6,8,RGB(120,190,240));if(okidt/20&1)disc(161,h-4,2,C_WHITE);} } clip_off(); }
    for(int x=122;x<172;x++)rect_a(x,28,1,78,C_WHITE,(okid?14:46)+(x*7%23));
    rect(352,17,W-352,170,RGB(26,24,30));for(int x=356;x<W;x+=13)rect(x,17,4,170,RGB(37,34,43)); for(int x=112;x<184;x+=5)rect(x,18+(x/5&1)*3,5,5,x/5&1?RGB(230,64,60):RGB(180,30,38)); for(int y=20;y<120;y+=5){int x=108+(y/5&1)*2;rect(x-3,y,7,4,RGB(190,34,40));rect(x-1,y+1,3,2,RGB(240,90,80));}
    // bayrak, dart, neon
    rect(300,24,42,29,RGB(214,28,38));disc(316,38,9,C_WHITE);disc(319,38,7,RGB(214,28,38));rect(326,36,5,5,C_WHITE);rect(328,34,1,9,C_WHITE);rect(324,38,9,1,C_WHITE);
    disc(322,78,17,C_INK);disc(322,78,15,RGB(40,38,40));for(int i=0;i<10;i++){float a=i*.6283f;line(322,78,322+(int)(cosf(a)*13),78+(int)(sinf(a)*13),RGB(214,200,160));}disc(322,78,6,RGB(60,130,70));disc(322,78,3,C_RED);for(int i=0;i<(oy_kapak>5?5:oy_kapak);i++){int x=314+i*4,y=72+(i*7)%13;line(x,y,x+7,y-6,C_YEL);rect(x+6,y-8,3,3,RGB(80,160,240));}
    { int s=text_w(genc_ad(),2)>96?1:2; neon(58,s>1?82:86,genc_ad(),s); }
    // oyuncu koltugu
    {int cx=OX;rect(cx-62,58,124,132,C_INK);rect(cx-60,60,120,130,RGB(66,62,80));rect(cx-60,60,9,130,RGB(190,30,44));rect(cx+51,60,9,130,RGB(190,30,44));for(int i=0;i<7;i++)rect(cx-48,76+i*16,96,1,RGB(54,50,68));}
}
static void omasa(void){                 // yayin masasi: ekranlar, klavye, fare, cay
    rect(0,184,W,ALT-184,RGB(124,84,58));grad(184,ALT-6,RGB(104,70,50),RGB(146,100,68));rect(0,184,W,2,RGB(70,46,36));rect(0,ALT-7,W,7,RGB(78,52,40));
    oekran(-1);oekran(1);
    rect(OX-46,196,92,17,C_INK);rect(OX-45,197,90,14,RGB(48,46,60));for(int j=0;j<3;j++)for(int i=0;i<14;i++)rect(OX-42+i*6+j,199+j*4,4,3,(i+j*5+T/10)%14<3?C_KICK:RGB(94,90,112));
    oval(OX+66,205,6,4,C_INK);oval(OX+66,204,5,3,RGB(190,40,54));
    if(oolay==M_BLENDER){ int x=OX+92+(obl?((T&2)?2:-2):0),d=obl?obl/6:0; rect(x-11,186,24,16,C_INK);rect(x-10,187,22,14,RGB(70,72,86));disc(x+1,194,3,obl?C_RED:C_KICK); rect(x-10,146,22,41,C_INK);rect(x-9,147,20,39,RGB(196,214,226));rect(x-9,164-d,20,22+d,RGB(250,226,214));for(int i=0;i<4;i++)rect(x-7+(i*7+T/3)%16,168-d+(i*5+T/2)%16,3,3,RGB(214,110,120)); rect(x-12,140-(obl?(T/3&1)*4:0),26,7,C_INK);rect(x-3,136-(obl?(T/3&1)*4:0),8,5,C_INK); if(obl)for(int i=0;i<3;i++)rect(x-8+i*8,132-((T*2+i*9)%22),3,4,RGB(250,226,214)); }
    rect(OX-73,193,11,14,C_INK);rect(OX-72,196,9,10,RGB(176,60,24));rect(OX-72,194,9,2,RGB(240,220,200));if(T/16&1)rect(OX-69,188,1,4,C_WHITE);else rect(OX-66,187,1,4,C_WHITE);
}
static void otrol(const En*e){
    int x=(int)e->x,y=FY,s=e->s,g=-e->yan;
    if(e->tip==E_DOMATES){ y=FY-52+(int)(sinf(e->t*.12f)*5);disc(x,y,9,C_INK);disc(x,y,8,C_RED);disc(x-3,y-3,2,RGB(255,150,140));rect(x-3,y-10,6,3,C_KICK);for(int i=1;i<4;i++)rect(x+e->yan*(10+i*7),y-4+i*2,5,1,C_WHITE); return; }
    if(e->hop){ y-=(int)(sinf((24-e->hop)/24.f*3.14f)*92); } else if(e->t<16)y-=(int)(sinf(e->t/16.f*3.14f)*26);
    if(!e->hop)oval(x,FY,8*s,2*s,RGB(92,60,42)); ociz(x,y,s,g,e->hop?P_STAND:P_WALK,e->t*(e->tip==E_HIZLI?3:2),e->k);
    int by=y-31*s;                                                         // basin ustu
    if(e->tip==E_TENCERE&&e->can==2&&e->k.fit<100){ rect(x-7*s-1,by-2*s-1,14*s+2,8*s+2,C_INK);rect(x-7*s,by-2*s,14*s,8*s,RGB(170,176,192));rect(x-7*s,by-2*s,14*s,s,C_WHITE);rect(x+g*7*s-(g<0?5*s:0),by+s,5*s,s,C_INK); }
    if(e->tip==E_HAYRAN||e->tip==E_BOMBA){ int kx=x+g*8*s,ky=y-15*s,bo=e->tip==E_BOMBA; if(bo){ disc(kx,ky,6*s/2+2,C_INK);disc(kx,ky,6*s/2,(T/5&1)?C_RED:RGB(50,46,60));rect(kx,ky-6*s/2-5,2,4,C_YEL);if(T/3&1)disc(kx+1,ky-6*s/2-6,2,C_WHITE); text_c(x,by-10,"!",C_RED,2); }
        else { rect(kx-6,ky-5,13,12,C_INK);rect(kx-5,ky-4,11,10,RGB(90,200,240));rect(kx-1,ky-4,3,10,C_YEL);rect(kx-5,ky,11,2,C_YEL); int hy=by-12+(T/10&1); rect(x-5,hy,4,4,RGB(255,70,120));rect(x+1,hy,4,4,RGB(255,70,120));rect(x-5,hy+3,10,3,RGB(255,70,120));rect(x-3,hy+6,6,2,RGB(255,70,120));rect(x-1,hy+8,2,2,RGB(255,70,120)); } }
    if(e->tip==E_DAYI)for(int i=0;i<e->can;i++)rect(x-14+i*8,by-9,6,4,C_RED);
}
static void oipucu(const En*e){          // ilk kez gelen tipin ne istedigi basinin ustunde yazar
    if(e->it<=0||!IPUCU[e->tip][0]||e->hop)return; int w=text_w(IPUCU[e->tip],1)+8,x=(int)e->x,y=e->tip==E_DOMATES?FY-78:FY-31*e->s-28; if(x<w/2+2)x=w/2+2; if(x>W-w/2-2)x=W-w/2-2; if(OY(0))y=OY(y)-8;
    rect_a(x-w/2,y,w,13,C_INK,210);text_c(x,y+3,IPUCU[e->tip],e->tip==E_HAYRAN?RGB(255,140,190):C_YEL,1);
}
static int ohazir(void){ if(ost==O_PATRON||ost==O_PGEL||ovurt)return 1; for(int i=0;i<14;i++)if(en[i].on&&en[i].tip!=E_HAYRAN&&fabsf(en[i].x-OX)<omenzil()+50)return 1; return 0; }
static void ogenc(void){                 // koltukta, kameraya donuk
    int md=oend?FC_HIT:oferyat?FC_KIZGIN:ost==O_GIRIS||osozt>20?FC_RUN:omoral<30?FC_TIRED:okomb>=16?FC_HAPPY:ost==O_PATRON?FC_KIZGIN:FC_CALM; int ile=ovurt>7?(11-ovurt)*2*oyon:ovurt>0?ovurt*oyon:0;
    if(obo>0){ int x=OX,y=38; genc_buyuk(x,104,5,FC_HAPPY,0); rect(x-27,y-9,54,14,C_INK);rect(x-25,y-3,50,6,C_YEL);for(int i=0;i<5;i++)rect(x-25+i*11,y-12-(i==2?4:0),6,12+(i==2?4:0),C_YEL);rect(x-3,y-2,6,4,C_RED);rect(x-20,y-2,4,4,RGB(80,180,255));rect(x+16,y-2,4,4,RGB(80,180,255)); return; }      // kafa sisti, tac takti
    genc_buyuk(OX+ile,108+(T/40&1),4,md,0);
}
static void okol(int yan,int x1,int y1){ int x0=OX+yan*46; thick(x0,176,x1,y1,13,C_INK);thick(x0,176,x1,y1,10,genc().skin);disc(x1,y1,8,C_INK);disc(x1,y1,7,genc().skin); }
static void okollar(void){                // bosken klavyede, trol yaklasinca terlik havada
    int v=ovurt>3,hz=ohazir(),t=T/5; int bos=-oyon; okol(bos,OX+bos*20,199+((t&1)?1:0));
    if(!hz){ okol(oyon,OX+oyon*20,199+((t&1)?0:1)); return; }
    int ux=OX+oyon*(v?(osilah==S_TAVA?104:92):70),uy=v?182:142+(T/20&1); okol(oyon,ux,uy);
    if(osilah==S_TAVA){ int a=ux+oyon*(v?26:6),y=uy-(v?2:28);thick(ux,uy,a,y,6,C_INK);disc(a,y,17,C_INK);disc(a,y,15,RGB(84,88,104));disc(a-4,y-4,6,RGB(120,126,144)); }
    else { static const u32 TR[]={RGB(60,130,230),RGB(220,90,150),RGB(160,110,60),RGB(250,200,60)}; u32 c=osilah==S_YAGMUR?C_YEL:TR[sv.ekip[E_TER]],l=mix(c,C_WHITE,120); if(v){ int a=oyon>0?ux+3:ux-39; rect(a-1,uy-9,38,17,C_INK);rect(a,uy-8,36,15,c);rect(a+(oyon>0?16:11),uy-8,9,15,l); } else { rect(ux-9,uy-41,18,38,C_INK);rect(ux-8,uy-40,16,36,c);rect(ux-8,uy-32,16,9,l); } }
    if(v)for(int i=0;i<4;i++){ int q=70+i*10;float a0=-1.1f+(11-ovurt)*.16f; for(int k=0;k<6;k++){float a=a0+k*.13f;rect(OX+oyon*(int)(cosf(a)*(q+14)),178+(int)(sinf(a)*q),4,2,C_WHITE);} }
}
static void odalga_(void){
    if(oferyat)for(int i=0;i<4;i++){ int r=(46-oferyat)*7-i*22; if(r>8)for(int a=0;a<40;a++){float q=a*.157f;int X=OX+(int)(cosf(q)*r),Y=130+(int)(sinf(q)*r*.6f);if(Y>17&&Y<ALT-3)rect(X,Y,4,3,i&1?C_YEL:RGB(255,120,190));} }
}
static void obar(int x,int y,int w,float v,const char*ad,u32 c){ text(x,y,ad,C_WHITE,1);rect(x,y+10,w,10,C_INK);rect(x+1,y+11,(int)((w-2)*v/100),8,c); }
void oda_draw(void){
    char b[96]; const int R=omenzil(); oscene(); if(sv.ekip[E_ISIK]){ static const u32 IR[]={0,RGB(255,240,200),RGB(120,200,255),RGB(255,80,200)}; u32 c=IR[sv.ekip[E_ISIK]]; if(sv.ekip[E_ISIK]==3)c=mix(c,C_KICK,(int)(127+127*sinf(T*.05f))); rect(0,17,W,3,c);rect_a(0,20,W,5,c,110);rect_a(0,25,W,7,c,50); }ogenc();omasa();
    // menzil: icine trol girince o yan parlar
    if(ost==O_DALGA)for(int s=-1;s<=1;s+=2){ int on=0; for(int i=0;i<14;i++)if(en[i].on&&!en[i].hop&&en[i].yan==s&&en[i].tip!=E_HAYRAN&&fabsf(en[i].x-OX)<=R)on=1; rect_a(s<0?OX-R:OX+TEMAS,212,R-TEMAS,14,on?C_KICK:C_WHITE,on?120:26);rect(OX+s*R-1,210,3,18,on?C_KICK:RGB(170,150,130)); }
    if(ost==O_PGEL||ost==O_PATRON){ int r=our_%NR,x=OX+opan*opx+(opt>6?((opt&2)?4:-4):0); Look k=RK[r].k;k.pants=RGB(50,46,70);k.shoe=C_INK; oval(x,FY,34,5,RGB(92,60,42));ociz(x,FY,4,-opan,ost==O_PGEL&&opx>122?P_WALK:P_STAND,T,k); if(opt>4)text(x-6,66,"!?",C_YEL,2); }
    for(int p=0;p<2;p++)for(int i=0;i<14;i++)if(en[i].on&&(en[i].hop>0)==p)otrol(en+i);
    for(int i=0;i<10;i++)if(uc[i].t&&!uc[i].cam)ociz((int)uc[i].x,(int)uc[i].y,uc[i].s,(uc[i].t/4&1)?1:-1,(uc[i].t/6&1)?P_FALL:P_STAND,0,uc[i].k);
    okollar();odalga_();
    if(oterlt){ int q=8-(oterlt<0?-oterlt:oterlt),x=OX+(oterlt>0?1:-1)*(110+q*16);rect(x-9,FY-44,18,8,C_INK);rect(x-8,FY-43,16,6,RGB(60,130,230)); }
    if(oolay==M_KARANLIK&&(ost==O_DALGA||(ost==O_GIRIS&&ot>20))){ const int r=112; int ti=(T%97<4)?120:228; for(int y=17;y<ALT;y++){ int dy=y-118,q=r*r-dy*dy,h=0; if(q>0)h=(int)sqrtf((float)q); if(h>0){rect_a(0,y,OX-h,1,RGB(6,4,14),ti);rect_a(OX+h,y,W-OX-h,1,RGB(6,4,14),ti);} else rect_a(0,y,W,1,RGB(6,4,14),ti); }
        for(int i=0;i<14;i++)if(en[i].on){ const En*e=en+i; int x=(int)e->x,y=FY-25*e->s; u32 c=e->tip==E_HAYRAN?RGB(255,130,190):C_YEL; if(fabsf(e->x-OX)>100&&(T+i*13)%70>4){rect(x-5,y,4,4,c);rect(x+3,y,4,4,c);} } }
    if(oolay==M_DEVRIK&&(ost==O_DALGA||ost==O_PGEL||ost==O_PATRON)){ static u32 s[W]; for(int a=17,z=ALT-1;a<z;a++,z--){ memcpy(s,fb+a*W,sizeof s);memcpy(fb+a*W,fb+z*W,sizeof s);memcpy(fb+z*W,s,sizeof s); } }
    if(ost==O_DALGA)for(int i=0;i<14;i++)if(en[i].on)oipucu(en+i);
    for(int i=0;i<10;i++)if(uc[i].t&&uc[i].cam){ clip(0,17,W,ALT-17);ociz((int)uc[i].x,(int)uc[i].y,(int)uc[i].z,1,uc[i].yap?P_STAND:(uc[i].t/5&1)?P_FALL:P_STAND,0,uc[i].k);clip_off(); }
    if(osplat>0){ int k=150-osplat,al=osplat<30?osplat*8:235; clip(0,17,W,ALT-17); static const short P[][3]={{180,90,30},{214,112,24},{150,120,20},{250,80,14},{120,86,11},{200,146,17}}; for(int i=0;i<6;i++){ int y=P[i][1]+k/4; if(al>200){disc(P[i][0],y,P[i][2],osplc);rect(P[i][0]-4,y,8,P[i][2]+k/5,osplc);} else rect_a(P[i][0]-P[i][2]/2,y,P[i][2],P[i][2],osplc,al); } clip_off(); }
    if(olazer>0){ int yn=(int)(sinf(T*.09f)*70),yd=(int)(cosf(T*.13f)*26); rect_a(0,17,W,ALT-17,RGB(40,255,60),olazer<30?olazer*2:62); thick(150,OY(70),OX+yn,OY(112)+yd,3,C_KICK);disc(OX+yn,OY(112)+yd,9,C_KICK);disc(OX+yn,OY(112)+yd,5,C_WHITE); }
    if(okid==1&&okidtur==1)line(162,OY(84),OX-8+(int)(sinf(T*.2f)*16),OY(108),C_KICK);
    if(oflas>0)rect_a(0,17,W,ALT-17,C_WHITE,oflas>38?255:oflas*6);
    if(obl){ rect_a(324,108,94,26,C_INK,(T/8&1)?235:170);text_c(371,111,"TAŞIYOR!",C_YEL,1);text_c(371,123,"AŞAĞI BAS!",C_WHITE,1); }
    if(ost!=O_PGEL&&ost!=O_PATRON){ const int x=354,y=OY(0)?157:19; rect_a(x,y,124,72,C_INK,185);rect(x,y,124,1,C_KICK);text(x+4,y+4,"SOHBET",C_KICK,1);if(T/30&1)disc(x+116,y+7,2,C_RED); clip(x,y,124,72);
        for(int i=0;i<5;i++){ int k=osohn-5+i; if(k<0)continue; k%=6; int Y=y+16+i*11; text(x+4,Y,osoh[k].ad,C_DIM,1);text(x+8+text_w(osoh[k].ad,1),Y,osoh[k].s,osoh[k].c,1); } clip_off(); }
    // puan, kombo
    if(ost!=O_PGEL&&ost!=O_PATRON){ const int q=OY(0)?152:0; snprintf(b,sizeof b,"%d",oy_score);rect_a(3,18+q,text_w(b,2)+7,19,C_INK,170);text(6,21+q,b,C_WHITE,2);
    if(okomb>1){ int s=ocarp()>3?3:2; snprintf(b,sizeof b,"%d",okomb);rect_a(3,40+q,text_w(b,s)+text_w("KOMBO X8",1)+16,s*7+6,C_INK,170);text(6,43+q,b,ocarp()>4?RGB(255,110,190):C_YEL,s);int w=text_w(b,s);snprintf(b,sizeof b,"KOMBO X%d",ocarp());text(12+w,43+q+s*7-8,b,C_WHITE,1); } }
    if(ost==O_DALGA&&obohak&&!obo){ rect_a(OX-50,216,100,14,C_INK,(T/6&1)?235:180);text_c(OX,219,"{T} ÜSTÜNE LAF!",RGB(255,140,200),1); }
    // alt panel
    rect(0,ALT,W,H-ALT,RGB(18,16,30));rect(0,ALT,W,1,RGB(90,80,130));
    obar(8,243,118,omoral,"EGO",omoral<30?((T/6&1)?C_WHITE:C_RED):omoral<60?C_YEL:C_GRN);
    obar(354,243,118,ohype,ohype>=100?"{X} SERİ DİSS!":"DİSS GÜCÜ",ohype>=100?((T/5&1)?C_YEL:RGB(255,120,190)):RGB(200,80,220));
    if(ost==O_DALGA||ost==O_GIRIS){ text(140,243,"{S} SOL",C_WHITE,1);text_r(340,243,"SAĞ {O}",C_WHITE,1); snprintf(b,sizeof b,"%d. TUR",our_+1);text_c(240,239,b,C_YEL,1);
        if(osilt>0){ text_c(240,250,osilah==S_TAVA?"TAVA":"TERLİK YAĞMURU",C_KICK,1);rect(190,262,100*osilt/540,4,C_KICK); } else { rect(150,258,180,7,C_INK);rect(151,259,178*(odogan<okota?odogan:okota)/(okota?okota:1),5,RGB(255,120,60)); } }
    if(okid==1){ rect_a(24,102,92,26,C_INK,(T/8&1)?235:170);text_c(70,105,okidtur==0?"DOMATES ATACAK!":okidtur==1?"LAZER TUTUYOR!":"SENİ ÇEKİYOR!",C_YEL,1);text_c(70,117,"YUKARI BAS!",C_WHITE,1); }
    if(ost==O_GIRIS){ rect_a(0,170,W,60,C_INK,220);rect(0,170,W,2,C_KICK);rect(0,229,W,2,C_KICK); int k=ot<8?(8-ot)*40:0; text_c(240+k,179,OLAY[oolay],C_YEL,3);text_c(240-k,210,OLAYA[oolay],C_WHITE,1); }
    if(ost==O_PGEL||ost==O_PATRON){ const char*s=LAF[osoru].s; rect_a(0,18,W,42,C_INK,215);rect(0,18,5,42,RGB(255,120,60)); snprintf(b,sizeof b,"%s:",RK[our_%NR].ad);text(14,23,b,RGB(255,140,90),1);text(14,38,s,C_WHITE,text_w(s,2)<380?2:1); }
    if(ost==O_PGEL){ text_c(240,240,"PATRON GELDİ!",(T/5&1)?C_YEL:C_WHITE,2);text_c(240,259,"TUŞLARA SIRAYLA BAS",C_WHITE,1); }
    if(ost==O_PATRON){ int x0=240-oseqn*27/2+(osalla?((osalla&2)?4:-4):0); rect(130,ALT+1,220,3,C_INK);rect(130,ALT+1,220*(okalan>0?okalan:0)/osure,3,okalan<osure*3/10?((T/5&1)?C_WHITE:C_RED):C_YEL);
        for(int i=0;i<oseqn;i++){ int x=x0+i*27+13,on=i==oseqi; rect(x-13,ALT+7,26,30,osalla&&on?C_RED:i<oseqi?C_KICK:on?C_WHITE:RGB(70,62,104));rect(x-11,ALT+9,22,26,i<oseqi?RGB(24,70,30):RGB(40,34,66)); if(i<oseqi)text_c(x,ALT+18,"OK",C_KICK,1); else text_c(x,on?ALT+15:ALT+18,OI[oseq[i]],C_WHITE,on?2:1); }
        for(int i=0;i<ofazn;i++){rect(OX+opan*122-ofazn*5+i*10,82,8,5,C_INK);rect(OX+opan*122-ofazn*5+i*10+1,83,6,3,i<ofaz?RGB(70,62,104):C_RED);} }
    if(ost==O_KAPAK){ if(ot>60){ rect_a(0,17,W,ALT-17,RGB(60,20,90),150);clip(0,17,W,ALT-17);for(int i=0;i<14;i++){float a=i*.4488f+T*.02f;line(240,120,240+(int)(cosf(a)*300),120+(int)(sinf(a)*300),RGB(150,80,200));}genc_buyuk(240,96,5,FC_GULUS,1);clip_off(); }
        const char*s=LAF[osoru].c; int z=text_w(s,2)<470?2:1; rect_a(0,ALT-32,W,30,RGB(24,90,30),235);rect(0,ALT-32,W,2,C_KICK);text_c(240+(ot<14?(ot&2)*2-2:0),ALT-23,s,C_WHITE,z); rect(130,ALT+2,220,H-ALT-2,RGB(18,16,30)); text_c(240,246,ot>60?"{T}{T}{T} GÜL!":"KAPAK OLSUN!",(T/5&1)?C_YEL:C_WHITE,2); }
    fx_draw();
    if(osozt>0&&osoz&&!oend&&ost!=O_KAPAK&&ost!=O_PATRON&&ost!=O_PGEL){ int w=text_w(osoz,1)+12,y=oolay==M_DEVRIK&&ost!=O_GIRIS?ALT-24:obo>0?166:28; rect(OX-w/2-1,y,w+2,17,C_INK);rect(OX-w/2,y+1,w,15,C_WHITE);rect(OX-w/2+1,y+2,w-2,13,RGB(90,24,40));text_c(OX,y+5,osoz,C_YEL,1); }
    if(obuyukt>0){ int s=text_w(obuyuk,4)<450?4:3,y=ost==O_KAPAK?24:190; rect_a(0,y-6,W,s*7+13,C_INK,195);text_c(240,y,obuyuk,obuyukc,s); }
    live_bar();
}
