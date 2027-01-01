// Tum menu/oyun akisini rastgele tuslarla dolasir (ASan/UBSan ile derlenir).
#include "../src/game.c"
#include <stdlib.h>
int main(int c,char**v){ unsigned s=c>1?(unsigned)atoi(v[1]):1; srand(s); game_init(); sv.zor=(int)(s%3); int seen[12]={0},wins=0,held=0,prev=0;
    for(int f=0;f<120000;f++){ if(rand()%12==0)held=rand()&0x7FF; if(rand()%3)held&=~(B_START); Input i={0}; i.held=held;i.pressed=held&~prev;prev=held; if(rand()%5==0){i.lx=rand()%256-128;i.ly=rand()%256-128;}
        if(rand()%200==0){i.touch=i.tpress=1;i.tx=rand()%W;i.ty=rand()%H;} int o=scr; game_update(&i); if(o!=RESULT&&scr==RESULT&&res==WON)wins++; seen[scr]++; if(f%7==0)game_draw(); }
    printf("tohum %u ekranlar:",s);for(int k=0;k<10;k++)printf(" %d",seen[k]);printf(" | kacis %d, acilan %d, rekor %d m\n",wins,sv.unlocked,sv.bestdist); return 0; }
