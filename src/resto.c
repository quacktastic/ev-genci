// 1. oyun: garson bakmiyorken ye, sonra gorunmeden kapiya kac.
#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MW 30
#define MH 15
#define TS 16
#define OY 32           // harita, ust seritlerin altinda baslar
#define NW 5
static float gorus=92;
#define SIGHT gorus

const char*const RNAME[NMEK]={"KÖŞE DÖNERCİSİ","GECE ÇORBACISI","PİDE FIRINI","SERPME KAHVALTI","OCAKBAŞI","KOKOREÇÇİ","BALIKÇI","TATLICI","HAMBURGERCİ","SUŞİ BAR","LÜKS ET EVİ","SARAY SOFRASI"};
const char*const SEMT[4]={"MAHALLE","ÇARŞI","SAHİL","SOSYETE"};
const char*const RPATRON[NMEK]={"DÖNERCİ RIZA","ÇORBACI NURİ","PİDECİ ŞABAN","NEZAKET HANIM","OCAKÇI BEKİR","KOKOREÇ KRALI","REİS CEVAT","TATLICI SALİH","MÜDÜR TOLGA","ŞEF KENJİ","KASAP FERİT","BAŞ AŞÇI"};
const char*const RSOZ[NMEK]={"VERESİYE DEFTERİM DOLDU!","GECE GECE KOŞTURMA BENİ!","FIRIN KÜREĞİM UZUNDUR!","ÇAYLAR DA HESAPTA EVLADIM!","ŞİŞLERİ YENİ BİLEDİM!","BENDEN KAÇAN OLMADI!","OLTAM HAZIR, GEL BAKALIM!","ŞERBETE YAPIŞIR KALIRSIN!","KAMERALAR ÇEKİYOR HA!","SESSİZ OL, SENİ DUYUYORUM!","O ETİN GRAMINI BİLİYOR MUSUN?","PADİŞAH BİLE HESABI ÖDEDİ!"};
int resto_bill,resto_caught,resto_turbo,resto_yaya,resto_tabak,resto_vur;

static const char*const MAP[NMEK][MH]={
{"##############################",
 "#KKKKKKKKK.........P.........#",
 "#............................#",
 "#..cTTc....cTTc....cTTc......#",
 "#..cTTc....cTTc....cTTc......#",
 "#............................#",
 "#.........P..........P.......#",
 "#..cTTc....cTTc....cTTc......#",
 "#..cTTc....cTTc....cTTc......#",
 "#............................#",
 "#............................#",
 "#.S.P......cTTc....cTTc....P.#",
 "#...P......cTTc....cTTc......#",
 "#............................#",
 "###########################DD#"},
{"##############################",
 "#S.......#...........#.......#",
 "#........#..cTTc.....#..cTTc.#",
 "#..cTTc.....cTTc........cTTc.#",
 "#..cTTc..#...........#.......#",
 "#........#...........#..P....#",
 "####..####..KKKKKK...###..####",
 "#...........KKKKKK...........#",
 "#...........KKKKKK.......P...#",
 "####..####...........###..####",
 "#........#...........#.......#",
 "#..cTTc..#..cTTc.....#..cTTc.#",
 "#..cTTc.....cTTc........cTTc.#",
 "#P.......#...........#.......#",
 "##########################DD##"},
{"##############################",
 "#S...#...........P...........#",
 "#....#..cTTc...cTTc...cTTc...#",
 "#....#..cTTc...cTTc...cTTc...#",
 "#....#.......................#",
 "#....#####....P#######.....P.#",
 "#............................#",
 "#...cTTc...cTTc....cTTc......#",
 "#...cTTc...cTTc....cTTc......#",
 "#............................#",
 "#KKKKKKK...P#########....#####",
 "#...........#................#",
 "#..cTTc.....#...cTTc..cTTc...#",
 "#...........P................#",
 "#DD###########################"},
{"##############################",
 "#............P...............#",
 "#..cTTc...cTTc...cTTc...cTTc.#",
 "#..cTTc...cTTc...cTTc...cTTc.#",
 "#......P................P....#",
 "#..........PPPPPPPP..........#",
 "#.cTTc.....PKKKKKKP.....cTTc.#",
 "#.cTTc.....PKKKKKKP.....cTTc.#",
 "#..........PP....PP..........#",
 "#.....P..................P...#",
 "#..cTTc...cTTc...cTTc...cTTc.#",
 "#..cTTc...cTTc...cTTc...cTTc.#",
 "#S...........................#",
 "#...........P................#",
 "#########################DD###"},
{"##############################",
 "#..........#.................#",
 "#..cTTc....#..cTTc...cTTc....#",
 "#..cTTc.......cTTc...cTTc....#",
 "#..........#.................#",
 "#.KKKKKKK..#....P.......P....#",
 "#..........####..######..#####",
 "#............................#",
 "#.cTTc..P....cTTc...cTTc.....#",
 "#.cTTc.......cTTc...cTTc.....#",
 "#............................#",
 "######..####......####..######",
 "#..........#......#........P.#",
 "#.S..P............#..cTTc....#",
 "##########################DD##"},
{"#####DD#######################",
 "#............................#",
 "#..KKKK...KKKK....KKKK..P....#",
 "#............................#",
 "#..cTTc..............cTTc....#",
 "#..cTTc...cTTc.P.....cTTc....#",
 "#.........cTTc...............#",
 "####...#############...#######",
 "#............................#",
 "#..cTTc...P...cTTc...cTTc....#",
 "#..cTTc.......cTTc...cTTc....#",
 "#............................#",
 "#......P####......####.......#",
 "#.............P............S.#",
 "##############################"},
{"###########################DD#",
 "#...........#................#",
 "#..cTTc.....#..cTTc..cTTc....#",
 "#..cTTc........cTTc..cTTc....#",
 "#...........#................#",
 "#####..P#####.....P###########",
 "#............................#",
 "#..cTTc...cTTc...cTTc..cTTc..#",
 "#..cTTc...cTTc...cTTc..cTTc..#",
 "#............................#",
 "########....P#######P....#####",
 "#..........#.................#",
 "#.S.P......#..cTTc...KKKKKKKK#",
 "#...P........................#",
 "##############################"},
{"##############################",
 "#.S........#.................#",
 "#..........#..KKKKKKKKKKKK...#",
 "#..cTTc....#.................#",
 "#..cTTc.......cTTc....cTTc...#",
 "#..........#..cTTc....cTTc...#",
 "#..........#.................#",
 "#####..#########..#####..#####",
 "#............................#",
 "#..KKKKKKKK....KKKKKKKK..P...#",
 "#............................#",
 "#..cTTc...cTTc....cTTc.......#",
 "#..cTTc...cTTc.P..cTTc.......#",
 "#............................#",
 "#########################DD###"},
{"#DD###########################",
 "#............................#",
 "#..cTTc.#..cTTc..#.cTTc......#",
 "#..cTTc.#..cTTc..#.cTTc...P..#",
 "#.......#........#...........#",
 "#............................#",
 "######...KKKKKKKKKKK...#######",
 "######...KKKKKKKKKKK...#######",
 "#............................#",
 "#.......#........#...........#",
 "#..cTTc.#..cTTc..#.cTTc......#",
 "#..cTTc.#..cTTc..#.cTTc...P..#",
 "#............................#",
 "#...P....................S...#",
 "##############################"},
{"##########DD##################",
 "#............................#",
 "#..cTTc....cTTc....cTTc......#",
 "#............................#",
 "#..KKKKKKKKKKKK..KKKKKKKKK...#",
 "#..K.....................K...#",
 "#..K..cTTc....cTTc..P....K...#",
 "#.....cTTc....cTTc...........#",
 "#..K.....................K...#",
 "#..KKKKKKKK..KKKKKKKKKKKKK...#",
 "#............................#",
 "#..cTTc...cTTc...cTTc...P....#",
 "#..cTTc...cTTc...cTTc........#",
 "#........................S...#",
 "##############################"},
{"##############################",
 "#....#..........#............#",
 "#.S..#..cTTc....#..cTTc..P...#",
 "#....#..cTTc.......cTTc......#",
 "#.......cTTc....#............#",
 "#....#..........#####...######",
 "###..######..####............#",
 "#............#......cTTc.....#",
 "#..cTTc...P.....P...cTTc..P..#",
 "#..cTTc......#......cTTc.....#",
 "#............#...............#",
 "#####..#######..######..######",
 "#............................#",
 "#..KKKKKK.....cTTc......P....#",
 "##########################DD##"},
{"#DD###########################",
 "#......#.....................#",
 "#..P...#..cTTc..P..cTTc..cTTc#",
 "#......#..cTTc.....cTTc..cTTc#",
 "#............................#",
 "####..####..#####P..####..####",
 "#............................#",
 "#..cTTc...P..cTTc..P...cTTc..#",
 "#..cTTc......cTTc......cTTc..#",
 "#............................#",
 "####..######..#####..####..###",
 "#........#...........#.......#",
 "#..KKKK..#..cTTc..P..#..P..S.#",
 "#...........cTTc.............#",
 "##############################"}};
