#include "core.h"
#include <string.h>
u32 fb[W*H];
static int c0=0,c1=0,c2=W,c3=H;         // kirpma: sol, ust, sag, alt
void clip(int x,int y,int w,int h){ c0=x<0?0:x;c1=y<0?0:y;c2=x+w>W?W:x+w;c3=y+h>H?H:y+h; }
void clip_off(void){ c0=c1=0;c2=W;c3=H; }

void px(int x,int y,u32 c){ if(x>=c0&&x<c2&&y>=c1&&y<c3) fb[y*W+x]=c; }
void rect(int x,int y,int w,int h,u32 c){
    if(x<c0){w+=x-c0;x=c0;} if(y<c1){h+=y-c1;y=c1;}
    if(x+w>c2)w=c2-x; if(y+h>c3)h=c3-y;
    if(w<=0||h<=0)return;
    for(int j=0;j<h;j++){ u32*p=fb+(y+j)*W+x; for(int i=0;i<w;i++)p[i]=c; }
}
u32 mix(u32 a,u32 b,int t){
    u32 rb=((a&0xFF00FF)*(256-t)+(b&0xFF00FF)*t)>>8, g=((a&0xFF00)*(256-t)+(b&0xFF00)*t)>>8;
    return 0xFF000000u|(rb&0xFF00FF)|(g&0xFF00);
}
void rect_a(int x,int y,int w,int h,u32 c,int a){
    if(x<c0){w+=x-c0;x=c0;} if(y<c1){h+=y-c1;y=c1;}
    if(x+w>c2)w=c2-x; if(y+h>c3)h=c3-y;
    for(int j=0;j<h;j++){ u32*p=fb+(y+j)*W+x; for(int i=0;i<w;i++)p[i]=mix(p[i],c,a); }
}
void frame(int x,int y,int w,int h,u32 c){ rect(x,y,w,1,c);rect(x,y+h-1,w,1,c);rect(x,y,1,h,c);rect(x+w-1,y,1,h,c); }
void oval(int cx,int cy,int rx,int ry,u32 c){
    if(rx<=0||ry<=0)return;
    for(int j=-ry;j<=ry;j++){
        int i=rx; while(i>0 && i*i*ry*ry+j*j*rx*rx>rx*rx*ry*ry+rx*ry) i--;
        rect(cx-i,cy+j,2*i+1,1,c);
    }
}
void disc(int cx,int cy,int r,u32 c){ oval(cx,cy,r,r,c); }
void thick(int x0,int y0,int x1,int y1,int t,u32 c){
    int dx=x1-x0,dy=y1-y0,ax=dx<0?-dx:dx,ay=dy<0?-dy:dy,n=ax>ay?ax:ay;
    if(!n)n=1;
    for(int i=0;i<=n;i++) rect(x0+dx*i/n-t/2,y0+dy*i/n-t/2,t,t,c);
}
void line(int x0,int y0,int x1,int y1,u32 c){ thick(x0,y0,x1,y1,1,c); }
void grad(int y0,int y1,u32 a,u32 b){           // 4x4 Bayer ile dokulu gecis
    static const int by[16]={0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5};
    int n=y1-y0; if(n<1)return;
    for(int y=y0;y<y1;y++) if(y>=0&&y<H){
        int v=(y-y0)*16*12/n; u32 row[4];
        for(int i=0;i<4;i++){ int s=(v+by[(y&3)*4+i])/16; if(s>12)s=12; row[i]=mix(a,b,s*256/12); }
        u32*p=fb+y*W; for(int x=0;x<W;x++)p[x]=row[x&3];
    }
}

