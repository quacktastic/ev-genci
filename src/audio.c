// Kucuk bir sentezleyici: 6 efekt sesi + 3 kanalli muzik. Ses dosyasi gerekmez.
#include "core.h"
#include <stdio.h>
#include <math.h>
#include <string.h>
#define SR 48000
typedef struct { int type; float f,slide,ph,vol,dec; int left,delay; } Voice;   // type 0 kare, 1 gurultu, 2 ucgen
static Voice v[8];
static volatile int q[16],qw; static int qr;
static volatile int want; static int cur,step,tick; 
static uint32_t ns=0x1234567;
static float noise(void){ ns^=ns<<13;ns^=ns>>17;ns^=ns<<5; return (int32_t)ns/2147483648.f; }

void sfx(int id){ q[qw&15]=id; qw++; }
void music(int s){ want=s; }

// ---- Dosyadan menu muzigi: 48 kHz mono 16 bit WAV, calarken diskten okunur ----
#ifdef __vita__
#define MENU_WAV "ux0:data/evgenci/menu.wav","app0:muzik/menu.wav"
#else
#define MENU_WAV "muzik/menu.wav"
#endif
static FILE*song; static long s0,slen,spos; static int stried,sn,si; static int16_t sb[1024];
static unsigned le(const uint8_t*p,int n){ unsigned v=0; for(int i=n-1;i>=0;i--)v=v<<8|p[i]; return v; }
static void song_open(void){
    static const char*const P[]={MENU_WAV}; uint8_t h[24]; stried=1;
    for(unsigned i=0;i<sizeof P/sizeof*P&&!song;i++){
        FILE*f=fopen(P[i],"rb"); int ok=0; if(!f)continue;
        if(fread(h,1,12,f)==12&&!memcmp(h,"RIFF",4)&&!memcmp(h+8,"WAVE",4))
            while(fread(h,1,8,f)==8){ unsigned n=le(h+4,4);
                if(!memcmp(h,"data",4)){ if(ok&&n>=9600){s0=ftell(f);slen=(long)(n/2);song=f;} break; }
                if(!memcmp(h,"fmt ",4)&&n>=16&&n<4096){ uint8_t q[16]; if(fread(q,1,16,f)!=16)break; ok=le(q,2)==1&&le(q+2,2)==1&&le(q+4,4)==SR&&le(q+14,2)==16; n-=16; }
                if(fseek(f,(long)(n+(n&1)),SEEK_CUR))break; }
        if(!song)fclose(f);
    }
}
static float song_next(void){
    if(si>=sn){ long k=slen-spos; if(k<=0){fseek(song,s0,SEEK_SET);spos=0;k=slen;} if(k>1024)k=1024;
        sn=(int)fread(sb,2,(size_t)k,song);si=0; if(sn<=0){sn=0;spos=slen;return 0;} spos+=sn; }
    long at=spos-sn+si,e=slen-at; float g=at<2400?at/2400.f:e<2400?e/2400.f:1;      // dongu ekinde tik sesi olmasin
    return sb[si++]/32768.f*g;
}

