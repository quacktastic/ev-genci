#include "../src/game.h"
#include <stdio.h>
static void out(const char*n,int w,int h){FILE*f=fopen(n,"wb");if(!f)return;fprintf(f,"P6 %d %d 255\n",w,h);for(int y=0;y<h;y++)for(int x=0;x<w;x++){u32 c=fb[y*W+x];fputc(c&255,f);fputc(c>>8&255,f);fputc(c>>16&255,f);}fclose(f);}
int main(int c,char**v){ char p[512]; if(c<2)return 1; T=20;
#define O(n,w,h) snprintf(p,sizeof p,"%s/%s.ppm",v[1],n);out(p,w,h)
 grad(0,64,RGB(74,40,130),RGB(240,110,90)); person(32,78,2,1,P_EAT,12,genc()); dish(46,56,1,0,1,1); O("icon",64,64);
 grad(0,250,RGB(58,34,104),RGB(236,110,90)); for(int x=0;x<420;x++){unsigned h=(unsigned)(x/17)*2654435761u;h^=h>>13;rect(x,190-(int)(h%60),1,90,RGB(74,42,92));} rect(0,214,420,36,RGB(40,30,60));rect(0,214,420,2,C_YEL);
 neon(210,16,"EV GENCİ",5);text_c(210,62,"HESABI ÖDEMEDEN KAÇ!",C_WHITE,2);person(54,214,3,1,P_WALK,45,genc());dish(362,206,3,0,1,1); O("bg",420,250);
 grad(0,79,RGB(34,28,60),RGB(74,42,92)); person(24,74,2,1,P_WALK,45,genc());text(48,24,"EV GENCİ",RGB(255,120,170),1);text(48,42,"YE, KAÇ, SÜR",C_WHITE,1); O("startup",140,79); return 0; }