// garson devriye noktalari (karo x,y), -1 son
static const signed char WP[NMEK][NW][9]={
 {{9,2,9,10,-1},{16,5,25,5,25,13,16,13,-1}},
 {{10,5,20,5,20,10,10,10,-1},{2,7,11,7,-1},{22,7,28,7,-1},{2,10,7,13,-1},{22,5,27,1,-1}},
 {{7,4,26,4,26,6,7,6,-1},{9,9,23,9,23,6,9,6,-1},{9,13,2,11,9,11,-1}},
 {{2,5,9,5,9,9,2,9,-1},{20,5,27,5,27,9,20,9,-1},{2,1,12,1,-1},{15,9,15,12,27,12,-1}},
 {{2,4,10,1,-1},{13,1,27,1,27,4,13,4,-1},{2,7,27,7,27,10,2,10,-1},{20,12,25,12,-1}},
 {{2,3,26,3,-1},{8,4,19,4,19,6,8,6,-1},{2,8,27,8,27,11,2,11,-1},{12,13,2,13,-1},{12,11,12,8,-1}},
 {{9,11,9,9,15,9,-1},{2,6,27,6,27,9,2,9,-1},{14,1,26,4,14,4,-1},{16,13,22,9,-1}},
 {{2,6,9,2,-1},{13,3,27,3,27,6,13,6,-1},{2,8,27,8,27,10,2,10,-1},{8,13,24,13,-1},{16,11,16,13,-1}},
 {{4,1,26,1,-1},{2,5,27,5,-1},{7,5,7,8,21,8,21,5,-1},{27,9,2,8,-1},{3,12,21,12,-1}},
 {{2,1,27,1,27,3,2,3,-1},{2,10,27,10,-1},{5,5,23,5,23,8,5,8,-1},{27,4,27,10,-1},{8,13,22,13,-1}},
 {{6,4,14,1,14,4,-1},{2,7,11,7,11,10,2,10,-1},{18,6,27,6,27,10,18,10,-1},{2,12,20,12,-1},{18,4,27,1,-1}},
 {{11,13,17,11,20,13,-1},{2,6,27,6,-1},{27,9,2,9,-1},{8,4,28,4,15,1,-1},{5,1,2,4,5,6,-1}}};

// her mekanin kendi menusu: ad, fiyat, kacista verdigi guc, resim
typedef struct{const char*n;int tl,pw,re;}Yemek;
static const Yemek MENU[NMEK][5]={
 {{"TAVUK DÜRÜM",140,1,12},{"İSKENDER",380,3,3},{"PİLAV ÜSTÜ",260,4,0},{"ET DÜRÜM",210,0,12},{"AYRAN",40,5,15}},
 {{"MERCİMEK",90,4,8},{"EZOGELİN",95,0,9},{"KELLE PAÇA",230,6,10},{"İŞKEMBE",180,2,11},{"AYRAN",40,1,15}},
 {{"KIYMALI",210,3,4},{"KAŞARLI",200,4,4},{"KUŞBAŞILI",280,6,4},{"LAHMACUN",120,1,1},{"KÜNEFE",220,2,2}},
 {{"MENEMEN",190,0,13},{"SUCUKLU",240,3,13},{"SİMİT",30,1,14},{"BAL KAYMAK",260,2,5},{"GÖZLEME",170,4,1}},
 {{"ADANA",380,0,0},{"URFA",370,4,0},{"KABURGA",560,7,7},{"CİĞER ŞİŞ",340,3,0},{"ŞALGAM",50,5,37}},
 {{"YARIM",220,0,12},{"TAM KOKOREÇ",400,3,12},{"MİDYE DOLMA",180,1,19},{"KUMPİR",310,6,13},{"TURŞU SUYU",45,5,37}},
 {{"LEVREK",620,6,6},{"ÇUPRA",580,4,6},{"HAMSİ TAVA",320,1,6},{"KALAMAR",450,2,17},{"KARİDES",690,3,19}},
 {{"BAKLAVA",340,5,5},{"KÜNEFE",320,2,2},{"KATMER",420,3,4},{"DONDURMA",150,6,20},{"SÜTLAÇ",160,4,10}},
 {{"DUBLE BURGER",480,6,16},{"PATATES",160,1,17},{"KANAT",390,7,0},{"PEYNİRLİ",420,3,16},{"KOLA",90,0,37}},
 {{"SOMON",680,4,18},{"MAKİ",590,1,18},{"RAMEN",640,0,9},{"TEMPURA",740,2,17},{"KARIŞIK",980,3,18}},
 {{"TOMAHAWK",2400,7,7},{"ANTRİKOT",1600,3,7},{"LOKUM ET",1450,5,0},{"KUZU İNCİK",1300,6,7},{"TRÜFLÜ",780,2,17}},
 {{"KUZU TANDIR",2100,7,7},{"ALTIN TATLI",2600,2,21},{"HÜNKAR",1700,4,3},{"KAZ DOLMA",2900,6,7},{"ŞERBET",450,0,37}}};
// mekanin kurali; gece turunda bir tane daha eklenir
enum { Z_KAYGAN=1,Z_KEDI=2,Z_DUMAN=4,Z_ANAHTAR=8,Z_KAMERA=16,Z_KARANLIK=32 };
static const unsigned char KURAL[NMEK]={0,Z_KAYGAN,Z_KEDI,Z_KEDI,Z_DUMAN,Z_DUMAN|Z_KAYGAN,Z_KEDI|Z_KAYGAN,Z_ANAHTAR,Z_KAMERA,Z_KAMERA|Z_KAYGAN,Z_ANAHTAR|Z_KARANLIK,Z_KAMERA|Z_ANAHTAR};
int resto_kural(int l){ int z=KURAL[l%NMEK]; if(l>=NMEK)z|=Z_KARANLIK|(z&Z_ANAHTAR?Z_KAMERA:Z_ANAHTAR); return z; }
const char*resto_kural_ad(int z){ return z==Z_KAYGAN?"ISLAK ZEMİN: KOŞARSAN KAYARSIN":z==Z_KEDI?"KEDİ: YANINDA KOŞMA, ELE VERİR":z==Z_DUMAN?"DUMAN: İÇİNE GİR, SAKLAN":z==Z_ANAHTAR?"KAPI KİLİTLİ: ANAHTARI BUL":z==Z_KAMERA?"KAMERA: KAŞIK ATIP BOZ":"KARANLIK: AZ GÖRÜRSÜN"; }
// ucuncu yildiz icin ozel hedef
enum { Y_GIZLI,Y_TABAK,Y_VUR,Y_SON,Y_HIZ,Y_IKRAM };
static const unsigned char OZEL[NLEV][2]={{Y_TABAK,3},{Y_IKRAM,2},{Y_VUR,1},{Y_SON,2},{Y_GIZLI,0},{Y_HIZ,18},{Y_IKRAM,3},{Y_TABAK,5},{Y_VUR,2},{Y_HIZ,20},{Y_SON,3},{Y_GIZLI,0},
 {Y_VUR,2},{Y_GIZLI,0},{Y_TABAK,5},{Y_HIZ,18},{Y_IKRAM,3},{Y_VUR,3},{Y_SON,3},{Y_GIZLI,0},{Y_HIZ,20},{Y_TABAK,5},{Y_VUR,3},{Y_IKRAM,4}};
void resto_ozel(int l,char*b,int n){ static const char*const A[]={"HİÇ GÖRÜNMEDEN ÇIK","%d TABAK BİTİR","%d KEZ GARSON SERSEMLET","%d KEZ SON ANDA BIRAK","%d SANİYEDE KAPIYA VAR","%d İKRAM TOPLA"}; snprintf(b,(size_t)n,A[OZEL[l][0]],OZEL[l][1]); }

// her yemek kacista bir guc verir
static const char*const PWN[8]={"ACI: HIZLI KOŞ","+3 KAŞIK","YAĞLI ZEMİN x2","KAÇIŞTA TURBO","UZUN NEFES","SESSİZ ADIM","1 KEZ KURTUL","KEMİK: BAYILT x2"};
typedef struct { float x,y,ang,det; int st,wp,wait,tx,ty,nx,ny,lost,on,carry,stun; } Waiter;
#define NWA (NW+1)              // sonuncusu patron
enum { PATROL,CHECK,CHASE };
static int lvl,bolum,kural,phase,tmr,end; static float zl;             // lvl: mekan, bolum: geceyle birlikte, zl: zorluk 0-5
static int ikram,sonsay,sure_; static Waiter w[NWA];
static int mx,my,eaten[5],bit[5],pw[8],lastbite,son,bones,oils,lives;       // mx,my: harita aynalama
static struct{int x,y,on,k;}loot[6]; static struct{float x,y;int n;}oil[8];
// yemek bolumu
static int dcur,look,lookt,choke; static float susp,throat;
// kacis bolumu
static int door;
#define DOORT ((int)(40*zf(.8f,1.4f)))
static float x,y,breath; static int dir,moving,running,spoons; static float fx,fy;
static struct{float x,y,vx,vy;int t,bone;} spoon; static int sayt; static const char*say;
static struct{float x,y;int t;} ring;

