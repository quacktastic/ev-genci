#ifndef GAME_H
#define GAME_H
#include "core.h"
#include <math.h>
#define C_WHITE RGB(245,243,235)
#define C_DIM   RGB(150,150,175)
#define C_YEL   RGB(255,211,64)
#define C_RED   RGB(235,64,70)
#define C_GRN   RGB(90,214,120)
#define C_INK   RGB(24,20,36)
#define C_KICK  RGB(83,252,24)
#define NMEK 12                     // mekan sayisi
#define NLEV 24                     // her mekanin bir de gece turu var
#define NHAIR 9
#define NFIT 14
enum { FIT_TEE,FIT_HAWAII,FIT_BATIK,FIT_TANK,FIT_PIJAMA,FIT_ESOFMAN,FIT_HIRKA,FIT_FORMA,FIT_BORNOZ,FIT_GARSON,FIT_ASCI,FIT_DERI,FIT_SMOKIN,FIT_ALTIN };
enum { RUNNING, WON, LOST };

#define KLIK_AD "KLİK"              // oyundaki yayin uygulamasinin adi
#define NCILT 5
#define NSACM 5
#define NSAKAL 5
#define NRENK 7
#define NAKS 11
#define SAPKA(a) ((a)==3||(a)==4||(a)==9)      // saci kapatan aksesuarlar
#define NEKIP 10
#define NBAS 38
enum { E_KAM,E_MIK,E_ISIK,E_PC,E_NET,E_KOL,E_TER,E_AYK,E_SCO,E_ELD };
enum { S_METRE,S_MAKAS,S_SIMIT,S_TROL,S_PATRON,S_KISI,S_UCUBE,S_YALAN,S_HAHA,S_BAN,S_GIZLI,S_TABAK,S_VUR,S_HARCA,S_ALIS,NSTAT=24 };
#define NAD 10                      // isim en cok 10 harf
#define NBIL 24
#define NYAY 10
typedef struct { int tip,ad,say; } Bil;                        // bildirim
typedef struct { int mod,skor,tepe,tk,tl,sure,son; } Yayin;    // gecmis yayin
typedef struct { u32 magic; int unlocked, bestbill[5], totalbill, bestdist, escapes, hair, fit, bestscore, bestyayin, bestoda, bestonegle, zor;
    int cilt,sacm,sakal,renk,aks; unsigned char ad[12];        // karakter; ad: harf sirasi, 0 biter
    int takipci,abone,kazanc,izlenme,sure,yayin,tepe,modlar,rozet,isi,okunmadi,bn,yn; Bil bl[NBIL]; Yayin yy[NYAY]; int64_t son;
    int surum,para,ekip[NEKIP]; u32 kiy,aksv,bas[2]; int yildiz[NLEV],enbill[NLEV],seri,enseri,st[NSTAT]; } Save;   // yeni alanlar sona eklenir (eski kayitlar okunabilsin)
extern Save sv;                     // zor: 0 normal, 1 kolay, 2 zor
static inline float zf(float kolay,float zor){ return sv.zor==1?kolay:sv.zor==2?zor:1.f; }
extern Input in;
extern int T;                       // kare sayaci
extern const u32 HAIR[NHAIR];