static void add(int type,float f,float f2,float sec,float vol,float delay){
    int b=0; for(int i=0;i<8;i++){ if(v[i].left<=0){b=i;break;} if(v[i].left<v[b].left)b=i; }
    int n=(int)(sec*SR); v[b]=(Voice){type,f,(f2-f)/n,0,vol,vol/n,n,(int)(delay*SR)};
}
static void fire(int id){
    if(id>=64){ float f=440.f*powf(2.f,(id-64-69)/12.f); add(0,f,f,.55f,.13f,0);add(2,f*2,f*2,.30f,.16f,0);add(1,0,0,.02f,.12f,0);return; }
    switch(id){
    case SFX_MOVE: add(0,520,520,.04f,.12f,0);break;
    case SFX_OK:   add(0,520,520,.06f,.16f,0);add(0,780,780,.10f,.16f,.06f);break;
    case SFX_HIT:  add(1,0,0,.07f,.4f,0);add(2,190,70,.10f,.6f,0);break;
    case SFX_BIG:  add(1,0,0,.18f,.5f,0);add(2,150,35,.28f,.8f,0);break;
    case SFX_BLOCK:add(1,0,0,.04f,.25f,0);add(0,240,200,.05f,.12f,0);break;
    case SFX_EAT:  add(0,440,700,.05f,.16f,0);add(0,660,990,.07f,.16f,.05f);break;
    case SFX_BAD:  add(0,220,90,.28f,.22f,0);break;
    case SFX_JUMP: add(0,240,620,.13f,.14f,0);break;
    case SFX_THROW:add(1,0,0,.06f,.14f,0);add(2,700,300,.08f,.2f,0);break;
    case SFX_SQUAWK:add(0,950,420,.11f,.14f,0);add(0,800,300,.13f,.14f,.10f);break;
    case SFX_WIN:  add(0,523,523,.12f,.18f,0);add(0,659,659,.12f,.18f,.12f);add(0,784,784,.12f,.18f,.24f);add(0,1047,1047,.4f,.18f,.36f);break;
    case SFX_LOSE: add(0,392,392,.18f,.16f,0);add(0,311,311,.18f,.16f,.18f);add(0,220,160,.5f,.16f,.36f);break;
    case SFX_BELL: add(2,1250,1250,.7f,.5f,0);add(2,1880,1880,.5f,.25f,0);break;
    case SFX_COIN: add(0,988,988,.05f,.13f,0);add(0,1319,1319,.14f,.13f,.05f);break;
    }
}
// ---- Ozgun muzikler ----
// Ezgi yazimi: her karakter bir adim (16'lik). 0-9,a-z: koke gore yarim ses, '.': uzat, '-': sus.
// Akor: kok + m/M, olcu basina bir tane. Davul: D dum, t tek, k ka, s el cirpma, h zil.
typedef struct { const char*ad; int spb; float step; int root; float lead,duty; int ussak; const char*order; struct{const char*n,*ch;} sec[3]; const char*bass,*drum,*fill; float arp; } Song;
static const Song SONGS[8]={
 {"sofra",18,.082f,69,.105f,.36f,0,"AABBAC",                                    // 9/8 roman havasi, hicaz
  {{"0.1.4.5.7...5.4.1." "4...5.4.1.4.1.0..." "7.8.7.5.8...7.5.4." "5.4.1.4.0.....-...","0M0M5m0M"},
   {"c...c.a.8.a.8.7..." "a...8.7.5.7.5.4..." "8.7.5.7.4.5.1.4.1." "0.1.4.1.0.....-...","5m0M1M0M"},
   {"0-0-4-4-7-..5-4---" "1-1-5-5-8-..7-5---" "7.8.7.5.4.5.4.1.4." "1.0...0...0-0-0---","0M1M1M0M"}},
  "0...7...0...7...0.","D...t.k.D.t.t...k.","D.t.t.k.D.t.ssttss",.022f},
 {"scooter",16,.1136f,64,.095f,.25f,0,"CAABBCAB",                              // 132 bpm, kurdi
  {{"c.....a.c.d.c..." "a.....8.7......." "8.....7.8.a.8..." "7.5.3.5.7.......","0mam8M0m"},
   {"f...f.d.c.d.f..." "h...f.d.c......." "d...d.c.a.8.a..." "c.......7.8.a.b.","8M0mam0m"},
   {"0.7.c.7.3.7.c.f." "1.8.d.8.5.8.d.h." "3.8.f.8.c.8.f.k." "0.7.c.7.3.7.c...","0m1M8M0m"}},
  "0.c.0.c.0.c.0.cc","D.h.s.hkD.hks.ht","D.h.s.hkDtktssss",.040f},
 {"gizli",16,.150f,62,.085f,.5f,0,"AABA",                                        // parmak ucunda hicaz
  {{"0--14--54-1-0---" "0--14--5457-8---" "8--75--45-4-1---" "4-1-0-------0-0-","0M0M1M0M"},
   {"c---a---8---7---" "5-4-1---4-1-0---" "7--87--54--54--1" "0-------0---0---","0M1M0M0M"},
   {"----------------" "----------------" "----------------" "----------------","0M0M0M0M"}},
  "0---7---0---7-6-","t...h...t.k.h.h.","t...h...t.k.t.tk",0},
 {"kovalamaca",16,.0987f,69,.105f,.19f,1,"AABBAC",                               // 152 bpm halay, ussak
  {{"0.1.3.1.0.1.3.5." "3.1.0.1.3......." "5.5.7.5.3.5.7.8." "7.5.3.1.0.......","0m0mam0m"},
   {"c.c.a.c.f.c.a.8." "a.a.8.a.7......." "8.8.7.8.a.8.7.5." "7.5.3.1.0.......","0m3M8M0m"},
   {"0357035703570357" "358a358a358a358a" "58ac58ac58ac58ac" "cac8a878757353.0","0m3M5m0m"}},
  "0.0.7.0.0.0.a.7.","D.tkD.t.D.tkD.ts","DtktDtktDtDtssss",.028f},
 {"menu",16,.1293f,69,.100f,.22f,1,"AABBACBB",                                   // 116 bpm agir halay, ussak
  {{"7...7.8.7.5.3.5." "7.....5.3.1.0..." "3...3.5.3.1.0.1." "3.1.0.......-...","0m0mam0m"},
   {"c...c.a.8.a.c..." "a.8.7.......7.8." "a...a.8.7.5.7..." "8.7.5.3.5.7.....","8M0m3M0m"},
   {"0.3.5.7.a.7.5.3." "5.8.a.c.a.8.5.3." "3.5.7.a.c.a.7.5." "7.5.3.1.0.......","0m5m3M0m"}},
  "0...0.7.c...7.0.","D..tD.t.D..tD.tk","D..tD.t.DtDtssss",.034f},
 {"yayin",16,.1071f,67,.095f,.30f,1,"AABACBAC",                                  // 140 bpm oynak yayin havasi, ussak
  {{"0.0.3.5.7.7.5.3." "5.5.3.1.0...-.0." "3.3.5.7.8.7.5.7." "5.3.1.3.0...-...","0m0m3M0m"},
   {"c.c.a.8.7...7.8." "a.a.8.7.5...5.7." "8.8.7.5.3.5.7.5." "3.1.0.1.0...-...","0m5m8M0m"},
   {"7-7-7-5-7-8-7---" "5-5-5-3-5-7-5---" "3-3-5-7-8-a-c-a-" "7-5-3-1-0---0---","0m5m8M0m"}},
  "0..07.0.0..0c.7.","D.stD.s.D.stDtsk","D.stD.s.DtDtssss",.036f},
 {"oda",16,.1200f,57,.085f,.50f,0,"AABACA",                                     // 125 bpm diss altyapisi, hicaz
  {{"0---0-1-4---1-0-" "0---0-1-5-4-1---" "7---7-8-7-5-4---" "4-5-4-1-0-------","0m0m5m0m"},
   {"c---c-b-8---7---" "8-7-5---4-5-7---" "8---7-5-4---5-4-" "1-4-1---0-------","0m1M1M0m"},
   {"----------------" "0-0-----1-0-----" "----------------" "7-5-4-1-0-------","0m0m0m0m"}},
  "0..0..7.0...a.c.","D.h.s.hDh.D.s.hh","D.h.s.hDs.D.stss",.018f},
 {"onegle",16,.1210f,60,.090f,.38f,0,"AABACB",                                   // 124 bpm, zipir
  {{"0-0-4-7-9-7-4-0-" "5-5-9-c-9-7-5---" "7-7-b-e-b-9-7-b-" "c---7---4---0---","0M5M7M0M"},
   {"9-9-c-9-7-4-7---" "9-9-c-e-c-9-7---" "5-9-c-9-5-9-c-9-" "b-9-7-5-7-------","9m9m5M7M"},
   {"c-c---7-7---4-4-" "5---9---c---9---" "7-7---b-b---e-e-" "c-7-4-0---------","0M5M7M0M"}},
  "0..0..c.0..7..c.","D.h.s.hhD.D.s.h.","D.h.s.h.D.stssss",.034f}};