static int alarm_; static Waiter kam[2],kedi[2]; static int kamt,kedt,anx,any_,anvar,kay_,kit; static float kayx,kayy; static struct{int x,y;}isl[14]; static struct{float x,y,r,v;}dum[5];
int resto_hedef(int l){ int t=0; for(int i=0;i<5;i++)t+=MENU[l%NMEK][i].tl; if(l>=NMEK)t=t*3/2; return (t*82/100+60)/50*50; }
int resto_zl(void){ return (int)(zl+.5f); }
int resto_gizli(void){ return !alarm_; }
static int fiyat(int i){ int t=MENU[lvl][i].tl; return bolum>=NMEK?t*3/2:t; }
int resto_yildiz(void){ const unsigned char*o=OZEL[bolum]; int v=o[0]==Y_GIZLI?!alarm_:o[0]==Y_TABAK?resto_tabak>=o[1]:o[0]==Y_VUR?resto_vur>=o[1]:o[0]==Y_SON?sonsay>=o[1]:o[0]==Y_HIZ?sure_<=o[1]*60:ikram>=o[1]; return 1|(resto_bill>=resto_hedef(bolum))<<1|v<<2; }
static char cell(int cx,int cy){ return cx<0||cy<0||cx>=MW||cy>=MH?'#':MAP[lvl][my?MH-1-cy:cy][mx?MW-1-cx:cx]; }
static int wpx(int i,int k){ int v=WP[lvl][i][k*2]; return mx?MW-1-v:v; }
static int wpy(int i,int k){ int v=WP[lvl][i][k*2+1]; return my?MH-1-v:v; }
static int wpn(int i){ int n=0; while(n<4&&WP[lvl][i][n*2]>0)n++; return n; }
static int solid(int cx,int cy){ char c=cell(cx,cy); return c!='.'&&c!='S'&&c!='D'; }
static int solidp(float a,float b){ return solid((int)floorf(a/TS),(int)floorf(b/TS)); }
static int los(float x0,float y0,float x1,float y1){
    float d=hypotf(x1-x0,y1-y0); int n=(int)(d/4)+1;
    for(int i=1;i<n;i++)if(solidp(x0+(x1-x0)*i/n,y0+(y1-y0)*i/n))return 0;
    return 1;
}
static void slide_move(float*a,float*b,float dx,float dy){
    const float r=5;
    if(!solidp(*a+dx+(dx>0?r:-r),*b-r+1)&&!solidp(*a+dx+(dx>0?r:-r),*b+r-1))*a+=dx;
    if(!solidp(*a-r+1,*b+dy+(dy>0?r:-r))&&!solidp(*a+r-1,*b+dy+(dy>0?r:-r)))*b+=dy;
}
// hedeften geriye BFS; garsonun bir sonraki karosunu secer
static void next_tile(Waiter*g,int tx,int ty){
    static short d[MH][MW],q[MW*MH]; int a=0,b=0,cx=(int)g->x/TS,cy=(int)g->y/TS;
    static const int DX[4]={1,-1,0,0},DY[4]={0,0,1,-1};
    memset(d,-1,sizeof d); g->nx=cx;g->ny=cy;
    if(solid(tx,ty))return;
    d[ty][tx]=0;q[b++]=(short)(ty*MW+tx);
    while(a<b){ int c=q[a++],X=c%MW,Y=c/MW; if(X==cx&&Y==cy)break;
        for(int i=0;i<4;i++){int u=X+DX[i],v=Y+DY[i]; if(!solid(u,v)&&d[v][u]<0){d[v][u]=(short)(d[Y][X]+1);q[b++]=(short)(v*MW+u);}} }
    int best=d[cy][cx]; if(best<=0)return;
    for(int i=0;i<4;i++){int u=cx+DX[i],v=cy+DY[i]; if(!solid(u,v)&&d[v][u]>=0&&d[v][u]<best){best=d[v][u];g->nx=u;g->ny=v;}}
}
static void turn(Waiter*g,float a,float sp){ float d=a-g->ang; while(d>3.14159f)d-=6.28318f; while(d<-3.14159f)d+=6.28318f;
    g->ang+=d>sp?sp:d<-sp?-sp:d; }
static int walk_to(Waiter*g,int tx,int ty,float sp){     // vardiysa 1
    float gx=g->nx*TS+8.f,gy=g->ny*TS+8.f,d=hypotf(gx-g->x,gy-g->y);
    if(d<=sp){ g->x=gx;g->y=gy; if(g->nx==tx&&g->ny==ty)return 1; next_tile(g,tx,ty);
        return g->nx==(int)gx/TS&&g->ny==(int)gy/TS; }
    g->x+=(gx-g->x)/d*sp;g->y+=(gy-g->y)/d*sp; turn(g,atan2f(gy-g->y,gx-g->x),.13f); return 0;
}
static void noise_at(float a,float b,float r){
    ring.x=a;ring.y=b;ring.t=20;
    for(int i=0;i<NWA;i++)if(w[i].on&&!w[i].stun&&w[i].st!=CHASE&&hypotf(w[i].x-a,w[i].y-b)<r){
        int tx=(int)a/TS,ty=(int)b/TS; if(solid(tx,ty))continue;
        if(w[i].st==PATROL)w[i].wait=18;
        w[i].st=CHECK;w[i].tx=tx;w[i].ty=ty;w[i].lost=0; }
}
static int is_floor(int i,int j){ return cell(i,j)=='.'; }
static void flood(short r[MH][MW],int sx,int sy){
    static short q[MW*MH]; int a=0,b=0; memset(r,-1,sizeof(short)*MH*MW); r[sy][sx]=0;q[b++]=(short)(sy*MW+sx);
    while(a<b){ int c=q[a++],X=c%MW,Y=c/MW; static const int DX[4]={1,-1,0,0},DY[4]={0,0,1,-1}; for(int i=0;i<4;i++){int u=X+DX[i],v=Y+DY[i]; if(!solid(u,v)&&r[v][u]<0){r[v][u]=(short)(r[Y][X]+1);q[b++]=(short)(v*MW+u);}} }
}
static int bos_karo(short r[MH][MW],int uzak,int*a,int*b){ for(int t=0;t<300;t++){ *a=rr(1,MW-2);*b=rr(1,MH-2); if(is_floor(*a,*b)&&r[*b][*a]>uzak)return 1; } return 0; }
static int kapidan(int a,int b){ int m=99; for(int j=0;j<MH;j++)for(int i=0;i<MW;i++)if(cell(i,j)=='D'&&abs(i-a)+abs(j-b)<m)m=abs(i-a)+abs(j-b); return m; }
static void kurallar_kur(short r[MH][MW]){          // mekana ozel tehlikeler
    int a,b; memset(kam,0,sizeof kam);memset(kedi,0,sizeof kedi);memset(isl,0,sizeof isl);memset(dum,0,sizeof dum);kamt=kedt=kay_=kit=0;anvar=!(kural&Z_ANAHTAR);anx=any_=0; gorus=kural&Z_KARANLIK?80:92;
    if(!anvar)for(int t=0;t<80;t++)if(bos_karo(r,9,&a,&b)){ anx=a;any_=b; if(kapidan(a,b)>8)break; }
    if(kural&Z_KAMERA)for(int n=0;n<2;n++)for(int t=0;t<200;t++)if(bos_karo(r,8,&a,&b)&&solid(a,b-1)&&cell(a,b-1)=='#'&&(!n||abs(a-(int)kam[0].x/TS)>7)){ kam[n].on=1;kam[n].x=a*TS+8;kam[n].y=b*TS+2;kam[n].ang=1.57f;kam[n].wp=rr(0,300);break; }
    if(kural&Z_KEDI)for(int n=0;n<2;n++)if(bos_karo(r,6,&a,&b)){ Waiter*g=kedi+n; g->on=1;g->nx=g->tx=a;g->ny=g->ty=b;g->x=a*TS+8;g->y=b*TS+8;g->wait=rr(20,120); }
    if(kural&Z_KAYGAN)for(int n=0;n<14;n++){ if(n%2==0||!is_floor(isl[n-1].x+1,isl[n-1].y)){ if(!bos_karo(r,4,&a,&b))continue; } else {a=isl[n-1].x+1;b=isl[n-1].y;} isl[n].x=a;isl[n].y=b; }
    if(kural&Z_DUMAN)for(int n=0;n<5;n++)if(bos_karo(r,3,&a,&b)){ dum[n].x=a*TS+8;dum[n].y=b*TS+8;dum[n].r=rr(24,32);dum[n].v=rf()<.5f?-.14f:.14f; }
}
static void start_escape(void){
    alarm_=0;ikram=sure_=resto_vur=0;phase=1;tmr=0;door=0;breath=100;spoon.t=0;ring.t=0;dir=1;fx=1;fy=0;
    // her tur baska harita; kapi ve masa sag ustteki kameranin altinda kalmasin
    for(int t=0;t<40;t++){ mx=rnd()&1;my=rnd()&1; int kotu=0; for(int j=0;j<5;j++)for(int i=24;i<MW;i++)if(cell(i,j)=='D'||cell(i,j)=='S')kotu=1; if(!kotu)break; }
    spoons=(susp>=100?1:2)+3*pw[1];bones=2*pw[7];oils=1+2*pw[2];lives=pw[6]+(sv.zor==1);resto_turbo=pw[3]>0;memset(oil,0,sizeof oil);
    for(int j=0;j<MH;j++)for(int i=0;i<MW;i++)if(cell(i,j)=='S'){x=i*TS+8;y=j*TS+8;}
    memset(w,0,sizeof w);
    for(int i=0;i<NW;i++)if(WP[lvl][i][0]>0){ Waiter*g=w+i; g->on=1; int n=wpn(i),k=rr(0,n-1),best=0; float bd=0;
        for(int q=0;q<n;q++){ float d=hypotf(wpx(i,q)*TS+8-x,wpy(i,q)*TS+8-y); if(d>bd){bd=d;best=q;} }
        if(hypotf(wpx(i,k)*TS+8-x,wpy(i,k)*TS+8-y)<110)k=best;       // oyuncunun dibinden baslamasin
        g->nx=wpx(i,k);g->ny=wpy(i,k);g->x=g->nx*TS+8.f;g->y=g->ny*TS+8.f;g->wp=(k+1)%n;g->wait=rr(0,70);g->ang=rf()*6.28f;g->carry=i&1; }
    { static short r[MH][MW]; flood(r,(int)x/TS,(int)y/TS); for(int n=0;n<6;n++){ loot[n].on=0; for(int t=0;t<200;t++){ int a=rr(1,MW-2),b=rr(1,MH-2),ok=is_floor(a,b)&&r[b][a]>5; for(int m=0;m<n;m++)if(loot[m].on&&abs(loot[m].x-a)+abs(loot[m].y-b)<5)ok=0; if(ok){loot[n].x=a;loot[n].y=b;loot[n].on=1;loot[n].k=MENU[lvl][rr(0,4)].re;break;} } } kurallar_kur(r); }
    fx_reset(); { static const int K[]={G_HIDDEN,G_LOOT,G_SLIP,G_HEAD}; int k=K[rnd()&3]; task_new(k,k==G_LOOT?4:1,60,200+(int)(zl*100)); }
    say=anvar?"KAPIYA KAÇ!":"ÖNCE ANAHTARI BUL!";sayt=100;music(3);
}
void resto_start(int l){
    bolum=l;lvl=l%NMEK;kural=resto_kural(l);zl=lvl*4/11.f+(l>=NMEK?1.3f:0);resto_tabak=resto_vur=sonsay=alarm_=0;phase=0;tmr=0;end=0;dcur=0;look=0;lookt=100;choke=0;susp=throat=0;resto_bill=0;resto_caught=0;resto_turbo=0;sayt=0;lastbite=-99;son=0;mx=my=0;
    memset(eaten,0,sizeof eaten);memset(bit,0,sizeof bit);memset(pw,0,sizeof pw);fx_reset();
    live_reset();music(1);
}

