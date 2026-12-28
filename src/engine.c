#include "engine.h"
#include <string.h>
#include <stdarg.h>

u32 g_frame; u16 key_held, key_hit, key_rep; static u8 rep_t;
u16 r_dispcnt, r_bgx[4], r_bgy[4], r_bldcnt, r_bldalpha, r_bldy, r_mosaic;
EWRAM u16 pal[512]; static EWRAM u16 pal_out[512]; u8 pal_dirty; static u8 fade_lv; static u16 fade_col;
EWRAM u16 hgrad_buf[256]; u16 *hgrad; static EWRAM u16 hgrad_out[2][162]; static u8 hg_cur;
static EWRAM u32 canvas[600 * 8]; static u32 cv_dirty;     // one bit per tile row
typedef struct { u16 a0, a1, a2; s16 aff; } Oam;
static EWRAM Oam oam[128]; static int noam;
static struct { const void *s; u32 d, n; } vq[24]; static int nvq;

// ---------------------------------------------------------------- interrupts
IWRAM void irq_handler(void) {
  u16 f = IE & IF;
  if (f & 1) audio_vblank();
  IF = f; *(vu16 *)0x03007FF8 |= f;
}
static inline void vblank_wait(void) { __asm__ volatile("swi 0x05" ::: "r0", "r1", "r2", "r3", "memory"); }

void engine_init(void) {
  WAITCNT = 0x4317; DISPCNT = 0x80;
  *(vu32 *)0x03007FFC = (u32)irq_handler;
  DISPSTAT = 8; IE = 1; IME = 1;
  audio_init();
  pal_indexed(241, pal_ui + 1, 15, master_pal);
  pal_indexed(256 + OP_UI * 16 + 1, pal_ui + 1, 15, master_pal);
  dma3(spr_fx, (void *)OBJVRAM, FX_NTILES * 32);
  video_reset(); cv_clear();
}

// ---------------------------------------------------------------- frame commit
static void commit(void) {
  // everything here must happen during VBlank
  dma3(oam, (void *)OAMRAM, 1024);
  if (hgrad) { DMACNT(0) = 0; }
  if (pal_dirty) dma3(pal_out, (void *)0x05000000, 1024);
  if (hgrad) {
    u16 *t = hgrad_out[hg_cur]; PALRAM[0] = t[0];
    DMASAD(0) = (u32)(t + 1); DMADAD(0) = 0x05000000; DMACNT(0) = 1 | 0xA2400000;  // hblank, repeat, dest fixed
  } else DMACNT(0) = 0;
  pal_dirty = 0;
  DISPCNT = r_dispcnt; BLDCNT = r_bldcnt; BLDALPHA = r_bldalpha; BLDY = r_bldy; MOSAIC = r_mosaic;
  for (int i = 0; i < 4; i++) { BGHOFS(i) = r_bgx[i]; BGVOFS(i) = r_bgy[i]; }
  for (int i = 0; i < nvq; i++) dma3(vq[i].s, (void *)vq[i].d, vq[i].n);
  nvq = 0;
  for (int r = 0; r < 20 && cv_dirty; r++) if (cv_dirty >> r & 1) {
    int e = r; while (e < 20 && cv_dirty >> e & 1) e++;
    dma3(canvas + r * 240, (void *)(VRAM + r * 960), (e - r) * 960);
    r = e;
  }
  cv_dirty = 0;
}
IWRAM static void fade_apply(const u16 *s, u16 *d, int n, int t, u32 c) {
  u32 cr = (c & 31) * t, cg = (c >> 5 & 31) * t, cb = (c >> 10 & 31) * t; int u = 32 - t;
  while (n--) { u32 p = *s++; *d++ = ((p & 31) * u + cr) >> 5 | (((p >> 5 & 31) * u + cg) >> 5) << 5 | (((p >> 10 & 31) * u + cb) >> 5) << 10; }
}
void frame(void) {
  for (int i = noam; i < 128; i++) oam[i].a0 = 0x200;
  if (pal_dirty) fade_apply(pal, pal_out, 512, fade_lv, fade_col);
  if (hgrad) { hg_cur ^= 1; fade_apply(hgrad, hgrad_out[hg_cur], 161, fade_lv, fade_col); }
  sfx_tick();
  vblank_wait(); commit();                   // always waits for a fresh VBlank, so uploads never tear
  noam = 0; g_frame++;
  u16 k = ~KEYINPUT & 0x3FF; key_hit = k & ~key_held; key_rep = key_hit;
  if (k && k == key_held) { if (++rep_t > 18) { rep_t = 15; key_rep = k; } } else rep_t = 0;
  key_held = k;
}
void wait_frames(int n) { while (n--) frame(); }
void vcopy(const void *s, u32 d, u32 n) { if (nvq < 24) { vq[nvq].s = s; vq[nvq].d = d; vq[nvq++].n = n; } }