static float hz(float n){ return 440.f*powf(2.f,(n-69)/12); }
static int val(char c){ return c>='0'&&c<='9'?c-'0':c>='a'&&c<='z'?c-'a'+10:-1; }
static float pitch(const Song*g,int n){ float c=g->ussak&&n%12==1?.45f:0; return hz(g->root+n+c); }  // ussak ikinci: ceyrek ses civari

static float lf,lt,le_,lg,lage,lp1,bf,be,af[3],ae,kf,ke,te,se,he,hp; static float dl[16384]; static int dp,dn; static float ph[4];
static void song_reset(void){ step=0;tick=0;le_=be=ae=ke=te=se=he=0;lg=0;lt=0;lp1=0; memset(dl,0,sizeof dl); }
static void song_step(const Song*g){
    int bar=step/g->spb,st=step%g->spb,no=(int)strlen(g->order),sc=(bar/4)%no,b=bar&3,q=g->order[sc]-'A';
    const char c=g->sec[q].n[b*g->spb+st]; int n=val(c);
    if(n>=0){ float f=pitch(g,n); if(le_<.05f||lt<=0)lf=f*.97f; lt=f; le_=1;lg=1;lage=0; } else if(c=='-')lg=0;
    int r=val(g->sec[q].ch[b*2]),mj=g->sec[q].ch[b*2+1]=='M';
    int k=val(g->bass[st]); if(k>=0){ int m=r+k; if(r>6)m-=12; bf=hz(g->root-24+m);be=1; }
    if(st%2==0){ int iv[3]={0,mj?4:3,7}; for(int i=0;i<3;i++)af[i]=hz(g->root-12+(r>6?r-12:r)+iv[i]); ae=(st&3)==2?1:.45f; }
    char d=(b==3?g->fill:g->drum)[st];
    if(d=='D'){kf=165;ke=1;} else if(d=='t')te=1; else if(d=='k')te=.45f; else if(d=='s')se=1; else if(d=='h')he=1;
    step++;
}
static float saw_pulse(float p,float d){ return p<d?1-d:-d; }        // DC'siz kare dalga
static float song_sample(const Song*g){
    if(tick--<=0){ tick=(int)(g->step*SR); dn=tick*3; if(dn>16383)dn=16383; song_step(g); }
    float s=0; lage+=1.f/SR;
    lf+=(lt-lf)*.0018f;                                                 // zurna gibi kaydirma + titreme
    float vib=lage>.13f?1+.0065f*sinf(lage*36.f):1;
    ph[0]+=lf*vib/SR; ph[0]-=(int)ph[0];
    le_*=lg>0?.999985f:.9985f;
    float L=saw_pulse(ph[0],g->duty)*le_*g->lead*1.5f; lp1+=(L-lp1)*.42f; L=lp1;
    float e=dl[(dp-dn)&16383]; dl[dp&16383]=L+e*.28f; dp++; s+=L+e*.32f;
    ph[1]+=bf/SR;ph[1]-=(int)ph[1]; s+=((ph[1]<.5f?4*ph[1]-1:3-4*ph[1])*.8f+(ph[1]<.5f?.2f:-.2f))*be*.21f; be*=.99988f;
    if(g->arp>0){ int i=(tick/420)%3; ph[2]+=af[i]/SR;ph[2]-=(int)ph[2]; s+=saw_pulse(ph[2],.5f)*ae*g->arp*2; ae*=.9997f; }
    if(ke>.001f){ kf+=(46-kf)*.0011f; ph[3]+=kf/SR;ph[3]-=(int)ph[3]; s+=sinf(ph[3]*6.2831853f)*ke*.42f; ke*=.99972f; }
    if(te>.001f||se>.001f||he>.001f){ float w=noise(),h=w-hp; hp+=(w-hp)*.35f; s+=h*(te*te*.10f+he*.045f)+w*se*.10f+sinf(te*46.f)*te*.075f; te*=.9989f;se*=.99935f;he*=.9978f; }
    return s;
}

