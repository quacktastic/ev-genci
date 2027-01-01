// Karakter yapma ve KLIK ekranlarindan klip: tuslar sirayla basilir
#include "src/game.c"
#include "kayit.h"
static void kos(int kare_,const int(*p)[2],int n,const char*ad){
    kbas(); for(int f=0;f<kare_;f++){ Input i; memset(&i,0,sizeof i); for(int k=0;k<n;k++)if(f>=p[k][0]&&f<p[k][0]+3){i.held=p[k][1];if(f==p[k][0])i.pressed=p[k][1];} game_update(&i); kare(game_draw); ktet(0,ad,kare_-12,1,f==kare_-6); } kc_[0].ad[0]=0;kc_[0].st=0; }
int main(int c,char**v){ kdir_=c>1?v[1]:"."; game_init(); sv.bestdist=3000;sv.escapes=12;sv.unlocked=NLEV-1;sv.yildiz[NMEK-1]=1; fade=0;
    static const int A[][2]={{24,B_DOWN},{34,B_RIGHT},{46,B_RIGHT},{58,B_DOWN},{68,B_RIGHT},{80,B_RIGHT},{92,B_RIGHT},{104,B_RIGHT},{116,B_DOWN},{124,B_LEFT},{134,B_LEFT},{146,B_DOWN},{154,B_RIGHT},{166,B_RIGHT},{178,B_DOWN},{184,B_DOWN},{192,B_RIGHT},{202,B_RIGHT},{212,B_DOWN},{220,B_RIGHT},{230,B_RIGHT},{240,B_RIGHT},{250,B_DOWN},{262,B_X},{274,B_X},{286,B_X},{298,B_X},{310,B_X},{322,B_X},{334,B_X},{346,B_X},{358,B_X}};
    duzen_ac();go(DUZEN);fade=0; kos(380,A,(int)(sizeof A/sizeof*A),"g_duzen");
    klik_birak();tipyap(0); sv.takipci=sv.abone=0; static const int TK[]={310,870,1420,2600,3900,6400,8100,11800,15200,21700}; memset(sv.yy,0,sizeof sv.yy);
    for(int i=0;i<10;i++){ int k=9-i; sv.yy[i]=(Yayin){(k*3)%5,1200+k*2310,90+TK[k]/9,TK[k]-(k?TK[k-1]:0),60+k*210,95+k*23,TK[k]}; }
    sv.yn=10;sv.takipci=21700;sv.abone=412;sv.kazanc=38250;sv.tepe=2501;sv.izlenme=184000;sv.sure=7260;sv.yayin=34;sv.modlar=31;sv.para=21400;sv.bas[0]=0x00CFE7EFu;sv.bas[1]=0;for(int i=0;i<9;i++)sv.yildiz[i]=i<4?7:i<7?3:1;sv.unlocked=9;sv.enseri=6;sv.st[S_TABAK]=61;sv.st[S_VUR]=24;sv.st[S_GIZLI]=4;sv.st[S_METRE]=17300;sv.st[S_MAKAS]=143;sv.st[S_SIMIT]=390;sv.st[S_TROL]=620;sv.st[S_PATRON]=11;sv.st[S_HAHA]=17;sv.isi=0;sv.bn=0;sv.okunmadi=0;
    static const int T_[][3]={{5,3,48200},{0,4,37},{2,2,20},{0,9,12},{3,12,250},{9,15,2},{1,6,1},{0,11,52},{8,7,640},{6,3,1},{3,0,100},{0,14,9},{1,10,1},{5,4,12700}}; for(int i=13;i>=0;i--){ memmove(sv.bl+1,sv.bl,sizeof sv.bl-sizeof*sv.bl);sv.bl[0]=(Bil){T_[i][0],T_[i][1],T_[i][2]};sv.bn++; }
    static const int K[][2]={{110,B_RIGHT},{185,B_RIGHT},{225,B_DOWN},{240,B_DOWN},{300,B_RIGHT}}; klik_ac();go(KLIK);fade=0; kos(390,K,5,"g_klik");
    for(int i=0;i<12;i++)sv.enbill[i]=i<9?900+i*i*70:0; sv.totalbill=41870;sv.seri=4; lv=0;go(PICK);fade=0; static const int H_[][2]={{30,B_DOWN},{52,B_DOWN},{74,B_DOWN},{96,B_DOWN},{118,B_DOWN},{140,B_DOWN},{162,B_DOWN},{184,B_DOWN},{206,B_DOWN},{228,B_DOWN},{250,B_DOWN},{272,B_RIGHT}}; kos(330,H_,12,"g_harita");
    sv.ekip[E_KAM]=1;sv.ekip[E_ISIK]=1;sv.fit=sv.aks=sv.renk=0;sv.kiy=sv.aksv=0; sv.okunmadi=0;klik_ac();klik_update(-1,0);go(KLIK);fade=0;
    static const int M_[][2]={{34,B_X},{62,B_DOWN},{76,B_X},{104,B_DOWN},{116,B_DOWN},{130,B_X},{156,B_DOWN},{162,B_DOWN},{168,B_DOWN},{174,B_DOWN},{180,B_DOWN},{186,B_DOWN},{192,B_DOWN},{198,B_DOWN},{204,B_DOWN},{210,B_DOWN},{216,B_DOWN},{230,B_X},{262,B_DOWN},{276,B_X},{300,B_DOWN},{314,B_X},{344,B_DOWN},{350,B_DOWN},{356,B_DOWN},{362,B_DOWN},{368,B_DOWN},{374,B_DOWN},{380,B_DOWN},{386,B_DOWN},{392,B_DOWN},{410,B_X}}; kos(450,M_,32,"g_mag");
    klik_update(-1,0); static const int R_[][2]={{40,B_DOWN},{70,B_DOWN},{100,B_DOWN},{130,B_DOWN},{160,B_DOWN},{190,B_DOWN}}; kos(230,R_,6,"g_bas"); return 0; }
