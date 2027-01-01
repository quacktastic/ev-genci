// Ekransiz test: haritalari dogrular, botlarla oynar, ekran goruntusu alir.
#define SAVE_PATH "/dev/null"
#include "../src/common.c"
#undef B
#include "../src/resto.c"
#undef B
#define tmr sc_tmr
#define say sc_say
#define sayt sc_sayt
#define spawn sc_spawn
#undef R
#include "../src/scooter.c"
#undef tmr
#undef say
#undef sayt
#include "../src/kosu.c"
#define lv g_lv
#include "../src/game.c"
#undef lv
#include <stdlib.h>
static const char*outd;
static void shot(const char*n){ char p[512];snprintf(p,sizeof p,"%s/%s.ppm",outd,n);FILE*f=fopen(p,"wb");if(!f)return;fprintf(f,"P6 %d %d 255\n",W,H);for(int i=0;i<W*H;i++){uint8_t c[3]={(uint8_t)fb[i],(uint8_t)(fb[i]>>8),(uint8_t)(fb[i]>>16)};fwrite(c,1,3,f);}fclose(f); }
static int prevh; static Input mk(int held){ Input i={0};i.held=held;i.pressed=held&~prevh;prevh=held;return i; }
static int seen_tile(int i,int j){ float a=i*TS+8,b=j*TS+8; for(int k=0;k<NWA;k++)if(w[k].on&&!w[k].stun){ float d=hypotf(a-w[k].x,b-w[k].y),da=atan2f(b-w[k].y,a-w[k].x)-w[k].ang; while(da>3.14159f)da-=6.28318f; while(da<-3.14159f)da+=6.28318f; if(d<30||(d<SIGHT+10&&fabsf(da)<.8f&&los(w[k].x,w[k].y,a,b)))return 1; } return 0; }
static int bot_escape(int smart){           // kapiya BFS; smart: gorunen karolardan kacar
    if(anvar&&cell((int)x/TS,(int)y/TS)=='D')return 0; static short d[MH][MW]; short q[MW*MH]; int a=0,b=0,cx=(int)x/TS,cy=(int)y/TS; memset(d,-1,sizeof d);
    for(int j=0;j<MH;j++)for(int i=0;i<MW;i++)if(anvar?cell(i,j)=='D':(i==anx&&j==any_)){d[j][i]=0;q[b++]=(short)(j*MW+i);}
    const int DX[4]={1,-1,0,0},DY[4]={0,0,1,-1};
    while(a<b){int c=q[a++],u0=c%MW,v0=c/MW;for(int i=0;i<4;i++){int u=u0+DX[i],v=v0+DY[i];if(solid(u,v)||d[v][u]>=0)continue;if(smart&&!(u==cx&&v==cy)&&seen_tile(u,v))continue;d[v][u]=(short)(d[v0][u0]+1);q[b++]=(short)(v*MW+u);}}
    int best=d[cy][cx],bu=cx,bv=cy; int chased=0;for(int k=0;k<NWA;k++)if(w[k].on&&w[k].st==CHASE)chased=1;
    if(best<0){ if(smart&&seen_tile(cx,cy)){ for(int i=0;i<4;i++)if(!solid(cx+DX[i],cy+DY[i])&&!seen_tile(cx+DX[i],cy+DY[i])){bu=cx+DX[i];bv=cy+DY[i];} } if(bu==cx&&bv==cy)return chased?bot_escape(0):0; }
    else for(int i=0;i<4;i++){int u=cx+DX[i],v=cy+DY[i];if(!solid(u,v)&&d[v][u]>=0&&d[v][u]<best){best=d[v][u];bu=u;bv=v;}}
    float tx=bu*TS+8,ty=bv*TS+8; int h=0; if(tx>x+1.5f)h|=B_RIGHT; if(tx<x-1.5f)h|=B_LEFT; if(ty>y+1.5f)h|=B_DOWN; if(ty<y-1.5f)h|=B_UP; if(chased||!smart)h|=B_O; for(int i=0;i<14;i++)if(isl[i].x&&abs(isl[i].x-cx)+abs(isl[i].y-cy)<2)h&=~B_O; return h;
}
static float bot_noise; 
static int bot_scoot(int skill,int tricks){     // skill: tepki gecikmesi (kare)
    static int last; if(T%skill)return last&~(B_X|B_O); int h=0; float bestc=1e9,tx=X;
    for(int l=0;l<11;l++){ float cx=-5.2f+l*1.04f,c=fabsf(cx-X)*1.2f+fabsf(cx)*.15f; for(int i=0;i<NO;i++)if(o[i].on==1&&o[i].z>PZ-1){ int t=o[i].type; float rel=spd-o[i].v,tt=(o[i].z-PZ)/rel,ddx=fabsf(o[i].x-cx); if(tt>2.6f)continue; if(t==SIMIT){if(ddx<.8f)c-=1.2f;continue;} if(t==RAMP){if(tricks&&ddx<1&&tt>.3f)c-=6;continue;} if(t==HELMET)continue; if(ddx<hw(t)+.7f){ int over=0; for(int k=0;k<NO;k++)if(o[k].on==1&&o[k].type==RAMP&&fabsf(o[k].x-cx)<1&&o[k].z<o[i].z&&o[k].z>o[i].z-15)over=1; if(over)continue; c+=hard_obj(t)?60/(tt+.3f):8/(tt+.4f);} } if(c<bestc){bestc=c;tx=cx;} }
    float want=(tx-X)*.30f+curve*spd*1.6f+bot_noise; if(want>.62f)want=.62f; if(want<-.62f)want=-.62f; float e=want-lean-lv*9; if(e>.05f)h|=B_RIGHT; if(e<-.05f)h|=B_LEFT;
    for(int i=0;i<NO;i++)if(o[i].on==1&&(o[i].type==HOLE||o[i].type==BUMP||o[i].type==CAT||o[i].type==DOG)&&fabsf(o[i].x-X)<hw(o[i].type)+.4f&&o[i].z-PZ<(spd-o[i].v)*.16f&&o[i].z>PZ&&hop<=0)h|=B_X;
    if(tricks&&bigair&&!spint&&(hv>.03f||hop>1.7f))h|=B_X;
    if(turbo>=100)h|=B_O;
    return last=h;
}
int main(int ac,char**av){
    outd=ac>1?av[1]:"."; int bad=0;
    for(int l=0;l<NMEK;l++){ lvl=bolum=l;kural=0; int s=0,dd=0; for(int j=0;j<MH;j++){ if(strlen(MAP[l][j])!=MW){printf("HATA harita %d satir %d uzunluk %zu\n",l,j,strlen(MAP[l][j]));bad=1;} }
        if(bad)continue;
        for(int j=0;j<MH;j++)for(int i=0;i<MW;i++){s+=cell(i,j)=='S';dd+=cell(i,j)=='D';} if(s!=1||dd!=2){printf("HATA %d: S=%d D=%d\n",l,s,dd);bad=1;}
        susp=0;memset(pw,0,sizeof pw);start_escape();mx=my=0;for(int j=0;j<MH;j++)for(int i=0;i<MW;i++)if(cell(i,j)=='S'){x=i*TS+8;y=j*TS+8;} Waiter t={0}; int sx=(int)x/TS,sy=(int)y/TS; for(int i=0;i<NW;i++)if(WP[l][i][0]>0)for(int p=0;p<4&&WP[l][i][p*2]>=0&&!(p&&WP[l][i][p*2]==0);p++){ int u=WP[l][i][p*2],v=WP[l][i][p*2+1]; if(solid(u,v)){printf("HATA %d garson %d nokta %d (%d,%d) dolu\n",l,i,p,u,v);bad=1;continue;} t.x=sx*TS+8;t.y=sy*TS+8;next_tile(&t,u,v); if(t.nx==sx&&t.ny==sy){printf("HATA %d garson %d nokta %d ulasilmaz\n",l,i,p);bad=1;} }
        for(int j=0;j<MH;j++)for(int i=0;i<MW;i++)if(cell(i,j)=='D'){t.x=sx*TS+8;t.y=sy*TS+8;next_tile(&t,i,j);if(t.nx==sx&&t.ny==sy){printf("HATA %d kapi ulasilmaz\n",l);bad=1;}} }
    if(bad)return 1;
    puts("haritalar tamam");
    game_init(); if(getenv("ZOR"))sv.zor=atoi(getenv("ZOR"));                 // ZOR=1 kolay, ZOR=2 zor
    for(int l=0;l<NLEV;l++)for(int smart=0;smart<2;smart++){ int win=0,sum=0,tt=0,to=0,yl[3]={0},tb=0; for(int r=0;r<40;r++){ resto_start(l);int f=0,z=0; for(;f<60*150;f++){ T++; int h=phase?bot_escape(smart):((look==0||(look==1&&lookt>12))&&throat<85&&(throat<30||(prevh&B_X))?B_X:0); in=mk(h); z=resto_update(); if(r==0&&smart){ char n[40]; if(!phase&&tmr==500){resto_draw();snprintf(n,sizeof n,"ye%d",l);shot(n);} if(phase&&tmr==200){resto_draw();snprintf(n,sizeof n,"kac%d",l);shot(n);} } if(z)break; } if(z==WON){win++;sum+=resto_bill;int m=resto_yildiz();for(int k=0;k<3;k++)yl[k]+=m>>k&1;} tb+=resto_tabak; if(z==WON){}else if(!z)to++; tt+=f; }
        printf("restoran %d %s bot: %d/40 kacis, %d takildi, ort %d sn, ort hesap %d (hedef %d), yildiz %d/%d/%d, tabak %.1f\n",l,smart?"dikkatli":"kosan",win,to,tt/2400,win?sum/win:0,resto_hedef(l),yl[0],yl[1],yl[2],tb/40.); }
    for(int sk=1;sk<=13;sk+=4)for(int tr=0;tr<2;tr++){ int ds[60],n=60; long sc=0,fr=0,ev=0,mk_=0; const char*why[60]; for(int r=0;r<n;r++){ scooter_start(0,0); int pc=0; for(int f=0;f<60*400;f++){T++;fr++;bot_noise=(sk-1)*.012f*sinf(T*.05f);in=mk(bot_scoot(sk,tr)); if(combo>pc)ev+=combo-pc; pc=combo; if(sk==1&&tr){ static int zs[8]; if(zone&&!zs[zone]&&pos>zend-190){zs[zone]=1;char nn[32];snprintf(nn,sizeof nn,"bolge%d",zone);scooter_draw();shot(nn);} static int ts,as_; if(turbot==150&&!ts){ts=1;scooter_draw();shot("turbo");} if(spint==14&&bigair&&!as_){as_=1;scooter_draw();shot("donus");} } if(scooter_update())break;} ds[r]=sc_dist;why[r]=sc_why;sc+=sc_score;mk_+=sc_maxcombo; }
        for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(ds[j]<ds[i]){int t=ds[i];ds[i]=ds[j];ds[j]=t;}
        printf("scooter gecikme %2d %s: medyan %d m (%d-%d), sure ort %.0f sn, puan ort %ld, dakikada %.0f numara, kombo x%.1f\n",sk,tr?"numarali":"duz     ",ds[n/2],ds[0],ds[n-1],fr/60./n,sc/n,ev*3600./fr,(double)mk_/n); }
    for(int sk=1;sk<=13;sk+=6){ int win=0; for(int r=0;r<60;r++){ scooter_start(1,r&1); int z=0; for(int f=0;f<60*120;f++){T++;bot_noise=(sk-1)*.012f*sinf(T*.05f);in=mk(bot_scoot(sk,1)); if(sk==13&&gap<26){static int g1;if(!g1){g1=1;scooter_draw();shot("kovala");}} z=scooter_update();if(z)break;} win+=z==WON; } printf("motorlu kovalamaca gecikme %d: %d/60 kurtuldu\n",sk,win); }
    for(int l=0;l<6;l++)for(int ge=0;ge<2;ge++){ int win=0; long fr=0,top_=0; for(int r=0;r<60;r++){ resto_bill=0;kosu_start(l,0); int z=0,dal=0; for(int f=0;f<60*90;f++){ T++;fr++; int h=0;
            if(rnd()%(ge?90:400)==0)dal=ge?26:14;        // dalginlik: insan gibi arada gec kalir
            for(int i=0;i<K_N;i++)if(ko[i].on&&!ko[i].done){ float d=ko[i].x-kpos; int t=ko[i].t; if(t<=OB_KEDI&&t!=OB_HALI&&d>0&&d<kspd*(t==OB_TAKSI?13:11)+8)h|=B_X; if(t<=OB_KEDI&&t!=OB_HALI&&ky>0&&kvy>0)h|=B_X; if(t==OB_HALI&&d<kspd*9&&d>-40)h|=B_DOWN; if(t==OB_TEZGAH&&d<20&&d>-60&&(T&1))h|=B_S; }
            if(kpl.st==2){ float d=K_PX-kpl.x; if(kpl.hi&&d<60&&d>-20)h|=B_DOWN; if(!kpl.hi&&d<52&&d>0)h|=B_X; }
            if(h&B_DOWN)h&=~B_X; if(kbr>60||(kbr>5&&(prevh&B_O)))h|=B_O; if(dal>0){dal--;h&=B_O;}
            in=mk(h);
            if(r<2&&l<2&&!ge){ char nn[40]; if((r==0&&l==0&&(f==110||f==500||f==900))||(r==1&&l==1&&f==700)){snprintf(nn,sizeof nn,"kosu%d_%d",l,f);kosu_draw();shot(nn);} static int a1,a2,a3; if(kslide&&!a1&&f>150){a1=1;kosu_draw();shot("kosu_kay");} if(kdur==50&&!a2){a2=1;kosu_draw();shot("kosu_devir");} if(kend==70&&kwin&&!a3){a3=1;kosu_draw();shot("kosu_son");} }
            z=kosu_update();if(z)break; } win+=z==WON;top_+=resto_bill; }
        printf("yaya restoran %d %s bot: %d/60 kurtuldu, ort %.0f sn, ek %ld TL\n",l,ge?"dalgin  ":"dikkatli",win,fr/3600.,top_/60); }
    for(int l=0;l<NMEK;l++){ int g=0; for(int f=0;f<4;f++){ lvl=l;mx=f&1;my=f>>1; int k=0; for(int j=0;j<5;j++)for(int i=24;i<MW;i++)if(cell(i,j)=='D'||cell(i,j)=='S')k=1; g+=!k; } if(g<2)printf("UYARI restoran %d: kamerayla uyumlu yalniz %d harita\n",l,g); }
    grad(0,H,RGB(90,96,120),RGB(60,64,90)); for(int m=0;m<6;m++){ static u32 c[CAM_W*CAM_H]; T=30; sv.hair=m==4?5:m==5?1:0;sv.fit=m==4?1:0; cam_mood(m,9); facecam(20,m,255); for(int j=0;j<CAM_H;j++)memcpy(c+j*CAM_W,fb+(20+j)*W+W-CAM_W-4,CAM_W*4); for(int j=0;j<CAM_H*2;j++)for(int i=0;i<CAM_W*2;i++)fb[(6+m/3*132+j)*W+4+(m%3)*152+i>=0?(6+m/3*132+j)*W+4+(m%3)*152+i:0]=c[(j/2)*CAM_W+i/2]; } sv.hair=sv.fit=0;cam_mood(0,0); shot("yuzler");
    { int f; scooter_start(0,0); for(f=0;f<6000;f++){in=mk(0);if(scooter_update())break;} printf("hic dokunmadan: %d m, %.1f sn (%s)\n",sc_dist,f/60.,sc_why); }
    // karakter sayfasi
    grad(0,H,RGB(120,130,150),RGB(80,88,104)); { int P[4]={P_STAND,P_EAT,P_WALK,P_FALL}; for(int i=0;i<2;i++)person(65+i*110,230,6,1,P[i],i==2?5:9,genc()); for(int i=0;i<4;i++){sv.fit=i;sv.hair=i==3?4:i==2?1:0;person(320+i*42,90,1,i&1?-1:1,P_WALK,i*5+200,genc());} for(int i=1;i<4;i++){sv.fit=i;sv.hair=i==3?4:i==2?1:0;person(290+i*50,232,3,1,P_STAND,200,genc());} sv.fit=0;sv.hair=5;person(255,110,3,1,P_STAND,200,genc());person(300,40,1,1,P_WALK,200,genc()); sv.hair=0; } shot("karakter");
    sv.hair=5;scooter_start(0,0);pos=1500;lean=.45f;tmr=500;scooter_draw();shot("gece");sv.hair=0;
    // menuler
    scr=TITLE;fade=0;rt=100;sv.unlocked=5;sv.escapes=6;sv.yildiz[0]=7;sv.yildiz[1]=3;sv.yildiz[2]=1;sv.yildiz[3]=1;sv.seri=3;sv.enbill[0]=1240;sv.totalbill=1240;sv.bestdist=812;game_draw();shot("baslik");
    scr=PICK;g_lv=1;game_draw();shot("sec");g_lv=5;game_draw();shot("sec2");g_lv=14;game_draw();shot("sec3");g_lv=1; scr=HELP;which=0;game_draw();shot("yardim0");which=1;game_draw();shot("yardim1");
    scr=RESULT;which=0;res=WON;resto_bill=1430;unl=3;newrec=1;benzer=7;yeniy=5;klik_carp=120;klik_son_tl=412;klik_gel[0]=180;klik_gel[1]=120;klik_gel[2]=52;klik_gel[3]=60;game_draw();shot("kazandi");res=LOST;unl=0;newrec=0;game_draw();shot("kaybetti");which=1;newrec=1;sc_why="TAKSİYE ÇARPTIN";game_draw();shot("rekor");
    return 0;
}