// common.c
uint32_t rnd(void); int rr(int a,int b); float rf(void);
void save_game(void); void load_game(void);
typedef struct { u32 skin,hair,shirt,pants,shoe; int fl,fit; int sacm,sakal,aks; } Look;      // son uc alan yalniz ev gencinde
enum { F_PHONES=1,F_WAITER=2,F_LONG=4,F_GENC=8 };
enum { P_STAND,P_WALK,P_SIT,P_EAT,P_FALL,P_CARRY };
Look genc(void);
const char*genc_ad(void); void ad_varsayilan(void); int ad_harf(void); void ad_harfi(int i,char*b);
int hair_ok(int h); int fit_ok(int f); int aks_ok(int a);                         // acilan gorunumler
// duzen.c
void duzen_ac(void); int duzen_update(int dx,int dy); void duzen_draw(void);
// magaza.c: ekipman, satilik kiyafetler, basarimlar
typedef struct { const char*ad,*ne; int dg,hedef,tl,odul; } Basarim; extern const Basarim BAS[NBAS];
extern const char*const KIY_AD[NFIT],*const AKS_AD[NAKS];
int bas_deger(int i); int bas_var(int i); int bas_yakin(void); const char*odul_ad(int o); void odul_ver(int o); int ekip_yuzde(int e);
int yildiz_say(int maske); int yildiz_top(void); void mag_ac(void); void mag_update(int dy); void mag_draw(void); int mag_ucuz(void);
// klik.c
void bas_bak(void);                                            // dolan basarimlari verir
extern int klik_gel[4],klik_carp;                              // gelir: bagis, abone, reklam, sponsor; carpan yuzde
int klik_taban(void); void klik_basla(int mod); void klik_olay(int tur,int guc); void klik_bitir(int skor,int iyi,int rekor); void klik_birak(void);
void klik_arka(void); void klik_yukle(void); void klik_kare(void); void klik_tost(void); void klik_ac(void); int klik_update(int dx,int dy); void klik_draw(void); void klik_telefon(int x,int y);
extern int klik_son_tk,klik_son_tl;
void neon(int cx,int y,const char*s,int sc);   // pembe neon tabela yazisi
void person(int x,int y,int s,int dir,int pose,int t,Look k);
void dish(int x,int y,int s,int kind,int left,int full);   // tabak
enum { CH_IDLE,CH_GOOD,CH_BAD,CH_TENSE };
void live_reset(void); void live_tick(void); void live_event(int kind,int amount);
void live_kat(int n); void live_bar(void);                // ust serit: CANLI + izleyici + sohbet
extern int viewers, peak;
// ucusan yazilar, parcaciklar, sarsinti
extern int shake;
void fx_reset(void); void fx_tick(void); void fx_draw(void);
void pop_add(int x,int y,u32 c,const char*fmt,...);
void burst(int x,int y,int n,u32 c);
void genc_der(const char*s,int x,int y);   // Gencin gicik laflari (kisa balon)
#define YSOZ(a) a[rnd()%(sizeof a/sizeof*a)]
// bagis gorevi: izleyiciden sureli meydan okuma
enum { G_MAKAS,G_SPIN,G_SIMIT,G_SMASH,G_HOP,G_HIDDEN,G_LOOT,G_SLIP,G_HEAD,G_DEVIR };
void task_new(int kind,int goal,int secs,int reward); void task_hit(int kind); void task_fail(int kind);
int task_take(void);                // tamamlandiysa odulu bir kez verir
int task_on(void); void task_draw(int x,int y);

// sag ustteki yuz kamerasi; cam_mood kisa sureli tepki verir
enum { FC_CALM,FC_RUN,FC_TIRED,FC_PANIC,FC_HAPPY,FC_HIT,FC_KIZGIN,FC_GULUS };
void cam_mood(int mood,int frames); void facecam(int y,int mood,int alfa);
#define CAM_W 74
#define CAM_H 64

void genc_buyuk(int cx,int cy,int s,int mood,int el);
// onegle.c
void onegle_start(void); int onegle_update(void); void onegle_draw(void);
extern int om_score,om_kisi,om_gec,om_hafiza,om_kombo,om_ucube; extern const char*om_why;
// oda.c
void oda_start(void); int oda_update(void); void oda_draw(void);
extern int oy_score,oy_kapak,oy_tam,oy_kombo,oy_cocuk,oy_trol; extern const char*oy_why;
// yayin.c
void yayin_start(void); int yayin_update(void); void yayin_draw(void);
extern int yy_score,yy_tur,yy_haha,yy_ban,yy_maxk; extern const char*yy_why;
// kosu.c
void kosu_start(int lvl,int turbo); int kosu_update(void); void kosu_draw(void);
// resto.c
void resto_start(int lvl); int resto_update(void); void resto_draw(void);
extern const char*const RNAME[NMEK],*const RPATRON[NMEK],*const RSOZ[NMEK],*const SEMT[4];
extern int resto_tabak,resto_vur; int resto_hedef(int l); void resto_ozel(int l,char*b,int n); int resto_yildiz(void); int resto_kural(int l); const char*resto_kural_ad(int z); int resto_gizli(void);
int resto_zl(void); void resto_dekor(int l,int x,int y); void yildiz(int x,int y,int on);
extern int resto_bill, resto_caught, resto_turbo, resto_yaya;   // yaya: 1 ise kosarak kacis
// scooter.c
void scooter_start(int kovalama,int turbo); int scooter_update(void); void scooter_draw(void);
extern int sc_dist, sc_simit, sc_makas, sc_score, sc_maxcombo; extern const char*sc_why;
#endif
