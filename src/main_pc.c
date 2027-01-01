#define _GNU_SOURCE
// PC denemesi: X11 pencere + aplay ile ses. Oyun kodu Vita ile aynidir.
#include "core.h"
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <X11/XKBlib.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
static void*audio(void*u){
    (void)u; FILE*p=popen("aplay -q -t raw -f S16_LE -r 48000 -c 1 --buffer-time=60000 - 2>/dev/null","w"); if(!p)return 0;
    fcntl(fileno(p),F_SETPIPE_SZ,4096);
    int16_t b[512]; for(;;){ audio_render(b,512); if(fwrite(b,2,512,p)!=512||fflush(p))break; } pclose(p); return 0;
}
int main(void){
    signal(SIGPIPE,SIG_IGN);
    Display*d=XOpenDisplay(0); if(!d){fprintf(stderr,"Ekran acilamadi\n");return 1;}
    int s=DefaultScreen(d); const int S=2; Window w=XCreateSimpleWindow(d,RootWindow(d,s),0,0,W*S,H*S,0,0,0);
    XStoreName(d,w,"Ev Genci"); XSelectInput(d,w,KeyPressMask|KeyReleaseMask|ButtonPressMask|ButtonReleaseMask|StructureNotifyMask|FocusChangeMask);
    XSizeHints sh={0};sh.flags=PMinSize|PMaxSize;sh.min_width=sh.max_width=W*S;sh.min_height=sh.max_height=H*S;XSetWMNormalHints(d,w,&sh);
    Atom del=XInternAtom(d,"WM_DELETE_WINDOW",0);XSetWMProtocols(d,w,&del,1);XMapWindow(d,w);
    XkbSetDetectableAutoRepeat(d,1,0);
    u32*big=malloc(W*S*H*S*4); XImage*im=XCreateImage(d,DefaultVisual(d,s),DefaultDepth(d,s),ZPixmap,0,(char*)big,W*S,H*S,32,0); if(!im)return 1;
    if(!getenv("SESSIZ")){pthread_t t;pthread_create(&t,0,audio,0);}
    static const struct{KeySym k;int b;}M[]={{XK_Up,B_UP},{XK_Down,B_DOWN},{XK_Left,B_LEFT},{XK_Right,B_RIGHT},{XK_x,B_X},{XK_space,B_X},{XK_Return,B_X},{XK_c,B_O},{XK_BackSpace,B_O},{XK_z,B_S},{XK_v,B_T},{XK_p,B_START},{XK_Escape,B_START}};
    Input in={0}; int prev=0,pt=0; game_init(); struct timespec nx; clock_gettime(CLOCK_MONOTONIC,&nx);
    for(;;){
        while(XPending(d)){ XEvent e;XNextEvent(d,&e);
            if(e.type==ClientMessage&&(Atom)e.xclient.data.l[0]==del)return 0;
            if(e.type==FocusOut)in.held=0;
            if(e.type==KeyPress||e.type==KeyRelease){KeySym k=XLookupKeysym(&e.xkey,0);for(unsigned i=0;i<sizeof M/sizeof*M;i++)if(M[i].k==k){if(e.type==KeyPress)in.held|=M[i].b;else in.held&=~M[i].b;}}
            if(e.type==ButtonPress){in.touch=1;in.tx=e.xbutton.x/S;in.ty=e.xbutton.y/S;}
            if(e.type==ButtonRelease)in.touch=0; }
        in.pressed=in.held&~prev;in.tpress=in.touch&&!pt;prev=in.held;pt=in.touch;
        game_update(&in);game_draw();
        for(int y=0;y<H*S;y++)for(int x=0;x<W*S;x++){u32 c=fb[(y/S)*W+x/S];big[y*W*S+x]=(c&0xFF00FF00u)|((c&255)<<16)|((c>>16)&255);}
        XPutImage(d,w,DefaultGC(d,s),im,0,0,0,0,W*S,H*S);XFlush(d);
        nx.tv_nsec+=16666667;if(nx.tv_nsec>=1000000000){nx.tv_nsec-=1000000000;nx.tv_sec++;} clock_nanosleep(CLOCK_MONOTONIC,TIMER_ABSTIME,&nx,0);
    }
}