#define NB(i) (8+(MENU[lvl][i].tl>900?12:MENU[lvl][i].tl/75))              // tabak kac lokma
#define EATSEC 27
static int left_dishes(void){ int n=0; for(int i=0;i<5;i++)n+=!eaten[i]; return n; }
static int eat_update(void){
    tmr++;fx_tick(); if(sayt>0)sayt--;
    static int was; int d=0; if(in.lx>70)d=1; if(in.lx<-70)d=-1; int mv=d&&!was?d:0; was=d!=0;
    if(in.pressed&B_RIGHT)mv=1;
    if(in.pressed&B_LEFT)mv=-1;
    if(mv&&left_dishes()){ do dcur=(dcur+mv+5)%5; while(eaten[dcur]); sfx(SFX_MOVE); }
    int eating=(in.held&B_X)&&!choke&&!eaten[dcur],k=dcur;
    if(--lookt<=0){
        if(look==0){look=1;lookt=rr(30,46)-(int)(zl*2);sfx(SFX_MOVE);}
        else if(look==1&&rr(0,99)<27){ look=0;lookt=rr(25,70);say="YANLIŞ ALARM";sayt=40; }                     // garson blof yapti
        else if(look==1){ look=2;lookt=rr(38,80);
            if(!eating&&tmr-lastbite<=15){ son++;sonsay++; int t=30*son; resto_bill+=t;susp-=12;if(susp<0)susp=0; pop_add(330,104,C_KICK,"SON ANDA! +%d TL",t);sfx(SFX_WIN);live_event(CH_GOOD,10+son*3); } }
        else {look=0;lookt=rr((int)(50-zl*3),(int)(150-zl*14));}
    }
    if(choke>0){ choke--; if(look==2)susp+=.35f; }
    if(eating){
        throat+=.8f;lastbite=tmr;
        if(tmr%7==0){ int n=NB(k); bit[dcur]++;resto_bill+=fiyat(k)/n;burst(172,120,2,RGB(214,140,60)); if(tmr%14==0)sfx(SFX_EAT);
            if(bit[dcur]>=n){ resto_bill+=fiyat(k)%n;eaten[dcur]=1;resto_tabak++;{ static const char*const YE[]={"BİRAZ TUZU EKSİK!","LEZZET BUDUR ARKADAŞLAR!","DUR BAKAYIM... OLUR!"}; genc_der(YE[rnd()%3],W-90,84); }pw[MENU[lvl][k].pw]++;sfx(SFX_COIN);burst(54+dcur*82,205,14,C_YEL);pop_add(311,140,C_KICK,"GÜÇ: %s",PWN[MENU[lvl][k].pw]);live_event(CH_GOOD,12);
                if(left_dishes())while(eaten[dcur])dcur=(dcur+1)%5; } }
        if(look==2){susp+=(1.7f+zl*.15f)*zf(.65f,1.35f);shake=2;if(son){son=0;} if(tmr%20==0)live_event(CH_TENSE,3);}
        if(throat>=100){choke=70;throat=45;sfx(SFX_BAD);live_event(CH_BAD,2);susp+=8;}
    } else { throat-=1.7f; if(throat<0)throat=0; if(look!=2){susp-=.05f;if(susp<0)susp=0;} }
    if(susp>=100){susp=100;sfx(SFX_BELL);start_escape();say="GARSON ŞÜPHELENDİ! KAÇ!";return RUNNING;}
    int done=5-left_dishes();
    if((done>0&&(in.pressed&B_O))||done>=5||tmr>60*EATSEC){ sfx(SFX_OK); start_escape(); }
    return RUNNING;
}
#define RDER(a) genc_der(YSOZ(a),W-41,104)
static const char*const RVUR[]={"YA SUS LAN SUS!","MESAJ İLETİLDİ!","BOŞ YAPMA!","ŞİKAYET EDECEĞİM SENİ!"},*const RGOR[]={"BİZİ İYİ KARŞILAMADILAR!","NE HESABI, BEN FENOMENİM!","İŞİ YOK, İŞ ÇIKARTIYOR İŞTE!"},*const RKAY[]={"YAKIŞTIRAMADIM!","DUR BAKAYIM, DUR!"},*const RYAK[]={"PARAMI GERİ İSTİYORUM!","BİRAZ TUZU EKSİKTİ ZATEN!","HEMEN İADE!"},*const RCIK[]={"ÇOK FENA KEYİFLİYİM ÇOK!","GÖZÜN MÜ AÇILDI?"};
static void knock(Waiter*g,int t,const char*s,int p){ resto_vur++; if(t>100||rnd()%2)RDER(RVUR); g->stun=t;g->st=CHECK;g->det=0;g->lost=60;g->wait=0;g->tx=(int)g->x/TS;g->ty=(int)g->y/TS;resto_bill+=p;pop_add((int)g->x,(int)g->y+OY-34,C_KICK,"%s +%d",s,p);burst((int)g->x,(int)g->y+OY-10,14,C_WHITE);shake=7;sfx(SFX_BIG);live_event(CH_GOOD,14);cam_mood(FC_HAPPY,75); }
static int escape_update(void){
    tmr++;fx_tick();
    if(sayt>0)sayt--;
    if(ring.t>0)ring.t--;
    if(end){ return --end==0?(resto_caught?LOST:WON):RUNNING; }
    { int r=task_take(); if(r){resto_bill+=r;pop_add((int)x,(int)y+OY-44,C_KICK,"BAĞIŞ +%d TL",r);} }
    float dx=0,dy=0;
    if(in.held&B_LEFT)dx=-1;
    if(in.held&B_RIGHT)dx=1;
    if(in.held&B_UP)dy=-1;
    if(in.held&B_DOWN)dy=1;
    if(in.lx*in.lx+in.ly*in.ly>40*40){dx=in.lx/128.f;dy=in.ly/128.f;}
    float m=hypotf(dx,dy); if(m>1){dx/=m;dy/=m;m=1;}
    moving=m>.2f; running=moving&&(in.held&(B_O|B_R))&&breath>0;
    float sp=running?2.35f*(1+.14f*pw[0]):1.5f;
    if(kay_>0){ kay_--; slide_move(&x,&y,kayx,kayy); moving=running=0; }
    if(moving){ slide_move(&x,&y,dx*sp,dy*sp);fx=dx/m;fy=dy/m; if(dx>.2f)dir=1; if(dx<-.2f)dir=-1; }
    if(running){ breath-=(pw[4]?.55f:.95f)*(100-ekip_yuzde(E_AYK))/100; if(breath<=0)breath=-20; if(tmr%18==0)noise_at(x,y,pw[5]?30:80); if(tmr%6==0)burst((int)x,(int)y+OY+4,1,RGB(200,190,170)); }
    else {breath+=.42f;if(breath>100)breath=100;}
    // firlat: once kemik (bayiltir), sonra kasik (dikkat dagitir, isabet ederse sersemletir)
    if((in.pressed&B_S)&&!spoon.t&&(bones>0||spoons>0)){ spoon.bone=bones>0; if(spoon.bone)bones--; else spoons--; spoon.x=x;spoon.y=y;spoon.vx=fx*4.6f;spoon.vy=fy*4.6f;spoon.t=26;sfx(SFX_THROW); }
    if((in.pressed&B_T)&&oils>0){ for(int i=0;i<8;i++)if(!oil[i].n){oil[i].x=x;oil[i].y=y+3;oil[i].n=2;oils--;sfx(SFX_BAD);break;} }
    if(spoon.t>0){ int hit=0; for(int i=0;i<NWA;i++)if(w[i].on&&!w[i].stun&&hypotf(w[i].x-spoon.x,w[i].y-spoon.y)<12){ knock(w+i,spoon.bone?260:75,spoon.bone?"BAYILDI!":"TAM İSABET!",spoon.bone?60:40);task_hit(G_HEAD);hit=1;break; }
        for(int i=0;i<2;i++)if(!hit&&kam[i].on&&!kam[i].stun&&hypotf(kam[i].x-spoon.x,kam[i].y-spoon.y)<18){ kam[i].stun=1;hit=1;resto_bill+=60;pop_add((int)kam[i].x,(int)kam[i].y+OY-10,C_KICK,"KAMERA BOZULDU +60");burst((int)kam[i].x,(int)kam[i].y+OY-4,14,C_YEL);sfx(SFX_BIG);shake=5;live_event(CH_GOOD,10); }
        if(hit)spoon.t=0;
        else if(solidp(spoon.x+spoon.vx,spoon.y+spoon.vy)||--spoon.t==0){spoon.t=0;noise_at(spoon.x,spoon.y,130);sfx(SFX_BLOCK);} else {spoon.x+=spoon.vx;spoon.y+=spoon.vy;} }
    for(int i=0;i<6;i++)if(loot[i].on&&hypotf(loot[i].x*TS+8-x,loot[i].y*TS+8-y)<13){ loot[i].on=0;ikram++; int p=60+lvl*20; resto_bill+=p;breath=100;pop_add((int)x,(int)y+OY-36,C_YEL,"İKRAM +%d",p);burst((int)x,(int)y+OY-8,8,C_YEL);sfx(SFX_EAT);sfx(SFX_COIN);cam_mood(FC_HAPPY,55);task_hit(G_LOOT); }
    if(!anvar&&hypotf(anx*TS+8-x,any_*TS+8-y)<14){ anvar=1;say="ANAHTAR SENDE! KAPIYA!";sayt=100;sfx(SFX_WIN);burst((int)x,(int)y+OY-8,16,C_YEL);cam_mood(FC_HAPPY,70);live_event(CH_GOOD,14); }
    int dumanda=0; for(int i=0;i<5;i++)if(dum[i].r>0){ dum[i].x+=dum[i].v; if(dum[i].x<24||dum[i].x>W-24)dum[i].v=-dum[i].v; if(hypotf(dum[i].x-x,dum[i].y-y)<dum[i].r-5)dumanda=1; }
    if(kay_>0&&kay_==1)kit=40; if(kit>0)kit--;
    if(running&&!kay_&&!kit)for(int i=0;i<14;i++)if(isl[i].x&&isl[i].x==(int)x/TS&&isl[i].y==(int)y/TS){ kay_=30;kayx=fx*2.2f;kayy=fy*2.2f;noise_at(x,y,80);pop_add((int)x,(int)y+OY-36,C_RED,"KAYDIN!");sfx(SFX_BAD);cam_mood(FC_PANIC,50);break; }
    if(kedt>0)kedt--;
    for(int i=0;i<2;i++)if(kedi[i].on){ Waiter*g=kedi+i; if(g->wait>0)g->wait--; else if(walk_to(g,g->tx,g->ty,.6f)){ for(int t=0;t<20;t++){int a=rr(1,MW-2),b=rr(1,MH-2);if(is_floor(a,b)){g->tx=a;g->ty=b;break;}} g->wait=rr(40,160); }
        if(!kedt&&running&&hypotf(g->x-x,g->y-y)<30){ kedt=240;g->wait=60;noise_at(g->x,g->y,140);pop_add((int)g->x,(int)g->y+OY-18,C_YEL,"MİYAAAV!");sfx(SFX_SQUAWK);live_event(CH_TENSE,6); } }
    if(kamt>0)kamt--;
    for(int i=0;i<2;i++)if(kam[i].on&&!kam[i].stun){ Waiter*g=kam+i; g->ang=1.57f+sinf((tmr+g->wp)*.014f)*.95f; float d=hypotf(x-g->x,y-g->y); g->det=0;
        if(tmr>45&&!kamt&&!dumanda&&d<SIGHT&&fabsf(atan2f(y-g->y,x-g->x)-g->ang)<.6f&&los(g->x,g->y+6,x,y)){ kamt=200;noise_at(x,y,190);say="KAMERAYA YAKALANDIN!";sayt=70;sfx(SFX_BELL);live_event(CH_TENSE,12); } if(kamt>150)g->det=1; }
    if(tmr==60*(lvl%3==2?14:32)){ Waiter*g=w+NW; int di=1,dj=1; for(int j=0;j<MH;j++)for(int i=0;i<MW;i++)if(cell(i,j)=='D'){di=i;dj=j;} memset(g,0,sizeof*g);g->on=1;g->nx=di;g->ny=dj;g->x=di*TS+8;g->y=dj*TS+8;g->st=CHECK;g->tx=(int)x/TS;g->ty=(int)y/TS;{ static char pg[48]; snprintf(pg,sizeof pg,"%s GELDİ!",RPATRON[lvl]); say=pg; }sayt=110;sfx(SFX_BELL);shake=8;live_event(CH_TENSE,20); }

    int chasing=0; float mlt=1+susp/120.f;
    for(int i=0;i<NWA;i++){ Waiter*g=w+i; if(!g->on)continue;
        if(g->stun>0){ g->stun--; continue; }
        for(int q=0;q<8;q++)if(oil[q].n&&hypotf(oil[q].x-g->x,oil[q].y-g->y)<11){ oil[q].n--; knock(g,190,"KAYDI!",50);task_hit(G_SLIP);break; }
        if(g->stun)continue;
        float d=hypotf(x-g->x,y-g->y), a=atan2f(y-g->y,x-g->x), da=a-g->ang;
        while(da>3.14159f)da-=6.28318f;
        while(da<-3.14159f)da+=6.28318f;
        int sees=(!(dumanda&&d>26)&&d<SIGHT&&fabsf(da)<.62f&&los(g->x,g->y,x,y))||(d<15);
        if(g->st!=CHASE){
            if(sees&&tmr>45){ g->det+=(1.25f-d/SIGHT)*.046f*mlt*zf(.6f,1.35f); if(tmr%30==0)live_event(CH_TENSE,4); }
            else if(g->det>0)g->det-=.008f;
            if(g->det>=1){ g->st=CHASE;g->lost=0;g->det=1;say=i==NW?"PATRON GÖRDÜ!":"HESABI ÖDEMEDİN!";sayt=80;alarm_++;RDER(RGOR);shake=8;sfx(SFX_SQUAWK);music(4);live_event(CH_TENSE,25);task_fail(G_HIDDEN);
                for(int k=0;k<NWA;k++)if(w[k].on&&w[k].st==PATROL&&hypotf(w[k].x-g->x,w[k].y-g->y)<130){w[k].st=CHECK;w[k].tx=(int)x/TS;w[k].ty=(int)y/TS;w[k].wait=20;} }
        }
        switch(g->st){
        case PATROL:
            if(i==NW){ g->st=CHECK;g->tx=(int)x/TS;g->ty=(int)y/TS;g->lost=0;g->wait=10;break; }                 // patron hep seni arar
            if(g->wait>0){ g->wait--; g->ang+=sinf(g->wait*.07f)*.028f; break; }
            if(walk_to(g,wpx(i,g->wp),wpy(i,g->wp),.78f+zl*.04f)){ g->wp++; if(g->wp>=wpn(i))g->wp=0; g->wait=rr(20,60); }
            break;
        case CHECK:
            if(g->wait>0){g->wait--;turn(g,atan2f(g->ty*TS+8-g->y,g->tx*TS+8-g->x),.1f);break;}
            if(g->lost){ g->ang+=.04f; if(--g->lost==0)g->st=PATROL; break; }
            if(walk_to(g,g->tx,g->ty,i==NW?1.25f:1.15f))g->lost=80;
            break;
        case CHASE:
            chasing=1;
            if(sees||(d<60&&los(g->x,g->y,x,y))){g->lost=0;g->tx=(int)x/TS;g->ty=(int)y/TS;} else g->lost++;
            { float cs=(1.78f+zl*.05f)*zf(.95f,1.05f);
              if(d<34&&los(g->x,g->y,x,y)){ slide_move(&g->x,&g->y,cosf(a)*cs,sinf(a)*cs);turn(g,a,.2f);g->nx=(int)g->x/TS;g->ny=(int)g->y/TS; }
              else walk_to(g,g->tx,g->ty,cs); }
            if(g->lost>150){ g->st=CHECK;g->lost=60;g->det=.3f;resto_bill+=50;say="İZİNİ KAYBETTİRDİN! +50";sayt=80;live_event(CH_GOOD,15); }
            break;
        }
        if(d<11&&tmr>45){
            if(lives>0){ lives--;RDER(RKAY);knock(g,150,"ELİNDEN KAYDIN!",80);continue; }
            resto_caught=1;end=110;RDER(RYAK);cam_mood(FC_HIT,200);say="YAKALANDIN!";sayt=110;shake=14;sfx(SFX_BIG);sfx(SFX_LOSE);music(0);live_event(CH_BAD,10);return RUNNING; }
    }
    static int was; if(was&&!chasing)music(3); was=chasing;
    if(cell((int)x/TS,(int)y/TS)!='D'){ if(door>0)door--; }
    else if(!anvar){ if(sayt<20){say="KİLİTLİ! ANAHTARI BUL!";sayt=70;sfx(SFX_BLOCK);} }
    else if(++door<DOORT){ if(door%14==1)sfx(SFX_MOVE); }        // agir kapi: acilana kadar dayan
    else { sure_=tmr; task_hit(G_HIDDEN); { int r=task_take(); resto_bill+=r; } end=70;{ static int ust; resto_yaya=rnd()&1; if(ust>=2)resto_yaya=0; if(ust<=-2)resto_yaya=1;                // ayni kacis en cok 2 kez ust uste
            ust=resto_yaya?(ust>0?ust+1:1):(ust<0?ust-1:-1); } say=resto_yaya?"SCOOTER YOK! KOŞ!":"SCOOTER'A ATLA!";cam_mood(resto_yaya?FC_PANIC:FC_HAPPY,80);sayt=70;RDER(RCIK);sfx(SFX_WIN);live_event(CH_GOOD,40); }
    return RUNNING;
}
int resto_update(void){ live_tick(); return phase?escape_update():eat_update(); }

