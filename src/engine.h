#pragma once
#include "hw.h"
#include "art.h"
#include "music.h"
// ---- VRAM layout -------------------------------------------------------
// 0x0000 UI canvas (600 tiles) | 0x4B00.. scene tiles | 0xD000.. maps (screenblocks 26-31)
#define SCENE_VRAM (VRAM + 0x4B00)
#define SCENE_T4 88   // first scene tile, 4bpp, char base 1
#define SCENE_T8 44   // first scene tile, 8bpp, char base 1
#define SBB(n) ((vu16 *)(VRAM + (n) * 0x800))
// OBJ tiles
enum { T_FX = 0, T_SIGN = 192, T_GLOW = 224, T_PORT = 288, T_FACE = 384, T_DEVA = 464, T_DEVB = 528, T_WALK = 592, T_ICON = 672, T_LOGO = 672, T_PARTS = 304 };   // T_PARTS (720 tiles) replaces everything but T_FX on the repair mat
// OBJ palettes
enum { OP_UI = 0, OP_PORT, OP_DEVA, OP_DEVB, OP_WALK, OP_GLOWP = 10, OP_GLOWC, OP_GLOWY, OP_LOGO };
// UI colours (BG bank 15 / OBJ bank 0)
enum { C_NONE = 0, C_K, C_BG, C_P1, C_P3, C_P5, C_W, C_G, C_M, C_M5, C_CY, C_B, C_Y, C_O, C_GR, C_R };
// icon glyphs usable inside strings
#define I_STAR "\200"
#define I_STAR0 "\201"
#define I_HEART "\202"
#define I_UP "\203"
#define I_DOWN "\204"
#define I_LEFT "\205"
#define I_RIGHT "\206"
#define I_A "\207"
#define I_B "\210"
#define I_WRENCH "\211"
#define I_COIN "\212"
#define I_CLOCK "\213"
#define I_CHECK "\214"
#define I_CROSS "\215"
#define I_NOTE "\216"
#define I_BOX "\217"

// ---- core
extern u32 g_frame; extern u16 key_held, key_hit, key_rep;
void engine_init(void);
void frame(void);                 // finish this frame: wait for VBlank, flush everything, read keys
void wait_frames(int n);
u32 rnd(u32 n);                   // 0..n-1
int rrange(int a, int b);         // inclusive
void rnd_seed(u32 s); u32 rnd_state(void);
int isin(int a);                  // 256 steps per turn, -256..256
static inline int clampi(int v, int a, int b) { return v < a ? a : v > b ? b : v; }
static inline int absi(int v) { return v < 0 ? -v : v; }
// ---- palette (all writes go through pal[], fades are applied on upload)
extern u16 pal[512]; extern u8 pal_dirty;
void set_fade(int level, u16 colour);  // 0 = clear, 32 = solid
void fade_in(int frames); void fade_out(int frames); void fade_out_to(int frames, u16 colour);
u16 mix(u16 a, u16 b, int t);          // t 0..32
void pal_indexed(int first, const u8 *idx, int n, const u16 *master);
void obj_pal(int bank, const u8 *idx);
extern u16 *hgrad;                     // per-scanline backdrop colours, NULL = off
extern u16 hgrad_buf[256];
void grad_build(u16 *dst, int n, const u16 *stops, int ns);
// ---- video registers (shadowed)
extern u16 r_dispcnt, r_bgx[4], r_bgy[4], r_bldcnt, r_bldalpha, r_bldy, r_mosaic;
void video_reset(void);
void load_picture(const u8 *tiles, int ntiles, const u16 *map); // 8bpp full-screen image on BG2
void vcopy(const void *src, u32 dst, u32 len);                   // queue copy for next VBlank
// ---- sprites: first added is drawn on top
enum { S8 = 0, S16, S32, S64, S16x8 = 4, S32x8, S32x16, S64x32, S8x16 = 8, S8x32, S16x32, S32x64 };
enum { OF_HFLIP = 1, OF_VFLIP = 2, OF_BLEND = 4, OF_AFF = 8, OF_MOSAIC = 16, OF_AFFN = 32 };
void obj(int x, int y, int size, int tile, int palbank, int prio, int flags);
void obj_affine2(int slot, int sx256, int sy256);     // no rotation, separate width and height
void obj_affine(int slot, int scale256, int angle);  // flags = OF_AFF | slot<<8; drawn double-size (OF_AFFN: normal size, for shrinking)
// ---- canvas (BG0, 240x160, 4bpp)
void cv_clear(void);
void cv_rect(int x, int y, int w, int h, int col);
void cv_px(int x, int y, int col);
void cv_panel(int x, int y, int w, int h, int border);
void cv_titlebar(int x, int y, int w, const char *t);
void cv_bar(int x, int y, int w, int h, int v, int max, int col);
int  txt(int x, int y, const char *s, int col);         // returns end x
int  txt2(int x, int y, const char *s, int col, int col2); // double size
void txtc(int cx, int y, const char *s, int col);
void txtr(int rx, int y, const char *s, int col);
int  txtw(const char *s);
int  txt_wrap(int x, int y, int w, const char *s, int col, int limit); // returns chars drawn
char *fmt(char *b, const char *f, ...);                 // %d %s %c
int  glyph_info(int ch, const u8 **rows);
// ---- audio
void music(int id); void music_enable(int on); extern u8 music_on;
enum { SFX_MOVE, SFX_OK, SFX_BACK, SFX_CASH, SFX_BELL, SFX_ERR, SFX_TALK, SFX_WIN, SFX_COIN, SFX_SIZZLE, SFX_STEP, SFX_BUY, SFX_POWER, SFX_SAD, SFX_SCRUB, SFX_COUNT };
void sfx(int id);
void audio_init(void); void audio_vblank(void); void sfx_tick(void);
