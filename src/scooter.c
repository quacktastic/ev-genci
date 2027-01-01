// 2. oyun: Istanbul trafiginde dengede kalarak sonsuz surus.
#include "game.h"
#include <stdio.h>
#include <string.h>
#define HOR 100
#define VK 690.f         // y = HOR + VK/z
#define SK 185.f         // metre basina piksel = SK/z
#define PZ 5.f           // surucunun kameraya uzakligi
#define ROAD 6.f         // yolun yari genisligi (m), 4 serit
#define FAR 115.f
#define NO 48
int sc_dist,sc_simit,sc_makas,sc_score,sc_maxcombo; const char*sc_why;

enum { TAXI,CAR,DOLMUS,TRUCK,HOLE,BUMP,CAT,SIMIT,HELMET,RAMP,BARR,DOG };
typedef struct { int on,type,col,seen; float x,z,v,y,vy,vx; } Obj;      // on==2: turboyla carpilip ucuyor
enum { Z_YOK,Z_TERS,Z_YAGMUR,Z_POLIS,Z_KOPEK,Z_SIMIT };
static const char*const ZN[]={"","TERS YÖN! PUANLAR x2","YAĞMUR! YOL KAYGAN","POLİS ÇEVİRMESİ! BOŞLUĞU BUL","KÖPEKLER! ZIPLA","SİMİT YAĞMURU!"};
static Obj o[NO];
static float pos,spd,X,lean,lv,hop,hv,curve,ctgt,cnext,spawn,wob,gust,hillo,scf; static int fall,helmet,inv,tmr,sayt,grace; static const char*say;
static float rowx[H];         // satirdaki yol merkezi
static int combo,combot,turbot,spint,spins,bigair,zone,zlast,wave,tasknext; static float turbo,znext,zend;
static int chase; static float gap;            // garson kovalamacasi
#define CHASE_M 520
static float SZ=FAR;

