// Ev Genci - ortak tanimlar. Oyun kodu platformdan habersizdir.
#ifndef CORE_H
#define CORE_H
#include <stdint.h>
#define W 480
#define H 272
typedef uint32_t u32;
#define RGB(r,g,b) (0xFF000000u|((u32)(b)<<16)|((u32)(g)<<8)|(u32)(r))

enum { B_UP=1,B_DOWN=2,B_LEFT=4,B_RIGHT=8,B_X=16,B_O=32,B_S=64,B_T=128,B_START=256,B_L=512,B_R=1024 };
typedef struct {
    int held, pressed;      // tuslar
    int lx, ly;             // sol analog, -128..127
    int touch, tpress;      // dokunma var mi / bu karede mi basladi
    int tx, ty;             // dokunma konumu (oyun pikseli)
} Input;

// gfx.c
extern u32 fb[W*H];
void clip(int x,int y,int w,int h); void clip_off(void);
void px(int x,int y,u32 c);
void rect(int x,int y,int w,int h,u32 c);
void rect_a(int x,int y,int w,int h,u32 c,int a);      // a: 0..255
void frame(int x,int y,int w,int h,u32 c);
void disc(int cx,int cy,int r,u32 c);
void oval(int cx,int cy,int rx,int ry,u32 c);
void line(int x0,int y0,int x1,int y1,u32 c);
void thick(int x0,int y0,int x1,int y1,int t,u32 c);
void grad(int y0,int y1,u32 a,u32 b);
u32  mix(u32 a,u32 b,int t);                           // t: 0..255
int  text_w(const char*s,int sc);
void text(int x,int y,const char*s,u32 c,int sc);      // golgeli
void text_c(int cx,int y,const char*s,u32 c,int sc);   // ortali
void text_r(int rx,int y,const char*s,u32 c,int sc);   // saga dayali

// audio.c
enum { SFX_MOVE,SFX_OK,SFX_HIT,SFX_BIG,SFX_BLOCK,SFX_EAT,SFX_BAD,SFX_JUMP,SFX_THROW,SFX_SQUAWK,SFX_WIN,SFX_LOSE,SFX_BELL,SFX_COIN };
void sfx(int id);
#define NOTA(n) (64+(n))                               // saz tinisi, n: MIDI notasi
void speak(const char*s,int kind);                     // hece hece mirildanma: 0 konusma, 1 bagirma, 2 gulus (s sabit metin olmali)
#define MENU_SONG 5
void music(int song);                                  // 0: sus, MENU_SONG: varsa menu.wav
void audio_render(int16_t*out,int n);                  // 48 kHz mono

// game.c
void game_init(void);
void game_update(const Input*in);
void game_draw(void);
#endif