// ---- 5x7 yazi tipi; Turkce isaretler harfin ustune/altina eklenir ----
static const uint8_t AZ[26][7]={
{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},
{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},{7,2,2,2,2,18,12},
{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,17,25,21,19,17,17},{14,17,17,17,17,17,14},
{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,27,17},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31}};
static const uint8_t N09[10][7]={
{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,6,8,16,31},{31,2,4,2,1,17,14},{2,6,10,18,31,2,2},
{31,16,30,1,1,17,14},{6,8,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,2,12}};
static const struct{char c;uint8_t g[7];} SY[]={
{'.',{0,0,0,0,0,12,12}},{',',{0,0,0,0,12,4,8}},{'!',{4,4,4,4,4,0,4}},{'?',{14,17,1,2,4,0,4}},{':',{0,12,12,0,12,12,0}},
{'-',{0,0,0,31,0,0,0}},{'+',{0,4,4,31,4,4,0}},{'/',{0,1,2,4,8,16,0}},{'%',{24,25,2,4,8,19,3}},{'(',{2,4,8,8,8,4,2}},
{')',{8,4,2,2,2,4,8}},{'\'',{12,4,8,0,0,0,0}},{'"',{10,10,10,0,0,0,0}},{'>',{8,4,2,1,2,4,8}},{'<',{2,4,8,16,8,4,2}},
{'*',{0,4,21,14,21,4,0}},{'=',{0,0,31,0,31,0,0}}};
enum { M_NO,M_BREVE,M_DOTS,M_DOT,M_CED };
static const char* next(const char*s,int*ch,int*mark){
    unsigned c=(uint8_t)*s++; *mark=M_NO;
    if(c>=0xC0&&*s){ c=((c&31)<<6)|((uint8_t)*s++&63);
        switch(c){
        case 0x11E:case 0x11F:c='G';*mark=M_BREVE;break;
        case 0xDC:case 0xFC:c='U';*mark=M_DOTS;break;
        case 0xD6:case 0xF6:c='O';*mark=M_DOTS;break;
        case 0x130:c='I';*mark=M_DOT;break;
        case 0x131:c='I';break;
        case 0x15E:case 0x15F:c='S';*mark=M_CED;break;
        case 0xC7:case 0xE7:c='C';*mark=M_CED;break;
        default:c='?';}
    } else if(c=='i'){c='I';*mark=M_DOT;}
    else if(c>='a'&&c<='z')c-=32;
    *ch=(int)c; return s;
}
static const uint8_t* glyph(int c){
    if(c>='A'&&c<='Z')return AZ[c-'A'];
    if(c>='0'&&c<='9')return N09[c-'0'];
    for(unsigned i=0;i<sizeof SY/sizeof*SY;i++)if(SY[i].c==c)return SY[i].g;
    return 0;
}
// {X} {O} {S} {T}: PlayStation tus simgeleri
static int icon(const char*s){ return s[0]=='{'&&s[1]&&s[2]=='}'; }
int text_w(const char*s,int sc){
    int n=0,c,m; while(*s){ if(icon(s)){n+=11;s+=3;continue;} s=next(s,&c,&m); n+=c==' '?4:6; }
    return n?(n-1)*sc:0;
}
static void put(int x,int y,const char*s,u32 col,int sc,int shadow){
    int c,m;
    while(*s){
        if(icon(s)){
            if(!shadow){ int k=s[1],q=x+4*sc,w=y+3*sc; disc(q,w,5*sc,RGB(38,40,54));
                u32 i=k=='X'?RGB(130,170,255):k=='O'?RGB(255,110,110):k=='S'?RGB(255,140,220):RGB(90,230,170);
                int r=2*sc;
                if(k=='X'){line(q-r,w-r,q+r,w+r,i);line(q-r,w+r,q+r,w-r,i);}
                else if(k=='O'){disc(q,w,r+1,i);disc(q,w,r-1,RGB(38,40,54));}
                else if(k=='S')frame(q-r,w-r,2*r+1,2*r+1,i);
                else {line(q-r-1,w+r,q+r+1,w+r,i);line(q-r-1,w+r,q,w-r-1,i);line(q+r+1,w+r,q,w-r-1,i);} }
            x+=11*sc;s+=3;continue; }
        s=next(s,&c,&m);
        const uint8_t*g=glyph(c);
#define P(a,b) rect(x+(a)*sc,y+(b)*sc,sc,sc,col)
        if(g)for(int j=0;j<7;j++)for(int i=0;i<5;i++)if(g[j]>>(4-i)&1)P(i,j);
        if(m==M_BREVE){P(1,-3);P(3,-3);P(2,-2);}
        if(m==M_DOTS){P(1,-2);P(3,-2);}
        if(m==M_DOT)P(2,-2);
        if(m==M_CED){P(2,7);P(1,8);}
#undef P
        x+=(c==' '?4:6)*sc;
    }
}
void text(int x,int y,const char*s,u32 c,int sc){ put(x+sc,y+sc,s,RGB(12,10,22),sc,1); put(x,y,s,c,sc,0); }
void text_c(int cx,int y,const char*s,u32 c,int sc){ text(cx-text_w(s,sc)/2,y,s,c,sc); }
void text_r(int rx,int y,const char*s,u32 c,int sc){ text(rx-text_w(s,sc),y,s,c,sc); }
