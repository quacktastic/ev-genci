// ONEGLE modunu oynayan botlar: onegle_bot KLASOR
#include "../src/onegle.c"
#include <stdlib.h>
static const char*od;
static void osshot(const char*n){ char p[512];snprintf(p,sizeof p,"%s/%s.ppm",od,n);FILE*f=fopen(p,"wb");if(!f)return;fprintf(f,"P6 %d %d 255\n",W,H);for(int i=0;i<W*H;i++){unsigned char c[3]={fb[i]&255,fb[i]>>8&255,fb[i]>>16&255};fwrite(c,1,3,f);}fclose(f); }
static int cmp(const void*a,const void*b){ return *(const int*)a-*(const int*)b; }
static int uz(const char*s,int w,int max){ if(text_w(s,w)>max){printf("UZUN (%d>%d): %s\n",text_w(s,w),max,s);return 1;} return 0; }
int main(int c,char**v){ od=c>1?v[1]:".";if(getenv("ZOR"))sv.zor=atoi(getenv("ZOR")); static int cek[40]; int bad=0; static int gel[4][M_N],kaz[4][M_N];
    for(int i=0;i<NLIE;i++){bad|=uz(YALAN[i],1,206);for(int s=0;s<NSORU;s++)bad|=uz(SORU[s].c[i],1,206);} for(int s=0;s<NSORU;s++)bad|=uz(SORU[s].q,2,470);
    for(int i=0;i<NDUA;i++)bad|=uz(DUA[i].c,1,206)|uz(DUA[i].s,2,470); for(int i=0;i<4;i++)bad|=uz(TANIDI[i],2,470); for(int i=0;i<6;i++)bad|=uz(KANDIR[i],2,290); for(int i=0;i<M_N;i++)bad|=uz(EMIR[i],3,476)|uz(IPUCU[i],1,470); for(int i=0;i<U_N;i++)bad|=uz(UCB[i].sel[0],1,222)|uz(UCB[i].num[0],1,222)|uz(UCB[i].num[1],1,222); bad|=uz("ABİ YİNE BEN! SEN NE İŞ YAPIYORDUN?",2,470);
    static const struct{const char*ad;int oku,bil,tep,kan;}K[]={{"usta",110,97,14,1},{"orta",170,88,22,8},{"yavas",230,77,32,18},{"acemi",280,64,42,30}};   // okuma (kare), dogru bilme %, tepki (kare), kanma %
    for(int k=0;k<4;k++){ int sn[60],pu[60],ki=0,ha=0; for(int r=0;r<60;r++){ onegle_start(); int pv=0,f,kar=0,bil=1,gec=0,es=0,pst=-1,pad=-1,kand=0,bt=0,ph=0;
        for(f=0;f<60*900;f++){ T++; int h=0,yeni=mst!=pst; if(yeni&&mst==S_BAGLAN){gec=mtip==M_GEC?K[k].tep*3+rr(0,60):9999; if(mtip!=M_GEC&&(int)(rnd()%100)<K[k].kan/4)gec=60;} if(yeni&&mst==S_OYUN)gel[k][mtip]++; if(yeni&&mst==S_SONUC&&mok)kaz[k][mtip]++;
            if(mst==S_OYUN&&(yeni||adim!=pad)){ kar=K[k].oku*(5+nsec)/9+rr(-25,45); bil=(int)(rnd()%100)<K[k].bil-(mtip==M_TEKRAR?14:mtip==M_DIL?8:0); kand=(int)(rnd()%100)<K[k].kan; bt=K[k].tep; }
            pst=mst;pad=adim;
            if(mst==S_BAGLAN&&mt==gec)h=B_DOWN;
            else if(mst==S_OYUN)switch(mtip){
                case M_YALAN:case M_TEKRAR:case M_DUA:case M_DIL: if(mt>=kar){int d=0;for(int i=0;i<nsec;i++)if((sec_[i]==dogru)==bil){d=i;break;}if(dogru<0)d=rr(0,nsec-1);h=MB[d];} break;
                case M_BAKIS: if(f%(K[k].tep/2)==0)ph=bp+bv*18>9?B_LEFT:bp+bv*18<-9?B_RIGHT:0; h=ph; break;
                case M_DAYI: if(dzf&&mt>20&&mt%(K[k].tep+4)==0)h=MB[(int)(rnd()%1000)<900+K[k].bil?dz[dzi]:rr(0,3)]; break;
                case M_BURUN:case M_SS: if(elk){ if(es<1000)es++; if(es==bt+rr(-3,8)||es==bt+9){ if(elk==1||(int)(rnd()%100)<K[k].kan)h=B_X; es=1000; } } else es=0; break;
                case M_HEYKEL: if(kand&&mt==120)h=B_X; break;
                case M_GULME: { static int gz; if(gfz==2)gz++;else gz=0; h=(gfz==2?gz>K[k].tep*2/3+rr(-3,8)||(pv&B_X):(pv&B_X)&&rnd()%(K[k].tep)!=0)?B_X:0; if(gfz==1&&!(pv&B_X)&&(int)(rnd()%1000)<K[k].kan)h=B_X; break; }
                case M_BALON: if(f%(K[k].tep+4)==0){ int b=-1;for(int i=0;i<12;i++)if(bal[i].on&&bal[i].y<160&&(b<0||bal[i].y<bal[b].y))b=i; if(b>=0)h=MB[(int)(rnd()%100)<K[k].bil?bal[b].b:rr(0,3)]; } break; }
            Input q; memset(&q,0,sizeof q); q.held=h;q.pressed=h&~pv;pv=h;in=q; int z=onegle_update();
            if(k==1){
#define CEK(n,kos,ad) if(!cek[n]&&(kos)){cek[n]=1;onegle_draw();osshot(ad);}
                CEK(0,mst==S_ARA&&mt==20,"om_ara") CEK(1,mst==S_BAGLAN&&mt==40&&mtip==M_YALAN,"om_baglan") CEK(2,mst==S_OYUN&&mtip==M_YALAN&&adim==0&&mt==60,"om_yalan0") CEK(3,mst==S_OYUN&&mtip==M_YALAN&&adim==2&&mt==60,"om_yalan2") CEK(4,mst==S_OYUN&&mtip==M_TEKRAR&&mt==60,"om_tekrar")
                CEK(5,mst==S_OYUN&&mtip==M_BAKIS&&mt==150,"om_bakis") CEK(6,mst==S_OYUN&&mtip==M_DAYI&&!dzf&&mt==70,"om_dayi") CEK(7,mst==S_OYUN&&mtip==M_DAYI&&dzf&&dzi==1,"om_dayi2") CEK(8,mst==S_OYUN&&mtip==M_BURUN&&elk==1&&!yakh,"om_burun") CEK(9,mst==S_OYUN&&mtip==M_SS&&elk==1&&!yakh,"om_ss")
                CEK(10,mst==S_OYUN&&mtip==M_HEYKEL&&mt==100,"om_heykel") CEK(11,mst==S_OYUN&&mtip==M_DUA&&mt==60,"om_dua") CEK(12,mst==S_OYUN&&mtip==M_DIL&&mt==60,"om_dil") CEK(13,mst==S_OYUN&&mtip==M_BALON&&mt==190,"om_balon")
                CEK(14,mst==S_BAGLAN&&mtip==M_GEC&&my_.tur==0&&mt==60,"om_maske") CEK(15,mst==S_BAGLAN&&mtip==M_GEC&&my_.tur==2&&mt==40,"om_reklam") CEK(16,mst==S_SONUC&&mok&&mt==20&&mkombo>4,"om_iyi") CEK(17,mst==S_SONUC&&!mok&&mt==20,"om_kotu") CEK(18,mend==100,"om_son") CEK(19,mst==S_OYUN&&mtip==M_BURUN&&elk==2,"om_kafa") CEK(20,mst==S_OYUN&&mtip==M_GULME&&gfz==2&&(in.held&B_X)&&gsay==1,"om_gulme") CEK(21,mst==S_SONUC&&mtip==M_GULME&&!mok&&mt==30,"om_guldu") CEK(22,mst==S_OYUN&&mtip==M_YALAN&&(my_.acc&A_UCUBE)&&adim==1,"om_uyalan") }
            if(z)break; }
        sn[r]=f/60;pu[r]=om_score;ki+=om_kisi;ha+=om_hafiza; } qsort(sn,60,sizeof(int),cmp);qsort(pu,60,sizeof(int),cmp);
        printf("onegle %-6s bot: ortanca %3d sn (en az %d, en cok %d), ortanca %d puan, kisi %.1f, hatirlanan %.1f\n   kazanma%%:",K[k].ad,sn[30],sn[0],sn[59],pu[30],ki/60.,ha/60.);
        static const char*const N[]={"yalan","bakis","dayi","burun","ss","heykel","dua","dil","balon","gec","tekrar","gulme"}; for(int i=0;i<M_N;i++)if(i!=M_GEC)printf(" %s %d/%d",N[i],kaz[k][i],gel[k][i]); puts(""); }
    { onegle_start();mst=S_OYUN;mtip=M_GULME;mt=30;gyaz="";nadim=3; for(int u=0;u<U_N;u++)for(int p=0;p<2;p++){ my_.h=u*7919u*65537u+99u;my_.acc=A_UCUBE|u<<9;my_.mood=p?YM_GUL:YM_DUZ;my_.moodt=50;my_.soz=UCB[u].sel[0];my_.sozt=p?0:80;gfz=p?2:0;gyaz=UCB[u].num[1];T=600+u;onegle_draw();char n[32];snprintf(n,32,"uc_%d%d",u,p);osshot(n); } }
    onegle_start(); int f=0; memset(&in,0,sizeof in); while(!onegle_update()&&f<60*300){f++;T++;} printf("onegle dokunmadan: %d sn, %d puan\n",f/60,om_score); return bad; }