static float hw(int t){ static const float w[]={.88f,.88f,1.f,1.2f,.62f,1.6f,.3f,.5f,.5f,1.25f,1.35f,.35f}; return w[t]; }
static float hl(int t){ return t==TRUCK?3.2f:t<TRUCK?2.f:t==RAMP?.8f:.45f; }
static int hard_obj(int t){ return t<=TRUCK||t==BARR; }
static int mult(void){ int m=1+combo/3; return m>8?8:m; }
static int sx(void){ return (int)(rowx[HOR+(int)(VK/PZ)]+X*SK/PZ); }
static void pts(int base,const char*what){          // her numara komboyu buyutur
    combo++;combot=270; if(mult()>sc_maxcombo)sc_maxcombo=mult();
    int p=base*mult()*(zone==Z_TERS?2:1); scf+=p; pop_add(sx(),168-(int)(hop*30),mult()>4?RGB(255,140,200):C_YEL,"%s +%d",what,p);
}
static Obj* add(int type,float x,float z,float v){ for(int i=0;i<NO;i++)if(!o[i].on){o[i]=(Obj){1,type,rr(0,5),0,x,z,v,0,0,0};return o+i;} return 0; }
static float lx(int l){ return -4.5f+l*3; }
static void drop_combo(void){ if(combo>5)pop_add(sx(),150,C_RED,"KOMBO BİTTİ"); combo=0;combot=0; }
#define SDER(a) genc_der(YSOZ(a),sx(),128)
static const char*const SCARP[]={"EHLİYETİ BAKKALDAN MI ALDIN?","YAKIŞTIRAMADIM!","PARAMI GERİ İSTİYORUM!","GÖZÜN KAPALI MI LAN?"},*const SMAK[]={"ÇEKİL KARDEŞİM!","BOŞ YAPMA!","MESAJ İLETİLDİ!"},*const STUR[]={"ÇOK FENA KEYİFLİYİM ÇOK!","PİYASANIN BABASIYIM!"};
static void crash(const char*why){
    if(inv>0||fall||turbot)return;
    SDER(SCARP);
    drop_combo();shake=16;burst(sx(),220,16,C_RED);
    if(helmet||chase){ if(helmet){helmet--;say=helmet?"BİR KASK DAHA VAR!":"KASK KURTARDI!";} else {gap-=27*zf(.7f,1.2f);say="GARSON YAKLAŞIYOR!";} sayt=90;inv=110;spd*=.6f;lean*=.2f;lv=0;sfx(SFX_BIG);live_event(CH_TENSE,15); if(!chase||gap>0)return; why="GARSON YAKALADI"; }
    sc_why=why;fall=110;sfx(SFX_BIG);sfx(SFX_LOSE);music(0);live_event(CH_BAD,20);
}
static void veh(int lane,float dz,int ters){
    float x=lx(lane); for(int i=0;i<NO;i++)if(o[i].on&&o[i].type<=TRUCK&&fabsf(o[i].x-x)<2&&fabsf(o[i].z-SZ-dz)<9)return;
    int t=rr(0,9); t=t<3?TAXI:t<7?CAR:t<9?DOLMUS:TRUCK; add(t,x+(rf()-.5f)*.5f,SZ+dz,ters?-(5+rf()*4):spd*(.18f+rf()*.2f));
}
static void spawn_wave(void){
    float hard=pos/1800.f; if(hard>1)hard=1;
    int l=rr(0,3),k=rr(0,99); float g=(23-hard*8)*(.75f+rf()*.5f); wave++;
    switch(zone){
    case Z_SIMIT: for(int i=0;i<5;i++)add(SIMIT,4.f*sinf((pos+SZ+i*3.2f)*.085f),SZ+i*3.2f,0); if(rf()<.25f)add(RAMP,lx(l),SZ+4,0); g=16; break;
    case Z_POLIS: if(wave&1){ for(int i=0;i<4;i++)if(i!=l)add(BARR,lx(i),SZ,0); int r=(l+rr(1,3))&3; if(rf()<.6f)add(RAMP,lx(r),SZ-8,0); for(int i=0;i<3;i++)add(SIMIT,lx(l),SZ-3+i*3,0); g=24; }
                  else { veh(rr(0,3),0,0); g=24; } break;
    case Z_TERS: veh(rr(0,1),0,1); if(rf()<.55f)veh(rr(2,3),5,0); if(rf()<.35f)for(int i=0;i<3;i++)add(SIMIT,lx(rr(0,1)),SZ+6+i*3,0); g*=1.05f; break;
    case Z_KOPEK: { float sd=rf()<.5f?-7.5f:7.5f; add(DOG,sd,SZ*.55f,2); if(rf()<.5f)add(DOG,-sd,SZ*.55f+5,2); if(rf()<.5f)veh(l,0,0); g=17; } break;
    default:
        if(k<44){ veh(l,0,0); if(rf()<.3f+hard*.4f)veh((l+rr(1,3))&3,rf()*4,0); }
        else if(k<51)add(HOLE,lx(l)+(rf()-.5f),SZ,0);
        else if(k<56)add(BUMP,l<2?-3.f:3.f,SZ,0);
        else if(k<60)add(CAT,lx(l),SZ,0);
        else if(k<76){ add(RAMP,lx(l),SZ,0); add(rf()<.5f?CAR:TAXI,lx(l),SZ+11,spd*.12f); for(int i=0;i<3;i++)add(SIMIT,lx(l),SZ+22+i*3,0); g+=8; }
        else if(k<97||helmet){ for(int i=0;i<4;i++)add(SIMIT,lx(l),SZ+i*3.2f,0); g*=.7f; }
        else add(HELMET,lx(l),SZ,0);
    }
    spawn=pos+g;
}
void scooter_start(int kovalama,int tb){
    memset(o,0,sizeof o); pos=0;spd=12;X=1.5f;lean=lv=hop=hv=curve=ctgt=wob=gust=hillo=scf=0;cnext=140;fall=helmet=inv=tmr=0;
    combo=combot=turbot=spint=spins=bigair=zone=zlast=wave=0;turbo=tb?100:0;znext=230;zend=0;tasknext=300;chase=kovalama;gap=72;helmet=kovalama?0:sv.zor==1?2:sv.zor==2?0:1;     // ilk kaza bedava, kolayda iki
    sc_dist=sc_simit=sc_makas=sc_score=0;sc_maxcombo=1;sc_why="";say=chase?"GARSON MOTORLA PEŞİNDE!":"DENGENİ KORU!";sayt=130;grace=90;
    for(int y=0;y<H;y++)rowx[y]=240;
    if(!chase)live_reset();
    fx_reset();music(chase?4:2);
    for(int i=0;i<4;i++)add(SIMIT,1.5f,32+i*3.2f,0);
    add(RAMP,1.5f,56,0);for(int i=0;i<3;i++)add(SIMIT,1.5f,70+i*3.2f,0);           // isinma: simit, rampa, sonra trafik
    for(SZ=92;SZ<FAR;SZ+=18)spawn_wave();
    SZ=FAR;spawn=8;
}
int scooter_update(void){
    live_tick();fx_tick();tmr++;
    if(sayt>0)sayt--;
    if(fall){ spd*=.95f;pos+=spd/60; for(int i=0;i<NO;i++)if(o[i].on){ o[i].z-=(spd-o[i].v)/60; if(o[i].z<1.4f||o[i].z>FAR+40)o[i].on=0; } return --fall==0?LOST:RUNNING; }
    if(inv>0)inv--;
    if(grace>0)grace--;
    if(combot>0&&--combot==0)drop_combo();
    float st=0;
    if(in.held&B_LEFT)st=-1;
    if(in.held&B_RIGHT)st=1;
    if(in.lx>24||in.lx<-24)st=in.lx/128.f;
    // turbo: dolunca O. Carpilan arabalar ucar.
    if((in.pressed&(B_O|B_R))&&turbo>=100&&!turbot){ turbot=250;turbo=0;say="TURBO!";sayt=60;SDER(STUR);shake=10;sfx(SFX_BIG);sfx(SFX_JUMP);live_event(CH_GOOD,20); }
    if(turbot>0){turbot--; if(turbot==0)inv=45;}
    float top=15+pos/120.f; if(top>29)top=29+(pos-1680)/700.f;
    if(top>36)top=36;
    if(!chase)top*=zf(.87f,1.10f);
    if(turbot)top+=13;
    if((in.held&(B_S|B_L))&&!turbot){ spd-=.16f; if(spd<8)spd=8; } else spd+=(top-spd)*(turbot?.05f:.012f);
    float d0=pos; pos+=spd/60; sc_dist=(int)pos; scf+=(pos-d0)*mult(); sc_score=(int)scf;
    if(pos>cnext){ ctgt=(rf()*2-1)*.0042f*(1+pos/4000.f); if(ctgt>.0065f)ctgt=.0065f; if(ctgt<-.0065f)ctgt=-.0065f; if(rf()<.25f)ctgt=0; cnext=pos+60+rf()*110; }
    curve+=(ctgt-curve)*.012f; hillo+=curve*spd*3;

    // Denge: ters sarkac. Direksiyon birakilirsa yatma yavasca buyur.
    float unst=.0009f+.00000022f*pos; if(unst>.0016f)unst=.0016f;
    if(tmr%80==0)gust=(rf()*2-1)*.00045f;
    if(grace||turbot){unst=0;gust=0;}
    if(hop<=0){ float a=st*lean; lv+=st*(a>0?.0034f*(1-.8f*a):.0052f)+lean*unst+gust; wob*=.95f; lv+=wob*sinf(tmr*.55f)*.012f; }
    else lv+=st*.0016f;
    lv*=zone==Z_YAGMUR?.925f:.90f; lean+=lv;
    if(st==0)lean*=zone==Z_YAGMUR?.985f:.975f;                                    // birakinca toparlar
    if(turbot)lean*=.95f;
    X+=(lean*6.6f-curve*spd*spd*.35f)/60.f*(.6f+spd/30.f);
    if(lean>1||lean<-1){ crash("DENGENİ KAYBETTİN"); if(!fall)lean*=.4f; else lean=lean>0?1:-1; }
    if(fabsf(X)>ROAD-.35f&&!turbot){ wob+=.022f; spd*=.996f; if(tmr%9==0)sfx(SFX_BLOCK); }
    if(fabsf(X)>ROAD+1.1f){ X=X>0?ROAD+.3f:-ROAD-.3f; if(turbot)lean=-lean*.5f; else {crash("KALDIRIMA ÇIKTIN"); X*=.8f;} }
    // ziplama ve havada donus
    if(in.pressed&B_X){ if(hop<=0){hv=.088f;hop=.001f;spins=0;bigair=0;sfx(SFX_JUMP);} else if(!spint){spint=24;sfx(SFX_THROW);} }
    if(spint>0&&--spint==0){ spins++;turbo+=20;pts(60*spins,spins>1?"ÇİFT DÖNÜŞ":"360!");sfx(SFX_COIN);task_hit(G_SPIN);live_event(CH_GOOD,6);if(chase)gap+=7; }
    if(hop>0){ hop+=hv;hv-=.0056f; if(hop<=0){hop=0;sfx(SFX_MOVE);burst(sx(),238,bigair?10:4,RGB(170,165,160)); if(bigair)shake=6;
            if(spint>0){spint=0;wob+=1.1f;lv+=(lean>=0?1:-1)*.05f;say="KÖTÜ İNİŞ!";sayt=50;drop_combo();sfx(SFX_HIT);} else wob+=fabsf(lean)*.3f; bigair=0; } }

    // bolgeler: yol surekli degisir
    if(!chase){
        if(!zone&&pos>znext){ do zone=rr(1,5); while(zone==zlast); zlast=zone;zend=pos+250;wave=0;say=ZN[zone];sayt=130;sfx(SFX_BELL);live_event(CH_TENSE,10); }
        if(zone&&pos>zend){ zone=0;znext=pos+130;pts(150,"BÖLGE GEÇİLDİ"); }
    }
    if(!task_on()&&tmr>tasknext){ static const int K[]={G_MAKAS,G_SPIN,G_SIMIT,G_SMASH,G_HOP}; int k=K[rnd()%(turbo>50?5:3)]; int g=k==G_MAKAS?3:k==G_SPIN?2:k==G_SIMIT?8:2; task_new(k,g,18,k==G_SMASH?800:500); tasknext=tmr+60*26; }
    { int r=task_take(); if(r){ scf+=r*mult();turbo=100;pop_add(240,120,C_KICK,"BAĞIŞ +%d",r*mult()); if(chase)gap+=15; } }

    if(pos>spawn)spawn_wave();
    for(int i=0;i<NO;i++)if(o[i].on){ Obj*q=o+i;
        q->z-=(spd-q->v)/60;
        if(q->on==2){ q->x+=q->vx;q->y+=q->vy;q->vy-=.012f; if(q->y<-.5f||q->z>FAR||q->z<1.4f)q->on=0; continue; }
        if(q->type==CAT)q->x+=(q->col&1?1:-1)*.012f;
        if(q->type==DOG&&q->z>PZ-1){ float d=X-q->x; q->x+=(d>.07f?.07f:d<-.07f?-.07f:d); }
        if(q->z<1.4f||q->z>FAR+45){q->on=0;continue;}
        float dz=fabsf(q->z-PZ),dx=fabsf(q->x-X); int t=q->type;
        if(hard_obj(t)){
            float tall=t==TRUCK?2.9f:t==DOLMUS?2.1f:t==BARR?.8f:1.35f;
            if(dz<hl(t)*.5f+.35f+(q->v<0?.2f:0)&&dx<hw(t)+.24f){
                if(hop>tall){ if(!q->seen){q->seen=1;turbo+=18;pts(120,"ÜSTÜNDEN!");sfx(SFX_WIN);task_hit(G_HOP);live_event(CH_GOOD,12);if(chase)gap+=8;} }
                else if(turbot){ q->on=2;q->v=spd+10;q->vy=.17f+rf()*.06f;q->vx=(q->x>=X?1:-1)*(.05f+rf()*.06f);shake=10;burst(sx(),200,18,C_YEL);pts(100,"UÇTU!");sfx(SFX_BIG);task_hit(G_SMASH);live_event(CH_GOOD,10); }
                else { crash(t==TAXI?"TAKSİYE ÇARPTIN":t==DOLMUS?"DOLMUŞA ÇARPTIN":t==TRUCK?"KAMYONA ÇARPTIN":t==BARR?"BARİYERE ÇARPTIN":"ARABAYA ÇARPTIN"); if(!fall&&inv)q->seen=1; }
            }
            else if(!q->seen&&q->z<PZ-.9f){ q->seen=1; if(t!=BARR&&dx<hw(t)+1.05f&&!inv&&!turbot&&hop<1){sc_makas++;if(sc_makas%4==1)SDER(SMAK);turbo+=15;pts(q->v<0?80:50,"MAKAS!");sfx(SFX_COIN);task_hit(G_MAKAS);live_event(CH_GOOD,8);if(chase)gap+=6;} }
        } else if(dz<hl(t)+.15f+(t==SIMIT?.25f:0)&&dx<hw(t)+(t==SIMIT?.45f:.22f)&&!q->seen){
            if(t==SIMIT){ if(hop<2){q->on=0;sc_simit++;turbo+=4;scf+=10*mult();combot=combo?270:0;sfx(SFX_EAT);burst(sx(),205,4,C_YEL);task_hit(G_SIMIT);if(chase)gap+=1;} }
            else if(t==HELMET){q->on=0;if(!helmet)helmet=1;say="KASK TAKILDI!";sayt=80;sfx(SFX_WIN);}
            else if(t==RAMP){ if(hop<.3f){q->seen=1;hop=.001f;hv=.172f;bigair=1;spins=0;spint=0;sfx(SFX_JUMP);sfx(SFX_THROW);if(tmr<2400)pop_add(sx(),190,C_KICK,"{X} DÖN!");} }
            else if(hop<=.05f&&!turbot){ q->seen=1;shake=8;if(chase)gap-=6;
                if(t==CAT||t==DOG){ wob+=.8f;lv+=(q->x>X?-1:1)*.05f;say=t==CAT?"KEDİYE DİKKAT!":"KÖPEK KAPTI!";sayt=60;sfx(SFX_SQUAWK); }
                else { float k=t==HOLE?1:.55f; wob+=k; lv+=(rf()<.5f?-1:1)*(.03f+spd*.0008f)*k; say=t==HOLE?"ÇUKUR!":"KASİS!";sayt=50;sfx(SFX_HIT); }
                drop_combo();live_event(CH_TENSE,5); }
            else if(t==DOG||t==HOLE){ q->seen=1;turbo+=6;pts(30,"ATLADIN");task_hit(G_HOP); }
        }
    }
    { static float once; if(turbo>once&&turbo<100)turbo+=(turbo-once)*(float)ekip_yuzde(E_SCO)/100.f; if(turbo>100)turbo=100; once=turbo; }
    if(chase){ gap-=(.044f+pos*.00002f)*zf(.6f,1.35f); if(turbot)gap+=.12f; if(gap>100)gap=100;
        if(gap<=0&&!fall){sc_why="GARSON YAKALADI";fall=110;sfx(SFX_BIG);sfx(SFX_LOSE);music(0);}
        else if(pos>=CHASE_M){ sfx(SFX_WIN);music(0);return WON; } }
    else { static int mile; int mk=sc_dist/500; if(mk<mile)mile=mk; if(mk>mile){mile=mk;static char mb[24];snprintf(mb,sizeof mb,"%d METRE!",mk*500);say=mb;sayt=90;sfx(SFX_WIN);live_event(CH_GOOD,20);} }
    if(wob>1.5f)wob=1.5f;
    return RUNNING;
}