// ---- Cizim ----
static void meter(int X,int Y,int wd,const char*n,float v,u32 c){
    text(X,Y,n,C_WHITE,1); int k=X+text_w(n,1)+4; rect(k,Y,wd,7,C_INK); if(v>0)rect(k+1,Y+1,(int)((wd-2)*(v>100?100:v)/100),5,c); frame(k,Y,wd,7,C_DIM);
}
static Look garson(void){ static const u32 Y[NMEK]={RGB(140,34,48),RGB(50,90,70),RGB(170,90,30),RGB(70,120,70),RGB(60,50,60),RGB(180,60,20),RGB(30,70,130),RGB(150,60,120),RGB(190,40,40),RGB(40,40,50),RGB(30,30,38),RGB(120,80,30)}; return (Look){RGB(232,178,140),RGB(30,26,32),Y[lvl],RGB(30,30,40),RGB(20,20,26),F_WAITER,0}; }
static const Look BOSS={RGB(224,170,132),RGB(150,150,156),RGB(30,30,40),RGB(24,24,32),RGB(20,20,26),F_WAITER,0};
static Look guest(int k){ static const u32 S[]={RGB(200,80,80),RGB(80,120,200),RGB(220,160,70),RGB(150,90,180),RGB(90,160,130)};
    static const u32 HR[]={RGB(40,28,26),RGB(110,70,40),RGB(150,150,155),RGB(170,110,50)};
    return (Look){k&1?RGB(238,190,155):RGB(205,150,112),HR[(k*7)&3],S[(k*3)%5],RGB(50,50,70),RGB(30,30,34),(k%3==0)?F_LONG:0,0}; }
// mekanin renkleri: duvar, yer, ortu
static const struct{u32 duvar,yer,ortu;}TM[NMEK]={{RGB(168,70,50),RGB(206,170,124),RGB(206,70,66)},{RGB(74,92,110),RGB(190,190,186),RGB(80,130,90)},{RGB(170,96,46),RGB(196,160,112),RGB(214,130,50)},{RGB(96,140,84),RGB(150,180,116),RGB(90,150,210)},{RGB(104,54,44),RGB(150,110,84),RGB(150,40,40)},{RGB(206,110,30),RGB(140,140,146),RGB(230,140,40)},
 {RGB(56,100,140),RGB(150,178,190),RGB(60,120,190)},{RGB(186,96,140),RGB(226,206,190),RGB(226,130,170)},{RGB(200,50,44),RGB(210,206,196),RGB(220,60,50)},{RGB(50,52,60),RGB(176,150,116),RGB(50,54,66)},{RGB(70,50,66),RGB(120,84,78),RGB(80,30,50)},{RGB(150,106,40),RGB(158,60,58),RGB(160,110,30)}};
