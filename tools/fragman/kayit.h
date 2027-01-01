// Botlar oynarken sesli klip yakalar: son 10 saniye halkada durur, ilginc an gelince oncesiyle birlikte kaydedilir.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define HALKA 600
static u32*kf_; static int16_t*ks_; static long kn_,k0_; static const char*kdir_="."; static int kbit_,khed_;
static struct{char ad[24];int pre,post,st;long t;}kc_[32];
static void kl_yaz(int i){ char p[600]; snprintf(p,sizeof p,"%s/%s.klp",kdir_,kc_[i].ad); FILE*f=fopen(p,"wb"); if(!f)exit(2); int32_t n=kc_[i].pre+kc_[i].post; fwrite(&n,4,1,f); static uint32_t b[W*H*2];
    for(long k=kc_[i].t-kc_[i].pre;k<kc_[i].t+kc_[i].post;k++){ u32*q=kf_+(k%HALKA)*W*H; int32_t m=0; for(int a=0;a<W*H;){int e=a;while(e<W*H&&q[e]==q[a])e++;b[m*2]=(uint32_t)(e-a);b[m*2+1]=q[a];m++;a=e;} fwrite(&m,4,1,f);fwrite(b,8,(size_t)m,f); fwrite(ks_+(k%HALKA)*800,2,800,f); }
    fclose(f); printf("  klip %s (%d kare)\n",kc_[i].ad,n); fflush(stdout); }
static void tipyap(int n){      // montajda farkli ev gencleri gorunsun
    static const int A[][7]={{0},{1,2,7,3,0,4,1},{2,1,0,2,2,0,3},{3,3,0,4,0,5,2},{1,4,8,3,0,3,1},{4,0,0,1,0,1,4},{0,2,6,2,1,0,2}}; const int*a=A[n%7]; sv.cilt=a[0];sv.sacm=a[1];sv.hair=a[2];sv.sakal=a[3];sv.fit=a[4];sv.renk=a[5];sv.aks=a[6]; }
static void kare(void(*ciz)(void)){ klik_kare(); if(!kf_){kf_=malloc((size_t)HALKA*W*H*4);ks_=malloc(HALKA*1600);} ciz(); memcpy(kf_+(kn_%HALKA)*W*H,fb,W*H*4); music(0); audio_render(ks_+(kn_%HALKA)*800,800); kn_++;
    for(int i=0;i<32;i++)if(kc_[i].st==1&&kn_>=kc_[i].t+kc_[i].post){kl_yaz(i);kc_[i].st=2;kbit_++;} }
static void kbas(void){ if(!sv.yn){sv.takipci=6000;sv.okunmadi=0;klik_basla(0);} k0_=kn_; for(int i=0;i<32;i++)if(kc_[i].st==1)kc_[i].st=0; }      // yeni tur: yarim klipleri at
static void ktet(int i,const char*ad,int pre,int post,int kos){ if(!kc_[i].ad[0]){snprintf(kc_[i].ad,24,"%s",ad);kc_[i].pre=pre;kc_[i].post=post;khed_++;} if(kc_[i].st==0&&kos&&kn_-pre>=k0_){kc_[i].st=1;kc_[i].t=kn_;} }
#define KSON(maks) if(kbit_>=khed_&&khed_){exit(0);} if(kn_>(maks)){for(int i_=0;i_<32;i_++)if(kc_[i_].ad[0]&&kc_[i_].st!=2)printf("  EKSIK %s\n",kc_[i_].ad);exit(0);}