// ---- Cizim ----
static u32 fog; static float fz;
static u32 F(u32 c){ int t=(int)((fz-28)*2.4f); return t<=0?c:mix(c,fog,t>190?190:t); }
static int bx,by; static float bs;
static void R(float x,float y,float w,float h,u32 c){ // metre cinsinden, y yukari
    int x0=(int)floorf(bx+x*bs),x1=(int)floorf(bx+(x+w)*bs),y0=(int)floorf(by-(y+h)*bs),y1=(int)floorf(by-y*bs);
    if(x1<=x0)x1=x0+1;
    if(y1<=y0)y1=y0+1;
    rect(x0,y0,x1-x0,y1-y0,F(c));
}
static float road_x(float z){ int y=HOR+(int)(VK/z); if(y>=H)y=H-1; if(y<=HOR)y=HOR+1; return rowx[y]; }
static void at(float x,float z){ fz=z;bs=SK/z;bx=(int)(road_x(z)+x*bs);by=HOR+(int)(VK/z); }
static void vehicle(const Obj*q){
    static const u32 CC[6]={RGB(208,58,58),RGB(228,230,236),RGB(60,96,190),RGB(60,62,74),RGB(70,150,110),RGB(170,176,190)};
    at(q->x,q->z); by-=(int)(q->y*bs); float w=hw(q->type); int br=(q->col+tmr/50)%7==0; u32 tl=q->v<0?RGB(255,250,205):br?RGB(255,60,50):RGB(150,24,30);
    rect_a((int)(bx-w*bs*1.05f),by-1,(int)(w*2.1f*bs),(int)(.12f*bs)+2,C_INK,120);
    R(-w+.08f,0,.3f,.4f,RGB(22,22,28));R(w-.38f,0,.3f,.4f,RGB(22,22,28));
    if(q->type<=CAR){ u32 c=q->type==TAXI?RGB(250,196,30):CC[q->col],d=mix(c,C_INK,70);
        R(-w,.28f,2*w,.68f,c);R(-w,.28f,2*w,.16f,d);R(-w+.16f,.94f,2*w-.32f,.52f,d);R(-w+.24f,.98f,2*w-.48f,.38f,RGB(110,160,196));R(-w+.24f,1.2f,2*w-.48f,.14f,RGB(170,210,235));
        R(-w,.66f,.34f,.18f,tl);R(w-.34f,.66f,.34f,.18f,tl);R(-.27f,.31f,.54f,.13f,C_WHITE);
        if(q->type==TAXI){R(-.3f,1.46f,.6f,.17f,RGB(255,236,150)); if(bs>17)text_c(bx,(int)(by-.86f*bs),"TAKSİ",C_INK,1);} }
    else if(q->type==DOLMUS){ u32 c=q->col&1?RGB(64,130,210):RGB(240,240,236); R(-w,.3f,2*w,1.95f,c);R(-w,.3f,2*w,.5f,RGB(40,70,140));R(-w+.14f,1.25f,2*w-.28f,.78f,RGB(110,160,196));R(-w+.14f,1.7f,2*w-.28f,.2f,RGB(170,210,235));
        R(-w+.04f,.85f,.24f,.3f,tl);R(w-.28f,.85f,.24f,.3f,tl); if(bs>14)text_c(bx,(int)(by-1.1f*bs),bs>21?"DOLMUŞ":"",C_YEL,1); }
    else { R(-w,.45f,2*w,2.7f,RGB(206,204,198));R(-w,.45f,2*w,.2f,RGB(90,90,100));R(-.03f,.7f,.06f,2.4f,RGB(150,148,146));R(-w,3.05f,2*w,.12f,RGB(240,240,236));R(-w,.48f,.3f,.2f,tl);R(w-.3f,.48f,.3f,.2f,tl);
        if(bs>16){text_c(bx,(int)(by-2.4f*bs),"NAKLİYAT",RGB(180,50,50),1);} }
}
static void small_obj(const Obj*q){
    at(q->x,q->z); int r=(int)(.6f*bs);
    if(q->type==HOLE){ oval(bx,by,r+1,(int)(.17f*bs)+1,F(RGB(120,116,122)));oval(bx,by,r,(int)(.13f*bs)+1,F(RGB(22,20,28))); }
    else if(q->type==BUMP){ for(int i=0;i<8;i++)R(-1.6f+i*.4f,0,.4f,.13f,i&1?RGB(30,30,34):RGB(250,205,40)); }
    else if(q->type==RAMP){ for(int i=0;i<6;i++)R(-1.25f+i*.03f,i*.13f,2.5f-i*.06f,.14f,i&1?RGB(255,150,40):RGB(255,205,70)); R(-.16f,.1f,.32f,.5f,C_WHITE);R(-.4f,.42f,.8f,.12f,C_WHITE);R(-1.25f,.76f,2.5f,.07f,C_WHITE); }
    else if(q->type==BARR){ R(-1.2f,0,.14f,.9f,RGB(120,124,140));R(1.06f,0,.14f,.9f,RGB(120,124,140)); for(int i=0;i<9;i++)R(-1.35f+i*.3f,.55f,.3f,.42f,i&1?C_WHITE:RGB(220,50,50)); R(-.3f,.97f,.28f,.22f,(tmr/8&1)?RGB(60,110,255):RGB(30,40,110));R(.02f,.97f,.28f,.22f,(tmr/8&1)?RGB(120,20,30):RGB(255,60,60)); }
    else if(q->type==CAT||q->type==DOG){ if(q->type==DOG)bs*=1.7f; u32 c=q->type==DOG?(q->col&1?RGB(150,104,62):RGB(196,168,120)):q->col&2?RGB(230,140,60):RGB(90,90,100); float d=q->col&1?1:-1; float s=(tmr/6&1)*.05f; R(-.28f,.14f,.56f,.22f,c);R(-.24f+s,0,.08f,.16f,c);R(.16f-s,0,.08f,.16f,c);R(d>0?.2f:-.42f,.28f,.22f,.22f,c);R(d>0?.2f:-.42f,.48f,.07f,.08f,c);R(d>0?.35f:-.27f,.48f,.07f,.08f,c);R(d>0?-.36f:.28f,.3f,.08f,.3f,c); }
    else if(q->type==SIMIT){ int Y=by-(int)(.62f*bs)-(int)(sinf(tmr*.1f+q->z)*.06f*bs),k=(int)(.34f*bs); if(k<1)k=1; disc(bx,Y,k,F(RGB(150,86,32)));disc(bx,Y,k*3/4,F(RGB(214,140,60)));if(k>2)disc(bx,Y,k*2/5,F(RGB(92,90,102))); }
    else { int b=(int)(sinf(tmr*.1f)*.08f*bs); by-=b; R(-.34f,.5f,.68f,.4f,RGB(230,60,60));R(-.26f,.86f,.52f,.12f,RGB(230,60,60));R(-.34f,.62f,.68f,.08f,C_WHITE);R(-.45f,.4f,.9f,.03f,C_YEL); }
}
static uint32_t hsh(uint32_t a){ a*=2654435761u;a^=a>>15;a*=2246822519u;return a^(a>>13); }
static void scenery(int k,float z,int night){
    for(int sd=-1;sd<=1;sd+=2){
        uint32_t h=hsh((uint32_t)(k*2+(sd>0)));
        static const u32 BC[6]={RGB(214,150,110),RGB(186,96,82),RGB(224,200,150),RGB(150,170,180),RGB(200,120,140),RGB(168,150,190)};
        if(h%7<4){ u32 c=BC[(h>>4)%6]; if(night)c=mix(c,C_INK,130); float w=6.5f,ht=6+(h>>8)%7,x0=sd>0?8.6f:-8.6f-w; at(0,z);
            R(x0,0,w,ht,c);R(sd>0?x0:x0+w-.35f,0,.35f,ht,mix(c,C_INK,80));R(x0-.15f,ht,w+.3f,.35f,mix(c,C_INK,60));
            if(bs>3){ for(int f=0;f<(int)((ht-3)/2.2f);f++)for(int q=0;q<3;q++){ int lit=(hsh(h+f*5+q)&3)==0; R(x0+.8f+q*1.9f,3.4f+f*2.2f,1,1.3f,night?(lit?RGB(255,220,120):RGB(40,44,70)):RGB(96,130,160)); }
                R(x0+.5f,0,w-1,2.2f,night?RGB(255,226,150):RGB(120,160,180)); for(int i=0;i<6;i++)R(x0+.3f+i*1.0f,2.3f,1.0f,.55f,i&1?C_WHITE:(h>>12&1)?RGB(200,50,50):RGB(40,130,90)); } }
        else if(h%7<6){ at(sd*8.4f,z); R(-.15f,0,.3f,1.6f,RGB(96,64,44)); int r=(int)(1.3f*bs); disc(bx,by-(int)(2.6f*bs),r,F(night?RGB(24,60,44):RGB(52,128,66)));disc(bx-r/3,by-(int)(2.9f*bs),r*2/3,F(night?RGB(34,76,54):RGB(80,160,84))); }
        else { at(sd*8.0f,z); R(-.8f,0,1.6f,1.1f,RGB(200,40,40));R(-.8f,.8f,1.6f,.14f,C_WHITE);R(-.9f,2.1f,1.8f,.3f,RGB(230,60,60));R(-.85f,1.1f,.06f,1,C_WHITE);R(.79f,1.1f,.06f,1,C_WHITE);R(-.5f,1.1f,1,.3f,RGB(214,140,60)); if(bs>16)text_c(bx,(int)(by-.65f*bs),"SİMİT",C_YEL,1); }
        if(k%4==0){ at(sd*6.9f,z); R(-.06f,0,.12f,5,RGB(90,92,104));R(sd>0?-1.2f:0,4.9f,1.2f,.1f,RGB(90,92,104));R(sd>0?-1.3f:.9f,4.75f,.4f,.14f,night?RGB(255,240,170):C_WHITE); }
    }
}
static void skyline(int off,u32 c,u32 c2){
    for(int x=-40;x<W+40;x++){ int u=x+off; uint32_t h=hsh((uint32_t)((u+40000)/13)); rect(x,HOR-8-(int)(h%15),1,30,c2); }
    int p=((-off)%760+760)%760-140;
    for(int r=0;r<2;r++,p-=760){                               // cami, kule, kopru
        oval(p+60,HOR-12,22,17,c);rect(p+36,HOR-12,49,14,c);rect(p+59,HOR-34,2,7,c);
        for(int i=0;i<4;i++){ int m=p+22+i*25; if(i==1)m=p+30; if(i==2)m=p+89; if(i==3)m=p+97; rect(m,HOR-42,3,44,c);rect(m-1,HOR-32,5,1,c);rect(m+1,HOR-47,1,5,c); }
        rect(p+250,HOR-36,12,38,c);for(int i=0;i<9;i++)rect(p+248+i,HOR-37-i,16-2*i,1,c);rect(p+248,HOR-30,16,2,c);
        for(int i=0;i<180;i++){ float t=(i-90)/90.f; int y=HOR-34+(int)((1-t*t)*24); px(p+400+i,y,c); if(i%8==0)line(p+400+i,y,p+400+i,HOR-9,c); }
        rect(p+398,HOR-40,4,42,c);rect(p+579,HOR-40,4,42,c);rect(p+340,HOR-9,302,2,c);
    }
}
static float sh; static int hx,hy,ho; static u32 rim=C_INK; static float sq=1;
static void S(float x,float y,float w,float h,u32 c){          // egik cizilen surucu, piksel, y yukari
    int n=(int)h; for(int i=0;i<n;i++){ float yy=y+i; int q=(int)(hx+(sq<0?x+w:x)*sq+sh*yy),Y=hy-(int)(yy*(1-fabsf(sh)*.22f)); if(ho)rect(q-1,Y-1,(int)(w*fabsf(sq)+.5f)+2,3,rim); else rect(q,Y,(int)(w*fabsf(sq)+.5f),1,c); }
}
static void rider(void){
    int gx=(int)(road_x(PZ)+X*SK/PZ),gy=HOR+(int)(VK/PZ)+3; Look k=genc();
    if(fall){ int t=130-fall; int up=t<40?(int)(sinf(t*.0785f)*34):0; int sd=lean>=0?1:-1; oval(gx+sd*t/3,gy,20,4,RGB(40,38,48));
        rect(gx-24,gy-6,44,4,RGB(64,66,78));rect(gx-24,gy-6,44,1,RGB(112,114,128));disc(gx-22,gy-4,5,C_INK);disc(gx+20,gy-4,5,C_INK);disc(gx-22,gy-4,2,RGB(112,114,128));disc(gx+20,gy-4,2,RGB(112,114,128));
        person(gx+sd*(t<60?t:60)/2,gy-6-up,2,sd,P_FALL,T,k); if(t>45)for(int i=0;i<3;i++){float a=T*.1f+i*2.1f;disc(gx+sd*56+(int)(cosf(a)*16),gy-42+(int)(sinf(a)*5),2,C_YEL);} return; }
    if(inv&&(T/4&1))return;
    sq=spint?cosf((24-spint)*.2618f):1; if(sq>-.12f&&sq<.12f)sq=.12f;
    if(turbot)for(int i=0;i<9;i++){ int r=8-i/2; disc(gx-10+rr(0,20),gy-(int)(hop*38)+2+i*3,r>2?r:2,i<3?RGB(255,240,150):i<6?RGB(255,170,40):RGB(240,80,30)); }
    oval(gx,gy,hop>1.6f?6:(int)(13-hop*4),3,RGB(44,42,52));
    hx=gx;hy=gy-(int)(hop*38);sh=lean*.72f;
    static const u32 SR[]={RGB(64,66,78),RGB(40,90,170),RGB(200,90,30),RGB(214,160,36)};
    int tank=k.fit==FIT_TANK,pale=k.fit==FIT_BATIK; u32 d=!sv.renk&&(k.fit==FIT_TEE||tank)?RGB(27,27,35):mix(k.shirt,C_INK,70),lt=mix(k.shirt,C_WHITE,38),hl=mix(k.hair,C_WHITE,46),M=SR[sv.ekip[E_SCO]],ML=mix(M,C_WHITE,70),sk=mix(k.skin,RGB(120,50,40),60);
    for(ho=1;ho>=0;ho--){
        S(-2,30,4,8,M);S(-23,36,46,3,M);S(-25,35,6,5,RGB(34,34,42));S(19,35,6,5,RGB(34,34,42));   // gidon
        S(-4,0,8,11,RGB(24,24,30));S(-11,8,22,4,M);S(-11,11,22,1,ML);S(-3,8,6,2,RGB(255,50,50));    // kalin teker, tabla, stop
        S(-9,12,8,17,mix(k.pants,C_INK,90));S(1,12,8,17,k.pants);S(-10,11,9,3,k.shoe);S(1,11,9,3,k.shoe);
        S(-12,27,24,21,k.shirt);S(-12,27,5,21,d);S(9,30,3,14,lt);                                // govde
        S(-17,40,6,7,tank?sk:d);S(11,40,6,7,tank?k.skin:lt);S(-20,36,6,5,sk);S(14,36,6,5,k.skin);                     // kisa kol + on kol
        S(-4,47,8,3,sk);S(-8,49,16,4,k.skin);
        { u32 hr=k.aks==3?RGB(200,40,50):k.aks==4?RGB(70,90,150):k.aks==9?C_WHITE:k.sacm==3?k.skin:k.hair; if(!helmet&&k.sacm==2)S(-10,40,20,14,k.hair); if(!helmet&&k.sacm==4)S(-4,66,8,5,k.hair); S(-9,51,18,13,helmet?RGB(230,60,60):hr);S(-6,64,12,2,helmet?RGB(230,60,60):hr); }
        if(helmet)S(-9,55,18,2,C_WHITE); else if(k.sacm!=3&&!SAPKA(k.aks)){S(-10,54,1,7,k.hair);S(9,55,1,7,k.hair);}
        if(!ho&&k.fit==FIT_HAWAII)for(int i=0;i<9;i++){int fx=-10+(i*7)%19,fy=29+(i*5)%17;S(fx,fy,3,3,i&1?RGB(255,150,60):C_YEL);S(fx+1,fy+1,1,1,C_WHITE);}
        if(!ho&&pale)for(int i=0;i<8;i++){S(-11+i*2,29+i*2,4,1,RGB(232,120,130));S(-5+i*2,28+i*2,4,1,RGB(130,160,220));}
        if(!ho){ if(!helmet&&k.sacm!=3&&!SAPKA(k.aks)){S(-5,64,4,1,hl);S(2,62,5,1,hl);S(-7,59,4,1,hl);S(-1,57,4,1,hl);S(4,55,4,1,hl);S(-6,53,3,1,hl);}
            if(k.fit==FIT_PIJAMA)for(int i=0;i<5;i++)S(-10+i*5,27,1,21,lt); if(k.fit==FIT_FORMA)S(-12,34,24,6,C_WHITE); if(k.fit==FIT_ESOFMAN){S(-12,27,1,21,C_WHITE);S(11,27,1,21,C_WHITE);} if(k.fit==FIT_BORNOZ)S(-12,31,24,3,RGB(150,140,176));
            if(k.fit<=FIT_TANK){ static const uint8_t LG[5][2]={{7,5},{4,5},{6,5},{4,5},{7,2}}; for(int r=0;r<5;r++)for(int g=0;g<2;g++)for(int b=0;b<3;b++)if(LG[r][g]>>(2-b)&1)S(-4+g*4+b,42-r,1,1,pale?C_INK:C_WHITE); } }
    }
}
void scooter_draw(void){
    static const u32 SK0[4]={RGB(84,166,232),RGB(92,66,140),RGB(12,14,40),RGB(120,110,190)},SK1[4]={RGB(200,232,246),RGB(255,150,96),RGB(46,44,96),RGB(255,196,150)};
    float ph=pos/700.f; int a=(int)ph&3,b=(a+1)&3; float ft=ph-floorf(ph); int t=ft<.7f?0:(int)((ft-.7f)/.3f*255);
    u32 s0=mix(SK0[a],SK0[b],t),s1=mix(SK1[a],SK1[b],t); int night=(a==2&&t<150)||(a==1&&t>150); fog=s1; rim=night?RGB(150,160,200):C_INK;
    grad(17,HOR+2,s0,s1);
    int off=(int)(hillo*60);
    if(night){ for(int i=0;i<50;i++){uint32_t h=hsh(i+7);px((int)(h%W),20+(int)((h>>12)%60),C_WHITE);} disc(300,46,11,RGB(250,244,214));disc(305,43,10,mix(s0,s1,90)); }
    else disc(((330-off/3)%600+600)%600-40,a==0?44:78,a==0?11:16,a==0?RGB(255,240,170):RGB(255,214,130));
    skyline(off,mix(s1,C_INK,night?170:110),mix(s1,s0,140));
    // yol
    { float dx=0,ddx=0,pz=VK/(H-1-HOR); for(int y=H-1;y>HOR;y--){ float z=VK/(y-HOR); if(z>FAR+20)z=FAR+20; float dz=z-pz;pz=z; ddx+=curve*dz;dx+=ddx*dz; rowx[y]=240+(dx-X*.62f)*SK/z; }
      rowx[HOR]=rowx[HOR+1]; }
    int shk=wob>.25f&&!fall?((tmr/2&1)?1:-1):0;
    for(int y=HOR+1;y<H;y++){ float z=VK/(y-HOR),m=SK/z,c=rowx[y]+shk; float wz=pos+z; int s=(int)(wz/3)&1; fz=z;
        u32 g=night?(s?RGB(38,46,62):RGB(34,42,56)):s?RGB(172,164,152):RGB(162,154,142), rd=night?(s?RGB(46,46,58):RGB(43,43,54)):s?RGB(94,92,104):RGB(89,87,99);
        rect(0,y,W,1,F(g)); int rw=(int)(ROAD*m);
        rect((int)c-rw-(int)(.45f*m)-1,y,2*(rw+(int)(.45f*m)+1),1,F(((int)(wz/1.5f)&1)?RGB(236,190,50):RGB(50,48,54)));
        rect((int)c-rw,y,2*rw,1,F(rd));
        if(z>FAR)continue;
        int lw=(int)(.13f*m); if(lw<1)lw=1; if(((int)(wz/2.5f)&1))for(int l=-1;l<=1;l++)rect((int)(c+l*3*m)-lw/2,y,lw,1,F(C_WHITE));
    }
    // nesneler uzaktan yakina
    int k1=(int)((pos+FAR)/8),k0=(int)(pos/8)+1; int ord[NO],n=0;
    for(int i=0;i<NO;i++)if(o[i].on&&o[i].z<FAR){ int j=n++; while(j>0&&o[ord[j-1]].z<o[i].z){ord[j]=ord[j-1];j--;} ord[j]=i; }
    int u=0,drawn=0;
    for(int k=k1;k>=k0-1;k--){ float z=k*8-pos; float zn=z;
        while(u<n&&o[ord[u]].z>zn){ Obj*q=o+ord[u++]; if(!drawn&&q->z<PZ){rider();drawn=1;} if(q->type<=TRUCK)vehicle(q); else small_obj(q); }
        if(z>2.6f){ if(!drawn&&z<PZ){rider();drawn=1;} scenery(k,z,night); } }
    while(u<n){ Obj*q=o+ord[u++]; if(!drawn&&q->z<PZ){rider();drawn=1;} if(q->type<=TRUCK)vehicle(q); else small_obj(q); }
    if(!drawn)rider();
    fz=0;
    if(zone==Z_YAGMUR){ rect_a(0,17,W,H-17,RGB(40,52,84),70); for(int i=0;i<70;i++){int a=(int)(hsh(i*7+1)%W),b=(int)((hsh(i*13+5)+(uint32_t)tmr*11)%(H-17)); line(a,17+b,a-2,17+b+7,RGB(170,196,230));} }
    if(zone==Z_POLIS&&(tmr/10&1)){ rect_a(0,17,8,H-17,RGB(60,110,255),150);rect_a(W-8,17,8,H-17,RGB(255,50,60),150); }
    if((spd>21||turbot)&&!fall)for(int i=0;i<(turbot?22:(int)(spd-19));i++){ float a=rf()*6.28f,r=120+rf()*60,l=turbot?46:18; line(240+(int)(cosf(a)*r*1.5f),130+(int)(sinf(a)*r),240+(int)(cosf(a)*(r+l)*1.5f),130+(int)(sinf(a)*(r+l)),turbot?RGB(255,220,140):RGB(214,222,236)); }
    if(chase&&!fall&&gap<48){ float t=(48-gap)/48; int gxx=sx()+(X>0?-92:92),yy=H+78-(int)(t*86); Look g={RGB(232,178,140),RGB(30,26,32),RGB(140,34,48),RGB(30,30,40),RGB(20,20,26),F_WAITER,0};
        person(gxx,yy-10+(tmr/4&1),3,X>0?1:-1,P_STAND,T,g); rect(gxx-26,yy-32,52,8,RGB(60,62,74));rect(gxx-8,yy-24,16,30,RGB(180,40,50));disc(gxx,yy-20,6,RGB(255,244,190)); if(tmr/30&1)text_c(gxx,yy-112<140?140:yy-112,"HESAP!",C_RED,1); }
    // gostergeler
    char tx[48]; rect_a(4,20,128,44,C_INK,120);rect_a(W-112,20,108,44,C_INK,120);
    snprintf(tx,sizeof tx,"%d",sc_score);text(9,25,tx,C_WHITE,2);
    if(chase)snprintf(tx,sizeof tx,"KURTULUŞA %d M",CHASE_M-sc_dist>0?CHASE_M-sc_dist:0); else snprintf(tx,sizeof tx,"%d M  REKOR %d",sc_dist,sv.bestscore);
    text(9,46,tx,!chase&&sc_score>sv.bestscore&&sv.bestscore?C_KICK:C_WHITE,1);
    snprintf(tx,sizeof tx,"%d KM/S",(int)(spd*3.6f));text_r(W-9,25,tx,C_WHITE,1); snprintf(tx,sizeof tx,"SİMİT %d",sc_simit);text_r(W-9,38,tx,C_YEL,1);
    if(helmet)text_r(W-9,51,helmet>1?"KASK x2":"KASK VAR",C_RED,1);
    if(mult()>1){ int m=mult(),z=3; rect_a(W-64,68,60,38,C_INK,170); snprintf(tx,sizeof tx,"X%d",m);text_c(W-34,72,tx,m>5?RGB(255,110,190):m>3?C_YEL:C_WHITE,z); rect(W-60,72+z*7+5,52,4,C_INK);rect(W-59,73+z*7+5,combot*50/270,2,C_KICK); }
    task_draw(4,68);
    { int m=(int)(lean*56); rect_a(180,256,120,10,C_INK,190);rect(180,256,22,10,RGB(150,40,48));rect(278,256,22,10,RGB(150,40,48));rect(202,256,20,10,RGB(170,130,40));rect(258,256,20,10,RGB(170,130,40));rect(222,256,36,10,RGB(50,130,70));frame(179,255,122,12,C_WHITE);rect(238+m,253,4,16,C_WHITE);frame(237+m,252,6,18,C_INK); }
    { float f=turbot?turbot/2.5f:turbo; rect(W-112,256,106,10,C_INK);rect(W-111,257,(int)(f*1.04f),8,turbo>=100||turbot?((tmr/5&1)?C_YEL:RGB(255,140,40)):RGB(70,150,230));frame(W-112,256,106,10,C_WHITE); text_c(W-59,244,turbo>=100?"{O} TURBO!":"TURBO",turbo>=100?C_YEL:C_WHITE,1); }
    if(chase){ int f=(int)(gap*1.6f); rect(158,24,164,10,C_INK);rect(160,26,f>160?160:f<0?0:f,6,gap<30?C_RED:gap<60?C_YEL:C_GRN);text_c(240,38,"GARSONLA ARANDAKİ MESAFE",C_WHITE,1); }
    if(tmr<480&&!fall)text(8,258,"{X} ZIPLA, HAVADA DÖN",C_WHITE,1);
    fx_draw();
    if(sayt>0&&!fall){ int n=text_w(say,2); rect_a(240-n/2-8,96,n+16,26,C_INK,170);text_c(240,102,say,C_YEL,2); }
    if(fall){ int w2=text_w(sc_why,2);rect_a(240-w2/2-8,94,w2+16,26,C_INK,210);text_c(240,101,sc_why,C_RED,2); }
    live_bar();
}