void yildiz(int x,int y,int on){ static const unsigned short Y[9]={0x10,0x10,0x38,0x1FF,0xFE,0x7C,0x7C,0xEE,0xC6}; for(int j=0;j<9;j++)for(int i=0;i<9;i++)if(Y[j]>>(8-i)&1)rect(x+i,y+j,1,1,on?C_YEL:RGB(74,68,104)); }
// mekana ozel tezgah karosu (kacis haritasi)
static void tezgah(int X,int Y,int i){
    rect(X,Y-4,TS,TS+2,RGB(94,96,112));rect(X,Y-6,TS,8,RGB(190,194,206)); int f=T/8+i;
    switch(lvl){
    case 0: case 5: if(i%3==1){rect(X+7,Y-22,2,18,RGB(150,150,160));rect(X+3+(f&1),Y-20,10-(f&1)*2,13,RGB(150,84,44));rect(X+4,Y-17,8,2,RGB(190,120,64));rect(X+4,Y-12,8,2,RGB(190,120,64));} else rect(X+3,Y-8,10,4,RGB(214,160,90));break;
    case 1: disc(X+8,Y-5,6,RGB(70,72,86));oval(X+8,Y-8,6,3,RGB(226,150,50));if(f&2)rect(X+6,Y-15,1,4,C_WHITE);else rect(X+10,Y-16,1,4,C_WHITE);break;
    case 2: rect(X,Y-10,TS,12,RGB(150,80,56));if(i%2)rect(X+3,Y-7,10,8,f&1?RGB(255,170,40):RGB(255,120,30));break;
    case 3: rect(X+4,Y-14,8,9,RGB(200,60,50));rect(X+5,Y-17,6,3,RGB(210,214,224));if(f&2)rect(X+7,Y-22,1,4,C_WHITE);break;
    case 4: rect(X,Y-7,TS,7,RGB(46,42,48));for(int q=0;q<4;q++)rect(X+q*4,Y-5,3,2,(f+q)&1?RGB(255,110,30):RGB(200,50,20));rect(X,Y-9,TS,2,RGB(170,90,50));break;
    case 6: rect(X,Y-16,TS,15,RGB(60,140,200));rect(X,Y-16,TS,2,RGB(190,230,250));{int q=(T/4+i*9)%22-4;if(q>=0&&q<12){rect(X+q,Y-9,5,3,RGB(255,160,60));rect(X+q-1,Y-10,1,5,RGB(255,160,60));}}break;
    case 7: for(int q=0;q<4;q++)for(int k=0;k<2;k++){rect(X+1+q*4,Y-6+k*4,3,3,RGB(226,166,60));rect(X+2+q*4,Y-6+k*4,1,1,C_GRN);}break;
    case 8: rect(X,Y-8,TS,8,RGB(60,60,70));if(i%2){oval(X+8,Y-5,5,2,RGB(130,70,40));if(f&2)rect(X+8,Y-12,1,4,C_WHITE);}else{rect(X+4,Y-10,8,5,C_RED);rect(X+6,Y-14,1,4,C_YEL);rect(X+9,Y-14,1,4,C_YEL);}break;
    case 9: rect(X,Y-7,TS,9,RGB(40,44,54));for(int q=0;q<2;q++){int a=(T/3+q*8)%16;rect(X+a,Y-3,1,2,C_DIM);}if(i%2){int a=(T/3)%16;oval(X+a,Y-5,4,2,C_WHITE);rect(X+a-2,Y-7,4,2,RGB(255,130,80));}break;
    case 10: rect(X+2,Y-9,12,5,RGB(150,50,44));rect(X+4,Y-8,8,1,RGB(230,170,160));if(i%3==0)rect(X+6,Y-16,2,7,C_WHITE);break;
    default: oval(X+8,Y-6,7,3,RGB(240,190,50));rect(X+3,Y-11,10,5,RGB(240,190,50));rect(X+7,Y-13,2,2,C_RED);break; }
}
// yemek sahnesindeki ve harita ekranindaki dekor, 96x84
void resto_dekor(int l,int x,int y){
    l%=NMEK; const u32 G=RGB(150,152,164),K_=RGB(60,60,72); int f=T/8;
    switch(l){
    case 0: case 5: { int ko=l==5; rect(x+8,y+70,80,12,G);rect(x+46,y+4,4,68,K_);rect(x+24,y+2,48,5,G); for(int i=0;i<12;i++){int w2=ko?15:12+(11-i)*3/2;rect(x+48-w2,y+10+i*5,w2*2,5,(i+f/3)&1?RGB(156,86,46):RGB(184,112,62));if(ko)rect(x+48-w2+(i*7+T/6)%20,y+11+i*5,8,2,RGB(226,170,110));} rect(x+78,y+10,8,58,(f&1)?RGB(255,130,40):RGB(240,90,30));rect(x+80,y+14,3,50,RGB(255,210,90)); } break;
    case 1: for(int i=0;i<2;i++){int a=x+24+i*46;rect(a-20,y+40,40,34,K_);rect(a-20,y+40,8,34,G);oval(a,y+40,20,6,G);oval(a,y+40,16,4,i?RGB(206,80,44):RGB(230,160,60));for(int q=0;q<3;q++)rect(a-8+q*8,y+14+(f+q*4)%14,3,9,RGB(226,226,232));}rect(x,y+74,96,8,RGB(120,80,50));thick(x+70,y+38,x+82,y+12,3,G);break;
    case 2: rect(x+4,y+10,88,72,RGB(150,84,58));for(int j=0;j<7;j++)for(int i=0;i<6;i++)rect(x+5+i*15+(j&1)*6,y+11+j*10,13,8,RGB(176,104,72));disc(x+48,y+56,26,C_INK);rect(x+20,y+58,56,24,C_INK);for(int i=0;i<6;i++){int h=10+(f*5+i*7)%16;rect(x+26+i*8,y+80-h,7,h,i&1?RGB(255,170,40):RGB(255,100,30));}thick(x+96,y+78,x+60,y+70,3,RGB(200,150,90));break;
    case 3: rect(x+34,y+34,28,38,RGB(200,60,50));rect(x+38,y+38,5,30,RGB(240,130,110));oval(x+48,y+34,15,4,G);rect(x+42,y+18,12,13,RGB(230,230,236));rect(x+54,y+21,6,3,RGB(230,230,236));rect(x+60,y+56,10,4,G);rect(x+28,y+72,40,8,K_);for(int q=0;q<3;q++)rect(x+40+q*8,y+(f*2+q*5)%14,2,7,C_WHITE);rect(x+2,y+60,20,20,C_WHITE);rect(x+5,y+63,14,14,RGB(180,70,30));rect(x+76,y+66,18,5,RGB(206,130,56));rect(x+80,y+60,10,5,RGB(206,130,56));break;
    case 4: rect(x+2,y+50,92,30,RGB(120,70,50));rect(x+6,y+46,84,8,C_INK);for(int i=0;i<14;i++)rect(x+8+i*6,y+48,5,4,(f+i*3)%4<2?RGB(255,120,30):RGB(190,50,20));for(int i=0;i<4;i++){thick(x+12+i*20,y+40,x+28+i*20,y+44,4,RGB(160,76,44));}rect(x+14,y+4,68,10,RGB(170,110,60));rect(x+26,y-2,44,8,RGB(190,126,70));for(int q=0;q<5;q++)rect_a(x+10+q*18,y+18+(f+q*3)%16,8,6,C_WHITE,90);break;
    case 6: rect(x,y+8,96,66,K_);rect(x+3,y+11,90,60,RGB(50,120,190));rect(x+3,y+11,90,4,RGB(180,226,250));rect(x+3,y+64,90,7,RGB(220,196,140));for(int i=0;i<4;i++){int a=(T/(2+i)+i*31)%104-8,b=y+22+i*10;if(a>3&&a<80){rect(x+a,b,10,5,i&1?RGB(255,150,50):RGB(190,206,220));rect(x+a-3,b-1,3,7,i&1?RGB(255,150,50):RGB(190,206,220));rect(x+a+8,b+1,1,1,C_INK);}}for(int i=0;i<4;i++)rect(x+78,y+60-(T/2+i*13)%46,2,2,C_WHITE);rect(x,y+74,96,8,RGB(90,60,44));break;
    case 7: for(int j=0;j<3;j++){rect(x+2,y+22+j*22,92,4,G);for(int i=0;i<8;i++){int a=x+5+i*11,b=y+14+j*22;if(j==0){rect(a,b,9,8,RGB(226,166,60));rect(a+3,b-1,3,2,C_GRN);}else if(j==1){disc(a+4,b+3,4,i&1?RGB(240,130,160):RGB(250,240,220));rect(a+2,b+5,5,3,RGB(206,150,80));}else{rect(a,b+2,9,6,RGB(232,140,44));rect(a,b+1,9,2,RGB(250,190,90));}}}rect(x+2,y+4,2,76,G);rect(x+92,y+4,2,76,G);rect(x,y,96,5,RGB(226,110,150));break;
    case 8: rect(x+6,y+4,84,46,C_INK);rect(x+9,y+7,78,40,T/30&1?RGB(190,40,40):RGB(160,30,34));rect(x+26,y+12,44,9,RGB(236,170,80));rect(x+30,y+10,36,3,RGB(236,170,80));rect(x+24,y+21,48,4,RGB(90,200,80));rect(x+26,y+25,44,7,RGB(120,64,36));rect(x+26,y+32,44,3,C_YEL);rect(x+26,y+35,44,6,RGB(226,160,74));rect(x+46,y+50,4,20,G);rect(x+10,y+70,76,10,RGB(220,220,226));for(int i=0;i<5;i++)rect(x+14+i*15,y+60,10,10,i&1?C_RED:C_WHITE);break;
    case 9: rect(x,y+58,96,20,RGB(40,44,54));rect(x,y+58,96,3,G);for(int i=0;i<4;i++){int a=(T/2+i*26)%104-6;if(a>=0&&a<84){oval(x+a+6,y+58,9,3,C_WHITE);rect(x+a+1,y+52,10,4,C_WHITE);rect(x+a+1,y+50,10,3,i&1?RGB(255,130,80):RGB(220,60,70));rect(x+a+5,y+50,2,6,RGB(30,50,40));}}for(int i=0;i<3;i++){int a=x+18+i*30;rect(a,y,1,8,C_INK);oval(a,y+18,10,11,RGB(226,50,44));rect(a-6,y+6,12,3,C_INK);rect(a-6,y+28,12,3,C_INK);rect(a-1,y+14,3,8,C_YEL);}break;
    case 10: rect(x+4,y+2,88,78,RGB(40,30,40));rect(x+7,y+5,82,72,RGB(70,90,110));for(int i=0;i<3;i++){int a=x+22+i*26;rect(a,y+5,1,8,G);disc(a,y+30,11,RGB(150,46,44));rect(a-9,y+28,18,22,RGB(150,46,44));rect(a-5,y+24,4,24,RGB(236,190,180));rect(a-1,y+50,4,12,C_WHITE);}rect(x+7,y+66,82,11,RGB(90,60,44));break;
    default: rect(x+46,y,4,10,C_YEL);for(int i=-2;i<=2;i++){thick(x+48,y+12,x+48+i*18,y+26-abs(i)*2,2,C_YEL);rect(x+46+i*18,y+16-abs(i)*2,4,9,C_WHITE);rect(x+47+i*18,y+12-abs(i)*2+((f+i)&1),2,4,RGB(255,190,60));}oval(x+48,y+70,42,8,RGB(200,150,40));oval(x+48,y+67,40,7,C_YEL);rect(x+24,y+46,48,20,RGB(170,90,44));rect(x+28,y+42,40,6,RGB(200,120,60));rect(x+66,y+38,6,12,C_WHITE);for(int i=0;i<4;i++)disc(x+18+i*20,y+66,4,i&1?RGB(90,180,70):C_RED);break; }
}
static void eat_draw(void){
    char b[96]; const u32 du=TM[lvl].duvar,ko=mix(du,C_INK,110);
    grad(17,150,ko,du);
    for(int i=0;i<W;i+=40)rect(i,17,2,120,mix(ko,du,70));
    rect(0,112,W,6,mix(du,C_INK,150));
    for(int i=0;i<2;i++){ int X=62+i*390; rect(X-24,66,48,34,RGB(226,186,96));rect(X-21,69,42,28,i?RGB(80,150,190):RGB(96,140,90)); oval(X,92,18,6,i?RGB(60,110,150):RGB(70,104,64)); disc(X+9,76,4,C_YEL); }
    for(int i=0;i<4;i++){int X=20+i*146;line(X,17,X,26,C_INK);disc(X,29,5,RGB(255,226,140));}
    for(int yy=118;yy<H;yy+=14)rect(0,yy,W,14,(yy/14)&1?mix(TM[lvl].yer,C_INK,60):mix(TM[lvl].yer,C_INK,80));
    resto_dekor(lvl,222,62); neon(270,40,RNAME[lvl],1);
    if(bolum>=NMEK)rect_a(0,17,W,170,RGB(20,16,60),90);
    // garson: gezerken arkada, bakarken masaya donuk
    int wx=look==0?((T*2)%620)-70:392;
    if(look==0)person(wx,166,3,1,P_CARRY,T,garson());
    else { person(wx,176,4,-1,look==2?P_STAND:P_WALK,T,garson());
        if(look==1){text_c(wx,36,"!",C_YEL,3);}
        else { for(int i=0;i<16;i++)rect_a(wx-24-i*14,72+i*2,14,30+i*4,C_RED,46); text_c(wx,36,"BAKIYOR!",C_RED,1);} }
    int eating=(in.held&B_X)&&!choke&&!eaten[dcur];
    person(150+(choke?((T/2&1)*2-1):0),196,4,1,eating?P_EAT:P_SIT,T,genc());
    if(choke)text_c(150,62,"ÖHÖ ÖHÖ!",C_YEL,1);
    // masa
    rect(0,186,W,6,RGB(250,246,236));
    for(int i=0;i<W;i+=16)for(int j=0;j<3;j++)rect(i,192+j*16,16,16,((i/16+j)&1)?TM[lvl].ortu:RGB(240,232,222));
    rect_a(0,240,W,32,C_INK,190);
    for(int i=0;i<5;i++){ int k=i,n=NB(i); int X=54+i*82,on=i==dcur&&!eaten[i]; if(on){ rect_a(X-40,192,80,46,C_INK,90);frame(X-40,192,80,46,C_KICK);text_c(X,183-(T/10&1),"V",C_KICK,1); }
        dish(X,212,on?3:2,MENU[lvl][k].re,eaten[i]?0:n-bit[i],n); text_c(X,229,MENU[lvl][k].n,on?C_YEL:eaten[i]?C_DIM:C_WHITE,1); }
    snprintf(b,sizeof b,"HESAP: %d TL",resto_bill);
    { char h[24]; int hd=resto_hedef(bolum),tam=resto_bill>=hd,w2=text_w(b,2); snprintf(h,sizeof h,"/ %d",hd); rect_a(6,22,w2+18+text_w(h,1),22,C_INK,180);text(12,26,b,tam?C_KICK:C_YEL,2);text(16+w2,32,h,tam?C_KICK:C_DIM,1); resto_ozel(bolum,b,sizeof b); rect_a(6,46,text_w(b,1)+20,12,C_INK,150);yildiz(8,47,(resto_yildiz()&4)&&OZEL[bolum][0]!=Y_GIZLI&&OZEL[bolum][0]!=Y_HIZ);text(20,49,b,C_WHITE,1); }
    meter(6,248,70,"ŞÜPHE",susp,C_RED);meter(126,248,70,"BOĞAZ",throat,C_YEL);
    { int t=EATSEC-tmr/60; snprintf(b,sizeof b,"HESAP GELİYOR: %d",t);text_r(W-6,248,b,t<10?C_RED:C_WHITE,1); }
    if(!eaten[dcur]){ int k=dcur; snprintf(b,sizeof b,"%s: %d TL",MENU[lvl][k].n,fiyat(k)); rect_a(236,150,150,27,C_INK,200);text(242,154,b,C_YEL,1);text(242,166,PWN[MENU[lvl][k].pw],C_KICK,1); }
    if(son>1){ snprintf(b,sizeof b,"SON ANDA x%d",son);text(12,64,b,C_KICK,1); }
    text(6,261,"{X} BASILI TUT: YE   SAĞ/SOL: YEMEK SEÇ",C_WHITE,1); if(left_dishes()<5)text_r(W-6,261,"{O} KALK VE KAÇ",C_KICK,1); else text_r(W-6,261,"ÖNCE BİR TABAK BİTİR",C_DIM,1);
    if(sayt>0)text_c(392,48,say,C_DIM,1);
    fx_draw();
}
static void tri(int x0,int y0,int x1,int y1,int x2,int y2,u32 c){       // noktali ucgen
#define MN(a,b) ((a)<(b)?(a):(b))
#define MX(a,b) ((a)>(b)?(a):(b))
    int ax=MX(0,MN(x0,MN(x1,x2))),bx=MN(W-1,MX(x0,MX(x1,x2))),ay=MX(OY,MN(y0,MN(y1,y2))),by=MN(H-1,MX(y0,MX(y1,y2)));
    for(int j=ay;j<=by;j++)for(int i=ax+((ax+j)&1);i<=bx;i+=2){
        int a=(x1-x0)*(j-y0)-(y1-y0)*(i-x0),b=(x2-x1)*(j-y1)-(y2-y1)*(i-x1),d=(x0-x2)*(j-y2)-(y0-y2)*(i-x2);
        if((a>=0&&b>=0&&d>=0)||(a<=0&&b<=0&&d<=0))fb[j*W+i]=c; }
}
static void cone(const Waiter*g){
    int px0=0,py0=0; u32 c=g->st==CHASE?C_RED:g->det>.05f?RGB(255,150,50):RGB(255,236,140);
    for(int i=0;i<=14;i++){ float a=g->ang-.62f+1.24f*i/14,ca=cosf(a),sa=sinf(a),r=0;
        while(r<SIGHT&&!solidp(g->x+ca*(r+3),g->y+sa*(r+3)))r+=3;
        int X=(int)(g->x+ca*r),Y=(int)(g->y+sa*r)+OY;
        if(i)tri((int)g->x,(int)g->y+OY,px0,py0,X,Y,c);
        px0=X;py0=Y; }
}
static void tile(int i,int j){
    int X=i*TS,Y=j*TS+OY; char c=cell(i,j);
    const u32 wl=TM[lvl].duvar;
    switch(c){
    case '#': rect(X,Y-6,TS,TS+6,mix(wl,C_INK,90));rect(X,Y-6,TS,10,wl);rect(X,Y-6,TS,1,mix(wl,C_WHITE,90));break;
    case 'T': rect(X,Y-3,TS,TS-1,RGB(112,68,42));rect(X,Y-5,TS,12,lvl>8?C_WHITE:(i+j)&1?TM[lvl].ortu:RGB(238,226,212));
        oval(X+8,Y+1,6,3,RGB(208,208,218));oval(X+8,Y,4,2,(i*j)&1?RGB(160,80,44):RGB(226,160,60));rect(X+6,Y-1,2,1,C_GRN);break;
    case 'c': rect(X+3,Y+2,10,11,RGB(104,62,40));person(X+8,Y+17,1,cell(i+1,j)=='T'?1:-1,((T/90+i*3+j)%4)==0?P_EAT:P_SIT,T+i*37+j*11,guest(i*5+j*3));break;
    case 'P': rect(X+4,Y+6,8,9,RGB(170,86,50));rect(X+3,Y+5,10,3,RGB(200,106,62));disc(X+8,Y-1,6,RGB(38,110,60));disc(X+5,Y-4,4,RGB(60,150,76));disc(X+11,Y-3,4,RGB(50,132,68));break;
    case 'K': tezgah(X,Y,i);break;
    default:break; }
}
static void escape_draw(void){
    char b[64];
    const u32 f1=TM[lvl].yer,f2=mix(f1,C_INK,18);
    for(int j=0;j<MH;j++)for(int i=0;i<MW;i++){ rect(i*TS,j*TS+OY,TS,TS,(i+j)&1?f1:f2);
        if(cell(i,j)=='D'){ rect(i*TS,j*TS+OY,TS,TS,!anvar?RGB(150,50,50):(T/16&1)?C_KICK:RGB(60,180,40)); } }
    for(int i=0;i<14;i++)if(isl[i].x){ int X=isl[i].x*TS,Y=isl[i].y*TS+OY; rect(X+1,Y+1,14,14,mix(f1,RGB(90,170,230),130));rect(X+3+(T/20+i)%7,Y+4,4,1,C_WHITE);rect(X+8,Y+10,3,1,C_WHITE); }
    for(int i=0;i<8;i++)if(oil[i].n){int X=(int)oil[i].x,Y=(int)oil[i].y+OY;oval(X,Y,9,5,RGB(206,164,40));oval(X-2,Y-1,5,2,RGB(250,222,120));}
    for(int i=0;i<NWA;i++)if(w[i].on&&!w[i].stun)cone(w+i);
    for(int i=0;i<2;i++)if(kam[i].on&&!kam[i].stun)cone(kam+i);
    if(ring.t>0){ int r=(20-ring.t)*3+4; for(int i=0;i<40;i++){float a=i*.157f;px((int)(ring.x+cosf(a)*r),(int)(ring.y+sinf(a)*r)+OY,C_WHITE);px((int)(ring.x+cosf(a)*r)+1,(int)(ring.y+sinf(a)*r)+OY,C_WHITE);} }
    for(int j=0;j<MH;j++){
        for(int i=0;i<MW;i++)tile(i,j);
        for(int i=0;i<6;i++)if(loot[i].on&&loot[i].y==j){ int X=loot[i].x*TS+8,Y=j*TS+OY+8-((T/10+i)&1); oval(X,Y+4,7,2,RGB(120,96,70));dish(X,Y,1,loot[i].k,1,1); }
        for(int i=0;i<NWA;i++)if(w[i].on&&(int)w[i].y/TS==j){ Waiter*g=w+i; int X=(int)g->x,Y=(int)g->y+OY+6;
            if(g->stun>0){ person(X,Y,1,1,P_FALL,T,i==NW?BOSS:garson()); for(int q=0;q<3;q++){float a=T*.12f+q*2.1f;disc(X+22+(int)(cosf(a)*8),Y-14+(int)(sinf(a)*3),1,C_YEL);} continue; } int still=g->wait>0||(g->st==CHECK&&g->lost);
            person(X,Y,1,cosf(g->ang)>=0?1:-1,still?P_STAND:g->carry&&g->st==PATROL?P_CARRY:P_WALK,g->st==CHASE?T*2:T,i==NW?BOSS:garson());
            if(g->st==CHASE)text_c(X,Y-43,"!",C_RED,2); else if(g->st==CHECK)text_c(X,Y-43,"?",C_YEL,1);
            else if(g->det>.05f){rect(X-8,Y-38,16,4,C_INK);rect(X-7,Y-37,(int)(14*g->det),2,RGB(255,150,50));} }
        if((int)y/TS==j&&!(end&&!resto_caught&&end<70))person((int)x,(int)y+OY+6,1,dir,resto_caught?P_FALL:moving?P_WALK:P_STAND,running?T*2:T,genc());
        if((int)y/TS==j&&!end){ int ax=(int)x,ay=(int)y+OY-34+(T/12&1); for(int q=0;q<4;q++){rect(ax-4+q,ay+q,9-2*q,1,C_KICK);} }
    }
    if(!anvar){ int X=anx*TS+8,Y=any_*TS+OY+4-(T/12&1); disc(X-3,Y,4,C_INK);disc(X-3,Y,3,C_YEL);disc(X-3,Y,1,C_INK);rect(X,Y-1,8,2,C_YEL);rect(X+5,Y+1,2,2,C_YEL); if(T/20&1)text_c(X,Y-14,"V",C_YEL,1); }
    for(int i=0;i<2;i++)if(kedi[i].on){ int X=(int)kedi[i].x,Y=(int)kedi[i].y+OY+4,g=cosf(kedi[i].ang)>=0?1:-1; u32 c=i?RGB(230,140,60):RGB(90,90,104); rect(X-6,Y-6,11,5,c);rect(X+(g>0?3:-8),Y-10,6,6,c);rect(X+(g>0?3:-8),Y-12,2,2,c);rect(X+(g>0?7:-4),Y-12,2,2,c);rect(X-5,Y-1,2,3,c);rect(X+2,Y-1,2,3,c);rect(X+(g>0?-8:6),Y-10,2,6,c);rect(X+(g>0?7:-7),Y-8,1,1,C_KICK); }
    for(int i=0;i<2;i++)if(kam[i].on){ int X=(int)kam[i].x,Y=(int)kam[i].y+OY-10; rect(X-7,Y-4,14,9,C_INK);rect(X-6,Y-3,12,7,kam[i].stun?RGB(70,70,80):RGB(200,204,214));disc(X+(int)(cosf(kam[i].ang)*3),Y+2,2,C_INK); if(!kam[i].stun&&(T/12&1))rect(X+3,Y-2,2,2,C_RED); if(kam[i].stun&&(T/5&3)==0)burst(X,Y,1,C_YEL); }
    for(int i=0;i<5;i++)if(dum[i].r>0)for(int k=0;k<4;k++){ float a=k*1.57f+T*.006f+i; int R=(int)(dum[i].r*.62f),X=(int)(dum[i].x+cosf(a)*R*.55f),Y=(int)(dum[i].y+sinf(a)*R*.4f)+OY; for(int q=-R;q<=R;q+=2){ int w2=(int)sqrtf((float)(R*R-q*q)); if(Y+q>=OY&&Y+q<H)rect_a(X-w2,Y+q,2*w2,2,RGB(206,206,216),62); } }
    if(kural&Z_KARANLIK)for(int Y=OY-6;Y<H;Y+=2){ float q=(float)(Y-OY)-y; int w2=q*q<84*84?(int)sqrtf(84*84-q*q):0,a=(int)x-w2,b2=(int)x+w2; if(a>W)a=W; if(a>0)rect_a(0,Y,a,2,RGB(10,8,26),150); if(b2<0)b2=0; if(b2<W)rect_a(b2,Y,W-b2,2,RGB(10,8,26),150); }
    if(spoon.t>0&&spoon.bone){int X=(int)spoon.x,Y=(int)spoon.y+OY-8;rect(X-5,Y,10,3,C_WHITE);disc(X-5,Y-1,2,C_WHITE);disc(X-5,Y+3,2,C_WHITE);disc(X+5,Y-1,2,C_WHITE);disc(X+5,Y+3,2,C_WHITE);}
    else if(spoon.t>0){int X=(int)spoon.x,Y=(int)spoon.y+OY-8;rect(X-3,Y,6,2,C_WHITE);rect(X+2,Y-1,3,4,C_WHITE);}
    { int di=0,dj=0;  for(int j=0;j<MH;j++)for(int i=0;i<MW;i++)if(cell(i,j)=='D'){di=i;dj=j;} int u=T/14&1; if(door>0){int Y=dj==0?OY+34:OY+dj*TS-28;rect(di*TS-22,Y,44,7,C_INK);rect(di*TS-21,Y+1,42*(door>DOORT?DOORT:door)/DOORT,5,C_KICK);} if(dj==0)text_c(di*TS,OY+20+u,"ÇIKIŞ",C_KICK,1); else text_c(di*TS,OY+dj*TS-12-u,"ÇIKIŞ",C_KICK,1); }
    rect(0,17,W,15,RGB(30,26,46));
    snprintf(b,sizeof b,"HESAP %d TL",resto_bill);text(6,21,b,C_YEL,1);
    meter(118,21,64,"NEFES",breath,breath>30?C_GRN:C_RED);
    snprintf(b,sizeof b,bones?"{S} KEMİK:%d":"{S} KAŞIK:%d",bones?bones:spoons);text(230,21,b,C_WHITE,1);
    snprintf(b,sizeof b,"{T} YAĞ:%d",oils);text(312,21,b,oils?C_YEL:C_DIM,1); if(lives)text(372,21,lives>1?"+2 CAN":"+1 CAN",C_KICK,1);
    text_r(W-6,21,"{O} KOŞ",C_WHITE,1);
    { int alt=x<200&&y<120; for(int j=0;j<5;j++)for(int i=0;i<12;i++)if(cell(i,j)=='D')alt=1;      // kutu kapiyi ve oyuncuyu kapatmasin
      task_draw(alt&&x<W/2?W-158:4,alt?H-27:36); }
    fx_draw();
    { int md=running?FC_RUN:FC_CALM,ort=0; float bx=W-CAM_W-14,by=CAM_H+16; if(breath<20)md=FC_TIRED;
      if(x>bx&&y<by)ort=1;
      for(int i=0;i<NWA;i++)if(w[i].on){ if(w[i].st==CHASE&&!w[i].stun)md=FC_PANIC; else if(w[i].det>.35f&&md!=FC_PANIC)md=FC_PANIC; if(w[i].x>bx&&w[i].y<by)ort=1; }
      facecam(35,md,ort?110:255); }                              // altinda biri varsa saydamlasir
    if(sayt>0){ int n=text_w(say,2); rect_a(240-n/2-8,126,n+16,26,C_INK,205);text_c(240,133,say,resto_caught?C_RED:C_YEL,2); }
}
void resto_draw(void){ if(phase)escape_draw(); else eat_draw(); live_bar(); }
