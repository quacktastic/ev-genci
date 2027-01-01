// PS Vita: 480x272 kareyi 960x544 ekrana tam 2 kat buyutur.
#include "core.h"
#include <string.h>
#include <psp2/ctrl.h>
#include <psp2/touch.h>
#include <psp2/display.h>
#include <psp2/audioout.h>
#include <psp2/power.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/sysmem.h>
#define SW 960
#define SH 544
#define FBSZ (2*1024*1024)
#define GRAIN 512

static int audio_thread(SceSize a,void*b){
    (void)a;(void)b; static int16_t buf[2][GRAIN]; int k=0;
    int port=sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_BGM,GRAIN,48000,SCE_AUDIO_OUT_MODE_MONO);
    if(port<0)return sceKernelExitDeleteThread(0);
    for(;;){ audio_render(buf[k],GRAIN); sceAudioOutOutput(port,buf[k]); k^=1; }
    return 0;
}
static void present(u32*dst){
    static u32 row[SW];
    for(int y=0;y<H;y++){ const u32*s=fb+y*W; for(int x=0;x<W;x++)row[x*2]=row[x*2+1]=s[x];
        memcpy(dst+y*2*SW,row,sizeof row); memcpy(dst+(y*2+1)*SW,row,sizeof row); }
}
int main(void){
    scePowerSetArmClockFrequency(444);      // yazilimla cizim: islemci tam hizda
    void*base[2]; int cur=0;
    for(int i=0;i<2;i++){
        SceUID id=sceKernelAllocMemBlock(i?"fb1":"fb0",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,FBSZ,NULL);
        if(id<0||sceKernelGetMemBlockBase(id,&base[i])<0){ sceKernelExitProcess(1); return 1; }
        memset(base[i],0,FBSZ);
    }
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
    sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT,SCE_TOUCH_SAMPLING_STATE_START);
    SceUID th=sceKernelCreateThread("ses",audio_thread,0x10000100,0x10000,0,0,NULL);
    if(th>=0)sceKernelStartThread(th,0,NULL);
    game_init();
    int prev=0,ptouch=0; int last=sceDisplayGetVcount();
    for(;;){
        SceCtrlData c; memset(&c,0,sizeof c); sceCtrlPeekBufferPositive(0,&c,1);
        static const struct{unsigned v;int b;}M[]={{SCE_CTRL_UP,B_UP},{SCE_CTRL_DOWN,B_DOWN},{SCE_CTRL_LEFT,B_LEFT},{SCE_CTRL_RIGHT,B_RIGHT},{SCE_CTRL_CROSS,B_X},{SCE_CTRL_CIRCLE,B_O},{SCE_CTRL_SQUARE,B_S},{SCE_CTRL_TRIANGLE,B_T},{SCE_CTRL_START,B_START},{SCE_CTRL_LTRIGGER,B_L},{SCE_CTRL_RTRIGGER,B_R}};
        Input in; memset(&in,0,sizeof in);
        for(unsigned i=0;i<sizeof M/sizeof*M;i++)if(c.buttons&M[i].v)in.held|=M[i].b;
        in.lx=(int)c.lx-128;in.ly=(int)c.ly-128;
        SceTouchData t; memset(&t,0,sizeof t); sceTouchPeek(SCE_TOUCH_PORT_FRONT,&t,1);
        if(t.reportNum>0){in.touch=1;in.tx=t.report[0].x/4;in.ty=t.report[0].y/4;}      // dokunmatik 1920x1088
        in.pressed=in.held&~prev;in.tpress=in.touch&&!ptouch;prev=in.held;ptouch=in.touch;
        // Cizim yetismezse oyun hizi dusmesin: gecen kare kadar guncelle
        int now=sceDisplayGetVcount(),n=now-last;last=now; if(n<1)n=1; if(n>3)n=3;
        while(n--){ game_update(&in); in.pressed=0;in.tpress=0; }
        game_draw();
        cur^=1; present(base[cur]);
        SceDisplayFrameBuf f; memset(&f,0,sizeof f); f.size=sizeof f;f.base=base[cur];f.pitch=SW;f.pixelformat=SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;f.width=SW;f.height=SH;
        sceDisplaySetFrameBuf(&f,SCE_DISPLAY_SETBUF_NEXTFRAME);
        sceDisplayWaitVblankStart();
    }
}