// ---- Hece sesi: metindeki sesli harfleri iki rezonansla mirildanir (kayit degil, sentez) ----
static const char*volatile spw; static volatile int spk,spn; static const char*sp; static int spr,sk,sleft,slen_,sgap,sno; static float sf,sf2,sph_,sh,r1b,r2b,c1_,c2_,g1_,g2_,duck=1;
void speak(const char*s,int kind){ spw=s;spk=kind;spn++; }
static int hece(void){                   // siradaki sesli: 0 yoksa
    int h=0; while(sp&&*sp){ unsigned char c=(unsigned char)*sp++; float a=0,b=0;
        if(c==0xC4&&(unsigned char)*sp==0xB0){sp++;a=310;b=2150;} else if(c==0xC3&&(unsigned char)*sp==0x96){sp++;a=450;b=1500;} else if(c==0xC3&&(unsigned char)*sp==0x9C){sp++;a=320;b=1800;} else if(c>=0xC3){sp++;continue;}
        else if(c=='A'){a=780;b=1220;} else if(c=='E'){a=540;b=1800;} else if(c=='I'){a=390;b=1350;} else if(c=='O'){a=480;b=880;} else if(c=='U'){a=340;b=780;}
        else if(c==' '){ if(sno&&sk!=2)sgap=(int)(.035f*SR); continue; } else if(c=='H'){h=1;continue;} else continue;
        int son=!*sp||!strpbrk(sp,"AEIOU\xB0\x96\x9C"),soru=strchr(sp,'?')!=0;
        float n=(float)sno++; sk=spk; float sec=sk==2?.135f:sk==1?.115f:.100f; if(son)sec*=1.7f; slen_=sleft=(int)(sec*SR);
        sf=sk==2?238*powf(.955f,n):sk==1?178+((sno&1)?14:0)-n*2:136+((sno&1)?10:-4); if(sf<95)sf=95; sf2=sk==2?sf*.80f:son?(soru?sf*1.45f:sf*.78f):sf*.96f; sh=sk==2||h?1:.12f; 
        const float P=3.14159265f/SR; float q1=expf(-P*95),q2=expf(-P*150); r1b=q1*q1;c1_=2*q1*cosf(2*P*a);r2b=q2*q2;c2_=2*q2*cosf(2*P*b);
        g1_=(1-q1)*sqrtf(1-2*q1*cosf(4*P*a)+q1*q1);g2_=(1-q2)*sqrtf(1-2*q2*cosf(4*P*b)+q2*q2); return 1; }
    return 0;
}
static float speak_next(void){
    static float y1,y2,z1,z2; if(spr!=spn){ spr=spn;sp=spw;sno=0;sleft=0;sgap=0; }
    if(sleft<=0){ if(sgap>0){sgap--;return 0;} y1=y2=z1=z2=0; if(!sp||!hece())return 0; }
    float t=1-(float)sleft/slen_; sleft--; float f=sf+(sf2-sf)*t; sph_+=f/SR; if(sph_>=1)sph_-=1;
    float at=sk==2?.26f:.10f, e=t<at?t/at:t>.68f?(1-t)/.32f:1; float br=t<at*1.3f?sh:sh*.10f;                 // gulusun basi nefesli "h"
    float x=(sph_<.42f?1-sph_*2.2f:-.12f)*e+noise()*br*(t<at?.55f:.16f)*(1-t);
    float a=x+c1_*y1-r1b*y2; y2=y1;y1=a; float b=x+c2_*z1-r2b*z2; z2=z1;z1=b;
    return (a*g1_+b*g2_*.8f)*(sk?1.5f:1.1f);
}