// ---------------------------------------------------------------- maths
static u32 rs = 0x1234567;
void rnd_seed(u32 s) { rs = s ? s : 1; } u32 rnd_state(void) { return rs; }
u32 rnd(u32 n) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return n ? (u32)((unsigned long long)rs * n >> 32) : 0; }
int rrange(int a, int b) { return a + (int)rnd(b - a + 1); }
static const s16 qsin[65] = {0,6,13,19,25,31,38,44,50,56,62,68,74,80,86,92,98,104,109,115,121,126,132,137,142,147,152,157,162,167,172,177,181,185,190,194,198,202,206,209,213,216,220,223,226,229,231,234,237,239,241,243,245,247,248,250,251,252,253,254,255,255,256,256,256};
int isin(int a) { a &= 255; int q = a & 127; q = q > 64 ? 128 - q : q; return a & 128 ? -qsin[q] : qsin[q]; }

// ---------------------------------------------------------------- palette
void set_fade(int lv, u16 c) { fade_lv = lv; fade_col = c; pal_dirty = 1; }
void fade_in(int n) { u16 c = fade_col; for (int i = n; i >= 0; i--) { set_fade(i * 32 / n, c); frame(); } }
void fade_out_to(int n, u16 c) { for (int i = 0; i <= n; i++) { set_fade(i * 32 / n, c); frame(); } }
void fade_out(int n) { fade_out_to(n, 0); }
u16 mix(u16 a, u16 b, int t) {
  int u = 32 - t;
  return (((a & 31) * u + (b & 31) * t) >> 5) | ((((a >> 5) & 31) * u + ((b >> 5) & 31) * t) >> 5) << 5 | (((a >> 10 & 31) * u + (b >> 10 & 31) * t) >> 5) << 10;
}
void pal_indexed(int f, const u8 *idx, int n, const u16 *m) { for (int i = 0; i < n; i++) pal[f + i] = m[idx[i]]; pal_dirty = 1; }
void obj_pal(int b, const u8 *idx) { pal_indexed(256 + b * 16, idx, 16, master_pal); }
void grad_build(u16 *d, int n, const u16 *st, int ns) {
  for (int i = 0; i < n; i++) { int t = i * (ns - 1) * 32 / n; d[i] = mix(st[t >> 5], st[(t >> 5) + 1 < ns ? (t >> 5) + 1 : ns - 1], t & 31); }
}

// ---------------------------------------------------------------- video
void video_reset(void) {
  r_dispcnt = 0x1140;                        // mode 0, 1D OBJ, BG0 + OBJ
  BGCNT(0) = 0 | 31 << 8;                    // canvas
  for (int i = 0; i < 600; i++) SBB(31)[(i / 30) * 32 + i % 30] = i | 15 << 12;
  for (int i = 0; i < 4; i++) r_bgx[i] = r_bgy[i] = 0;
  r_bldcnt = 0x2E00; r_bldalpha = 8 | 16 << 8; r_bldy = 0; r_mosaic = 0; hgrad = NULL;
}
void load_picture(const u8 *t, int n, const u16 *map) {
  dma3(t, (void *)SCENE_VRAM, n * 64);
  for (int y = 0; y < 32; y++) for (int x = 0; x < 32; x++) SBB(26)[y * 32 + x] = map[(y < 20 ? y : 19) * 30 + (x < 30 ? x : x - 30)] + SCENE_T8;
  BGCNT(2) = 2 | 1 << 2 | 1 << 6 | 1 << 7 | 26 << 8;
  for (int i = 0; i < NCOL; i++) pal[i + 1] = master_pal[i];
  pal[0] = 0; pal_dirty = 1; r_dispcnt = 0x1140 | 0x400;
  r_bgx[2] = r_bgy[2] = 0; hgrad = NULL;
}
void obj(int x, int y, int sz, int tile, int pb, int prio, int fl) {
  static const u8 W[12] = {8,16,32,64,16,32,32,64,8,8,16,32}, H[12] = {8,16,32,64,8,8,16,32,16,32,32,64};
  int w = W[sz], h = H[sz];
  if (fl & OF_AFF) { x -= w / 2; y -= h / 2; w *= 2; h *= 2; }
  if (noam >= 128 || x <= -w || x >= 240 || y <= -h || y >= 160) return;
  Oam *o = &oam[noam++];
  o->a0 = (y & 255) | (sz >> 2) << 14 | (fl & OF_BLEND ? 0x400 : 0) | (fl & OF_AFF ? 0x300 : fl & OF_AFFN ? 0x100 : 0) | (fl & OF_MOSAIC ? 0x1000 : 0);
  o->a1 = (x & 511) | (sz & 3) << 14 | (fl & (OF_AFF | OF_AFFN) ? (fl >> 8 & 31) << 9 : (fl & OF_HFLIP ? 0x1000 : 0) | (fl & OF_VFLIP ? 0x2000 : 0));
  o->a2 = tile | prio << 10 | pb << 12;
}
void obj_affine(int s, int sc, int ang) {
  int c = isin(ang + 64), n = isin(ang); if (sc < 8) sc = 8;
  oam[s * 4].aff = c * 256 / sc; oam[s * 4 + 1].aff = n * 256 / sc; oam[s * 4 + 2].aff = -n * 256 / sc; oam[s * 4 + 3].aff = c * 256 / sc;
}

