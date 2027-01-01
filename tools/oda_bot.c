// Oda yayini modunu oynayan botlar: oda_bot KLASOR
static int BOB=2;
#include "../src/oda.c"
#include <stdlib.h>
static const char*od;
static void osshot(const char*n){ char p[512];snprintf(p,sizeof p,"%s/%s.ppm",od,n);FILE*f=fopen(p,"wb");if(!f)return;fprintf(f,"P6 %d %d 255\n",W,H);for(int i=0;i<W*H;i++){unsigned char c[3]={fb[i]&255,fb[i]>>8&255,fb[i]>>16&255};fwrite(c,1,3,f);}fclose(f); }
static int cmp(const void*a,const void*b){ return *(const int*)a-*(const int*)b; }
static float en_yakin(void){ float m=999; for(int i=0;i<14;i++)if(en[i].on&&!en[i].hop&&en[i].tip!=E_HAYRAN&&fabsf(en[i].x-OX)<m)m=fabsf(en[i].x-OX); return m; }      // BOB: 0 boburlenme yok, 1 dusuncesiz, 2 etraf bosken
int main(int c,char**v){ od=c>1?v[1]:".";if(getenv("BOB"))BOB=atoi(getenv("BOB")); if(getenv("ZOR"))sv.zor=atoi(getenv("ZOR")); static int cek[32]; int bad=0;
    for(int i=0;i<NL;i++)if(text_w(LAF[i].c,1)>470||text_w(LAF[i].s,1)>376){printf("UZUN %s\n",LAF[i].c);bad=1;}
    static const struct{const char*ad;int tep,yan,tus;}K[]={{"usta",9,2,13},{"orta",15,6,21},{"yavas",21,11,30},{"acemi",27,18,42}};     // tepki (kare), yanlis yapma %, patronda tus arasi
    for(int k=0;k<4;k++){ int sn[60],pu[60],ka=0,co=0,tr=0,nv=0,at=0; long is=0; for(int r=0;r<60;r++){ oda_start(); int pv=0,f,bek=0,gor[14]={0},pb=0,cb=0;
        for(f=0;f<60*900;f++){ T++; int h=0; if(bek>0)bek--;
            if(ost==O_DALGA&&!odur){ En*y=0; float yd=999; for(int i=0;i<14;i++){ En*e=en+i; if(!e->on||e->hop){gor[i]=0;continue;} float d=fabsf(e->x-OX); if(d<=omenzil()+6)gor[i]++; else gor[i]=0; if(gor[i]>K[k].tep*2/3&&d<yd&&(e->tip!=E_HAYRAN||(gor[i]==K[k].tep&&rnd()%100<(unsigned)K[k].yan))){yd=d;y=e;} }
                if(ohype>=100&&rnd()%(unsigned)(K[k].tep*6)==0)h=B_X; else if(obl>K[k].tep*3&&rnd()%100>(unsigned)K[k].yan){h=B_DOWN;} else if(obohak&&obohak<80-K[k].tep/2&&((BOB==1&&yd>900&&rnd()%12==0)||(BOB==2&&en_yakin()>omenzil()+34-K[k].yan&&rnd()%3==0))){h=B_T;} else if(okid==1&&++cb>K[k].tep*(k==3?9:5)){h=B_UP;cb=0;} else if(y&&!bek){ int s=y->yan; if(rnd()%100<(unsigned)K[k].yan)s=-s; h=s<0?B_LEFT:B_RIGHT;bek=K[k].tep*2/3+rr(0,5);at++; } }
            else if(ost==O_PATRON&&!odur&&++pb>=K[k].tus+rr(-3,3)){ pb=0; h=OB[rnd()%100<(unsigned)K[k].yan?rr(0,3):oseq[oseqi]]; }
            else if(ost==O_KAPAK&&T%(8+K[k].tep/2)==0)h=B_T;
            if(h&pv)h=0;
            Input q; memset(&q,0,sizeof q); q.held=h;q.pressed=h&~pv;pv=h;in=q; int z=oda_update(); int nn=0; for(int i=0;i<14;i++)nn+=en[i].on; if(ost==O_DALGA){nv++;is+=nn;}
            if(k==1||k==3){
#define CEK(n,kos,ad) if(!cek[n]&&(kos)){cek[n]=1;oda_draw();osshot(ad);}
                CEK(0,ost==O_GIRIS&&ot==40&&our_==1,"od_giris") CEK(1,ost==O_DALGA&&our_==0&&nn>=2&&ovurt==8,"od_dalga") CEK(2,ost==O_DALGA&&our_>=3&&nn>=5&&!oolay,"od_kalabalik") CEK(3,ost==O_PGEL&&ot==70,"od_pgel") CEK(4,ost==O_PATRON&&oseqi==2&&our_>0,"od_patron") CEK(5,ost==O_KAPAK&&ot==30,"od_kapak") CEK(6,ost==O_KAPAK&&ot==100,"od_gulus")
                CEK(7,oolay==M_KARANLIK&&ost==O_DALGA&&nn>=3,"od_karanlik") CEK(8,oolay==M_DEVRIK&&ost==O_DALGA&&nn>=3&&ovurt>5,"od_devrik") CEK(9,oolay==M_MINIK&&ost==O_DALGA&&nn>=4,"od_minik") CEK(10,oolay==M_DOMATES&&ost==O_DALGA&&nn>=3,"od_domates") CEK(11,oferyat==28,"od_diss") CEK(12,osilah==S_TAVA&&ovurt==8&&nn>=2,"od_tava") CEK(13,okid==1&&okidt==60,"od_cocuk") CEK(14,osplat==120,"od_splat") CEK(15,oend==100,"od_son")
                for(int i=0;i<14;i++){ CEK(16,en[i].on&&en[i].tip==E_HAYRAN&&en[i].it==50,"od_hayran") CEK(17,en[i].on&&en[i].tip==E_DAYI&&en[i].t==70,"od_dayi") CEK(27,obo==20,"od_bobur") CEK(28,obohak>50&&!obo&&ost==O_DALGA&&okib,"od_hak") CEK(20,oolay==M_BELGESEL&&ost==O_DALGA&&nn>=3,"od_belgesel") CEK(21,obl==60,"od_blender") CEK(22,olazer==90,"od_lazer") CEK(23,ost==O_PATRON&&RK[our_%NR].k.fit==99&&oseqi==1,"od_yz") CEK(24,oolay==M_OKUL&&okid==1&&okidt==70,"od_okul") CEK(25,osplat==140&&osplc!=RGB(206,40,44),"od_patladi") CEK(26,oolay==M_BELGESEL&&uc[i%10].t==9&&uc[i%10].k.fit>=100,"od_ucanhayvan") CEK(19,en[i].on&&en[i].tip==E_BOMBA&&en[i].t==60,"od_bomba") } for(int i=0;i<10;i++)CEK(18,uc[i].yap&&uc[i].t==10,"od_yapisti") }
            if(z)break; }
        sn[r]=f/60;pu[r]=oy_score;ka+=oy_kapak;co+=oy_cocuk;tr+=oy_trol; } qsort(sn,60,sizeof(int),cmp);qsort(pu,60,sizeof(int),cmp);
        printf("oda %-6s bot: ortanca %3d sn (en az %d, en cok %d), ortanca %d puan, kapak %.1f, cocuk %.1f, trol %.0f, vurus/dk %.0f, ekranda ort %.1f\n",K[k].ad,sn[30],sn[0],sn[59],pu[30],ka/60.,co/60.,tr/60.,at*3600./(nv?nv:1),(double)is/(nv?nv:1)); }
    oda_start(); int f=0; memset(&in,0,sizeof in); while(!oda_update()&&f<60*300){f++;T++;} printf("oda dokunmadan: %d sn, %d puan\n",f/60,oy_score); return bad; }
