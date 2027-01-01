// Canli yayin modunu oynayan botlar: yayin_bot KLASOR
#include "../src/yayin.c"
#include <stdlib.h>
static const char*od;
static void ysshot(const char*n){ char p[512];snprintf(p,sizeof p,"%s/%s.ppm",od,n);FILE*f=fopen(p,"wb");if(!f)return;fprintf(f,"P6 %d %d 255\n",W,H);for(int i=0;i<W*H;i++){unsigned char c[3]={fb[i]&255,fb[i]>>8&255,fb[i]>>16&255};fwrite(c,1,3,f);}fclose(f); }
static int cmp(const void*a,const void*b){ return *(const int*)a-*(const int*)b; }
int main(int c,char**v){ od=c>1?v[1]:".";if(getenv("ZOR"))sv.zor=atoi(getenv("ZOR")); static int cek[16];
    static const struct{const char*ad;int d,e;}K[]={{"hizli",14,3},{"orta",30,10},{"yavas",55,18},{"acemi",85,28}};
    for(int k=0;k<4;k++){ int sn[40],pu[40],tr=0,evt_iyi=0,ha=0,ban=0; for(int r=0;r<40;r++){ yayin_start(); int yas[YN]={0},es[YN]={0},ayas=0,eal=0,pv=0,bek=0,dyas=0,f; 
        for(f=0;f<60*600;f++){ T++; int h=0,hedef=-1; float en=-1; int yan=(int)(rnd()%100)<K[k].e;
            for(int i=0;i<YN;i++){ int s=ys[i].st+(ys[i].st==Y_GOSTER?10*(1+ys[i].kirli):0); yas[i]=s==es[i]?yas[i]+1:0;es[i]=s; if(yas[i]<K[k].d)continue; float a=yx-YSX(i);if(a<0)a=-a; float g=ys[i].st==Y_KAYTAR?60+ys[i].pas*1.6f:ys[i].st==Y_GOSTER?70+ys[i].pas:-1; if(g<0)continue; g-=a*.28f; if(g>en){en=g;hedef=i;} }
            if(bek>0)bek--; ayas=yal&&yal==eal?ayas+1:0;eal=yal;
            if(ev==E_YOK||ev==E_SU){ if(ev==E_SU&&evw<=0){ if(yx>30)h|=B_LEFT; else if(T%9==0)h|=B_X; }
                else if(yal&&ayas>K[k].d&&!bek){h|=(yal==1)^yan?B_T:B_S;bek=12;}
                else if(yha&&T%9==0)h|=B_T;
                else if(ymet>=100&&!bek){h|=B_UP;bek=10;}
                else if(hedef>=0){ float a=YSX(hedef)-yx; if(a>14)h|=B_RIGHT; else if(a<-14)h|=B_LEFT; else if(!bek){ int x=ys[hedef].st==Y_KAYTAR||ys[hedef].kirli; h|=x^(ys[hedef].st==Y_GOSTER&&yan)?B_X:B_O; bek=K[k].d/2+6; } } }
            else if(evw<=0&&ev==E_DENETIM){ dyas=evgeri?0:dyas+1; if(dyas>K[k].d*2/3+8&&!bek){h|=evd^yan?B_X:B_O;bek=8;} }
            else if(evw<=0&&ev==E_KAPIS){ static const int B4[]={B_X,B_O,B_S,B_T}; if(!bek){ h|=B4[yan?rr(0,3):evq[0]];bek=12+K[k].d/3; } }
            else if(evw<=0&&ev==E_HEDIYE){ int b=-1; for(int i=0;i<14;i++)if(yh[i].on&&yh[i].t!=4&&yh[i].y>60&&(b<0||yh[i].y>yh[b].y))b=i; if(b>=0){ if(yh[b].x>yx+9)h|=B_RIGHT; else if(yh[b].x<yx-9)h|=B_LEFT; } }
            Input q; memset(&q,0,sizeof q); q.held=h;q.pressed=h&~pv;pv=h;in=q; int o=yy_tur; int z=yayin_update(); (void)o;
            if(k==1&&r<8){
#define CEK(n,kos,ad) if(!cek[n]&&(kos)){cek[n]=1;yayin_draw();ysshot(ad);}
                CEK(0,ytm==330,"yy_mutfak") CEK(1,ev==E_DENETIM&&evw==0&&evs==2&&evgeri==0,"yy_denetim") CEK(2,ev==E_HEDIYE&&evw==0&&evt==300,"yy_hediye") CEK(3,ev==E_SU&&evw==0&&evb>40,"yy_su") CEK(4,ev==E_KAPIS&&evw==0&&evt==400,"yy_kapisma")
                CEK(5,yha==70,"yy_gulus") CEK(6,yal==2&&ayas==20,"yy_troll") CEK(7,ykont==330,"yy_kontrol") CEK(8,ysozt==70&&ybag>0,"yy_bagir") CEK(9,yend==110,"yy_son") CEK(10,ev==E_SU&&evw==60,"yy_giris") CEK(11,yal==1&&ayas==20&&ytm>1500,"yy_saka") }
            if(z)break; }
        sn[r]=f/60;pu[r]=yy_score;tr+=yy_tur;ha+=yy_haha;ban+=yy_ban; } (void)evt_iyi; qsort(sn,40,sizeof(int),cmp);qsort(pu,40,sizeof(int),cmp);
        printf("yayin %-6s bot: ortanca %3d sn (en az %d, en cok %d), ortanca %d puan, tur %.1f, gulus %.1f, ban %.1f\n",K[k].ad,sn[20],sn[0],sn[39],pu[20],tr/40.,ha/40.,ban/40.); }
    // hic dokunmadan
    yayin_start(); int f=0; memset(&in,0,sizeof in); while(!yayin_update()&&f<60*300){f++;T++;} printf("yayin dokunmadan: %d sn, %d puan\n",f/60,yy_score); return 0; }