void audio_render(int16_t*out,int n){
    while(qr!=qw) fire(q[qr++&15]);
    if(want==MENU_SONG&&!stried)song_open();
    if(cur!=want){cur=want;song_reset();}
    for(int k=0;k<n;k++){
        float s=0;
        duck+=((sleft>0||sgap>0?.5f:1.f)-duck)*.0009f;                 // konusurken muzik kisilir
        if(cur==MENU_SONG&&song)s+=song_next()*.8f;
        else if(cur>0)s+=duck*song_sample(&SONGS[(cur-1)%8]);
        for(int i=0;i<8;i++){ Voice*o=v+i; if(o->left<=0)continue; if(o->delay>0){o->delay--;continue;}
            o->ph+=o->f/SR; if(o->ph>=1)o->ph-=1;
            float w=o->type==0?(o->ph<.5f?1:-1):o->type==1?noise():(o->ph<.5f?4*o->ph-1:3-4*o->ph);
            s+=w*o->vol; o->vol-=o->dec; o->f+=o->slide; o->left--; }
        { float k=speak_next(); s+=k>.75f?.75f:k<-.75f?-.75f:k; }
        if(s>.8f)s=.8f+(s-.8f)/(1+(s-.8f)*5);                      // yumusak sinir
        if(s<-.8f)s=-.8f+(s+.8f)/(1-(s+.8f)*5);
        out[k]=(int16_t)(s*26000);
    }
}
