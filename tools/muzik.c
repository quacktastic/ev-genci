// Parcalari dogrular ve WAV olarak kaydeder: muzik KLASOR
#include "../src/audio.c"
#include <stdlib.h>
static void wav(const char*p,const int16_t*b,int n){ FILE*f=fopen(p,"wb"); if(!f)return; uint32_t v; uint16_t h; fwrite("RIFF",1,4,f);v=36+n*2;fwrite(&v,4,1,f);fwrite("WAVEfmt ",1,8,f);v=16;fwrite(&v,4,1,f);h=1;fwrite(&h,2,1,f);fwrite(&h,2,1,f);v=48000;fwrite(&v,4,1,f);v=96000;fwrite(&v,4,1,f);h=2;fwrite(&h,2,1,f);h=16;fwrite(&h,2,1,f);fwrite("data",1,4,f);v=n*2;fwrite(&v,4,1,f);fwrite(b,2,(size_t)n,f);fclose(f); }
int main(int c,char**v){ int bad=0; if(c<2)return 1;
    for(int i=0;i<8;i++){ const Song*g=SONGS+i; for(int k=0;k<3;k++){ if((int)strlen(g->sec[k].n)!=g->spb*4||strlen(g->sec[k].ch)!=8){printf("HATA %s bolum %c: %zu adim\n",g->ad,'A'+k,strlen(g->sec[k].n));bad=1;} }
        if((int)strlen(g->bass)!=g->spb||(int)strlen(g->drum)!=g->spb||(int)strlen(g->fill)!=g->spb){printf("HATA %s bas/davul %zu %zu %zu\n",g->ad,strlen(g->bass),strlen(g->drum),strlen(g->fill));bad=1;} }
    if(bad)return 1;
    for(int i=0;i<8;i++){ const Song*g=SONGS+i; int per=(int)(g->step*SR)+1,n=(int)strlen(g->order)*4*g->spb*per; int16_t*b=malloc((size_t)n*2); stried=1; music(i+1); for(int k=0;k<n;k+=512)audio_render(b+k,k+512>n?n-k:512);
        int pk=0;double e=0;for(int k=0;k<n;k++){int a=abs(b[k]);if(a>pk)pk=a;e+=(double)a*a;} char p[512];snprintf(p,sizeof p,"%s/%s.wav",v[1],g->ad);wav(p,b,n);printf("%-11s %4.0f sn  tepe %5d  rms %5.0f\n",g->ad,n/48000.,pk,sqrt(e/n));free(b); }
    { static const struct{const char*ad,*m;int k;}L[]={{"ses_gulus","HA HA HA HA HA HA HA HA",2},{"ses_bagirma","YIKA BULAŞIKLARI!",1},{"ses_soru","BULAŞIKLAR BİTTİ Mİ BİTTİ Mİ?",0}}; static int16_t b[48000*4]; music(0);
      for(int i=0;i<3;i++){ speak(L[i].m,L[i].k); for(int k=0;k<48000*4;k+=512)audio_render(b+k,512); int pk=0,son=0; for(int k=0;k<48000*4;k++){int a=abs(b[k]);if(a>pk)pk=a;if(a>300)son=k;} if(son+4800<48000*4)son+=4800; char p[512];snprintf(p,sizeof p,"%s/%s.wav",v[1],L[i].ad);wav(p,b,son);printf("%-11s %.2f sn  tepe %d\n",L[i].ad,son/48000.,pk); } }
    return 0; }