void obj_affine2(int s, int sx, int sy) { oam[s * 4].aff = 65536 / sx; oam[s * 4 + 1].aff = oam[s * 4 + 2].aff = 0; oam[s * 4 + 3].aff = 65536 / sy; }

// ---------------------------------------------------------------- canvas
static inline void mark(int y0, int y1) { for (int r = clampi(y0, 0, 159) >> 3; r <= clampi(y1, 0, 159) >> 3; r++) cv_dirty |= 1u << r; }
void cv_clear(void) { memset(canvas, 0, sizeof canvas); cv_dirty = 0xFFFFF; }
IWRAM static void rect_fast(int x0, int y0, int x1, int y1, u32 col) {
  col *= 0x11111111u;
  for (int y = y0; y < y1; y++) {
    u32 *row = canvas + (y >> 3) * 240 + (y & 7);
    for (int tx = x0 >> 3; tx <= (x1 - 1) >> 3; tx++) {
      u32 m = 0xFFFFFFFFu; int l = x0 - tx * 8, r = tx * 8 + 8 - x1;
      if (l > 0) m <<= l * 4;
      if (r > 0) m &= 0xFFFFFFFFu >> (r * 4);
      u32 *p = row + tx * 8; *p = (*p & ~m) | (col & m);
    }
  }
}
void cv_rect(int x, int y, int w, int h, int col) {
  int x1 = clampi(x + w, 0, 240), y1 = clampi(y + h, 0, 160); x = clampi(x, 0, 240); y = clampi(y, 0, 160);
  if (x >= x1 || y >= y1) return;
  rect_fast(x, y, x1, y1, col); mark(y, y1 - 1);
}
void cv_px(int x, int y, int c) { cv_rect(x, y, 1, 1, c); }
void cv_panel(int x, int y, int w, int h, int b) {
  cv_rect(x + 2, y, w - 4, h, C_K); cv_rect(x, y + 2, w, h - 4, C_K); cv_rect(x + 1, y + 1, w - 2, h - 2, C_K);
  cv_rect(x + 2, y + 1, w - 4, h - 2, b); cv_rect(x + 1, y + 2, w - 2, h - 4, b);
  cv_rect(x + 2, y + 2, w - 4, h - 4, C_BG);
  cv_rect(x + 3, y + 2, w - 6, 1, C_P1); cv_rect(x + 3, y + h - 3, w - 6, 1, C_K);
}
void cv_titlebar(int x, int y, int w, const char *t) {
  cv_rect(x, y, w, 12, C_P1); cv_rect(x, y, w, 1, C_P3); cv_rect(x, y + 12, w, 1, C_M);
  for (int i = 0; i < 4; i++) cv_rect(x + w - 6 - i * 5, y + 3, 3, 6, i & 1 ? C_CY : C_M);
  txt(x + 5, y + 2, t, C_W);
}
void cv_bar(int x, int y, int w, int h, int v, int mx, int col) {
  cv_rect(x, y, w, h, C_K); cv_rect(x + 1, y + 1, w - 2, h - 2, C_P1);
  int f = clampi(v * (w - 2) / (mx ? mx : 1), 0, w - 2); cv_rect(x + 1, y + 1, f, h - 2, col); if (h > 4) cv_rect(x + 1, y + 1, f, 1, C_W);
}
int glyph_info(int ch, const u8 **rows) {
  ch &= 255; if (ch < 32 || ch >= 144) ch = '?';
  const u8 *g = font + (ch - 32) * 9; *rows = g + 1; return g[0];
}
IWRAM static void glyph_draw(int x, int y, const u8 *rows, int w, u32 col, u32 shade) {
  for (int r = 0; r < 9; r++) {
    int yy = y + r; if ((unsigned)yy >= 160) continue;
    u32 b = r < 8 ? rows[r] : 0, s = r ? (u32)rows[r - 1] << 1 : 0;
    u32 *row = canvas + (yy >> 3) * 240 + (yy & 7);
    for (int i = 0; i <= w; i++) {
      u32 c = b >> i & 1 ? col : (s >> i & 1 ? shade : 0); int xx = x + i;
      if (!c || (unsigned)xx >= 240) continue;
      u32 *p = row + (xx & ~7); int sh = (xx & 7) * 4; *p = (*p & ~(15u << sh)) | c << sh;
    }
  }
}
int txt(int x, int y, const char *s, int col) {
  const u8 *r; mark(y, y + 8);
  for (; *s; s++) { int w = glyph_info(*s, &r); glyph_draw(x, y, r, w, col, col == C_K ? 0 : C_K); x += w + 1; }
  return x;
}
int txt2(int x, int y, const char *s, int col, int col2) {
  const u8 *r;
  for (; *s; s++) {
    int w = glyph_info(*s, &r);
    for (int p = 0; p < 2; p++) for (int j = 0; j < 8; j++) for (int i = 0; i < w; i++) if (r[j] >> i & 1)
      cv_rect(x + i * 2 + (p ? 0 : 1), y + j * 2 + (p ? 0 : 2), 2, 2, p ? (j < 4 ? col : col2) : C_K);
    x += w * 2 + 2;
  }
  return x;
}
int txtw(const char *s) { const u8 *r; int w = 0; for (; *s; s++) w += glyph_info(*s, &r) + 1; return w ? w - 1 : 0; }
void txtc(int cx, int y, const char *s, int c) { txt(cx - txtw(s) / 2, y, s, c); }
void txtr(int rx, int y, const char *s, int c) { txt(rx - txtw(s), y, s, c); }
int txt_wrap(int x, int y, int w, const char *s, int col, int limit) {
  int n = 0, cx = 0; char word[40];
  while (*s) {
    int l = 0; while (s[l] && s[l] != ' ' && s[l] != '\n' && l < 38) { word[l] = s[l]; l++; }
    word[l] = 0; int ww = txtw(word);
    if (cx && cx + ww > w) { cx = 0; y += 10; }
    if (n + l > limit) { word[clampi(limit - n, 0, l)] = 0; txt(x + cx, y, word, col); return limit; }
    if (l) txt(x + cx, y, word, col);
    cx += ww + 4; n += l; s += l;
    if (*s == '\n') { cx = 0; y += 10; s++; n++; } else if (*s == ' ') { s++; n++; }
  }
  return n;
}
char *fmt(char *b, const char *f, ...) {
  va_list a; va_start(a, f); char *o = b;
  for (; *f; f++) {
    if (*f != '%') { *o++ = *f; continue; }
    f++;
    if (*f == 's') { const char *s = va_arg(a, const char *); if (o - b > 1 && o[-1] == ' ' && (o[-2] == 'a' || o[-2] == 'A') && (o - b == 2 || o[-3] == ' ') && (*s == 'A' || *s == 'E' || *s == 'I' || *s == 'O')) { o[-1] = 'n'; *o++ = ' '; } while (*s) *o++ = *s++; }
    else if (*f == 'c') *o++ = va_arg(a, int);
    else if (*f == 'd' || *f == '2') {
      int v = va_arg(a, int); char t[12]; int n = 0; if (v < 0) { *o++ = '-'; v = -v; }
      do { t[n++] = '0' + v % 10; v /= 10; } while (v);
      if (*f == '2') { if (n < 2) t[n++] = '0'; }
      while (n) *o++ = t[--n];
    } else *o++ = *f;
  }
  *o = 0; va_end(a); return b;
}
