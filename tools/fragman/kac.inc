#include "kayit.h"
static int kovalanan(void){ for(int k=0;k<NWA;k++)if(w[k].on&&w[k].st==CHASE)return 1; return 0; }
int main(int ac,char**av){ kdir_=ac>1?av[1]:"."; int ne=ac>2?atoi(av[2]):0; game_init();
    if(ne==0)for(int r=0;r<200;r++){ resto_start(r%3);kbas(); int gor=0; for(int f=0;f<60*90;f++){ T++; int h=phase?bot_escape(gor<1?1:0):((look==0||(look==1&&lookt>12))&&throat<85&&(throat<30||(prevh&B_X))?B_X:0); in=mk(h); int z=resto_update(); kare(resto_draw); int c=phase&&kovalanan(); gor=c?gor+1:0;
        ktet(0,"r_ye",60,150,!phase&&tmr==500); ktet(1,"r_kac",70,140,gor==5); KSON(60*60*10) if(z)break; } }
    if(ne==1)for(int r=0;r<200;r++){ int l=r%3; resto_bill=480;kosu_start(l,0);kbas(); for(int f=0;f<60*90;f++){ T++; int h=0;
        for(int i=0;i<K_N;i++)if(ko[i].on&&!ko[i].done){ float d=ko[i].x-kpos; int t=ko[i].t; if(t<=OB_KEDI&&t!=OB_HALI&&d>0&&d<kspd*(t==OB_TAKSI?13:11)+8)h|=B_X; if(t<=OB_KEDI&&t!=OB_HALI&&ky>0&&kvy>0)h|=B_X; if(t==OB_HALI&&d<kspd*9&&d>-40)h|=B_DOWN; if(t==OB_TEZGAH&&d<20&&d>-60&&(T&1))h|=B_S; }
        if(kpl.st==2){ float d=K_PX-kpl.x; if(kpl.hi&&d<60&&d>-20)h|=B_DOWN; if(!kpl.hi&&d<52&&d>0)h|=B_X; } if(h&B_DOWN)h&=~B_X; if(kbr>60||(kbr>5&&(prevh&B_O)))h|=B_O; in=mk(h); int z=kosu_update(); kare(kosu_draw);
        ktet(0,"k_kos",90,170,kslide&&f>300); ktet(1,"k_devir",60,110,kdur==69); ktet(2,"k_son",50,90,kend==80&&kwin); KSON(60*60*10) if(z)break; } }
    if(ne==2)for(int r=0;r<200;r++){ int kv=r&1; sv.hair=0; scooter_start(kv,0);kbas(); for(int f=0;f<60*150;f++){ T++; bot_noise=0; in=mk(bot_scoot(1,1)); int z=scooter_update(); tipyap(!kv&&(zone==1||zone==3)&&pos>zend-260?zone:0); kare(scooter_draw);
        if(kv){ ktet(0,"s_kovala",60,150,gap<30&&f>200); } else { ktet(1,"s_turbo",60,150,turbot>0&&turbot<200&&f>300); ktet(2,"s_donus",50,90,spint==14&&bigair); ktet(3,"s_bolge2",40,110,zone==2&&pos>zend-190); ktet(4,"s_bolge3",40,110,zone==3&&pos>zend-190); ktet(5,"s_bolge1",40,110,zone==1&&pos>zend-190); } KSON(60*60*12) if(z)break; } }
    if(ne==3){ static const int L_[]={1,3,4,5,6,7,8,9,10,17,23}; static char a_[11][2][8]; for(int q=0;q<11;q++){ int l=L_[q]; snprintf(a_[q][0],8,"v%d",l);snprintf(a_[q][1],8,"w%d",l); for(int r=0;r<12;r++){ resto_start(l);kbas(); for(int f=0;f<60*70;f++){ T++; int h=phase?bot_escape(1):((look==0||(look==1&&lookt>12))&&throat<85&&(throat<30||(prevh&B_X))?B_X:0); in=mk(h); int z=resto_update(); kare(resto_draw);
        ktet(q*2,a_[q][0],30,90,!phase&&tmr==330&&look!=2); ktet(q*2+1,a_[q][1],30,110,phase&&!end&&tmr==170); if(z||(kc_[q*2].st==2&&kc_[q*2+1].st==2))break; } if(kc_[q*2].st==2&&kc_[q*2+1].st==2)break; } } }
    return 0; }
