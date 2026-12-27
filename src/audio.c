// Stereo PCM music streamed from ROM by DMA (left = FIFO A, right = FIFO B), effects on the PSG channels.
#include "engine.h"
static const struct { const s8 *l, *r; u32 frames; } tracks[] = MUSIC_TABLE;
static volatile int cur = -1; static volatile u32 left; u8 music_on = 1; static int want = -1;
#define DMA_SND 0xB6400000u

static inline void start(int off) {
  DMACNT(1) = 0; DMACNT(2) = 0;
  DMASAD(1) = (u32)(tracks[cur].l + off); DMADAD(1) = FIFO_A; DMASAD(2) = (u32)(tracks[cur].r + off); DMADAD(2) = FIFO_B;
  DMACNT(1) = DMA_SND; DMACNT(2) = DMA_SND;
}
void audio_init(void) {
  SOUNDCNT_X = 0x80; SOUNDCNT_L = 0xBB44;   // PSG 1, 2 and 4 on both speakers
  SOUNDCNT_H = 2 | 1 << 2 | 1 << 3 | 1 << 9 | 1 << 11 | 1 << 12 | 1 << 15; // PSG 100%, A->left, B->right, timer 0, reset FIFOs
  SOUNDBIAS = 0x4200;
  TM0D = 65536 - 798; TM0CNT = 0x80;                                       // 21024 Hz = 352 samples per frame
}
static volatile u8 pending;
void audio_vblank(void) {
  if (pending) { pending = 0; left = tracks[cur].frames; start(0); return; }   // start on a frame edge so loops are seamless
  if (cur >= 0 && --left == 0) { left = tracks[cur].frames; start(16); }
}
static void apply(void) {
  int t = music_on ? want : -1; if (t == cur) return;
  IME = 0; DMACNT(1) = 0; DMACNT(2) = 0; cur = t; SOUNDCNT_H |= 0x8800;
  pending = cur >= 0;
  IME = 1;
}
void music(int id) { want = id; apply(); }
void music_enable(int on) { music_on = on; apply(); }

// ---- effects: {delay to next step, channel, note/noise, duty<<6|len, envelope}
typedef struct { u8 wait, ch, note, duty, vol, dec; } Step;   // vol 0 ends the list
static const Step fx_data[SFX_COUNT][9] = {
  [SFX_MOVE]  = {{0, 2, 76, 2, 6, 1}},
  [SFX_OK]    = {{3, 2, 76, 2, 9, 2}, {0, 2, 83, 2, 9, 2}},
  [SFX_BACK]  = {{3, 2, 72, 2, 8, 2}, {0, 2, 65, 2, 8, 2}},
  [SFX_CASH]  = {{2, 4, 0x21, 0, 10, 1}, {4, 1, 83, 1, 11, 2}, {0, 1, 88, 1, 12, 5}},
  [SFX_BELL]  = {{9, 1, 88, 2, 9, 5}, {0, 1, 84, 2, 9, 6}},
  [SFX_ERR]   = {{5, 1, 46, 0, 12, 2}, {0, 1, 44, 0, 12, 3}},
  [SFX_TALK]  = {{0, 2, 67, 1, 4, 1}},
  [SFX_WIN]   = {{5, 1, 72, 2, 11, 3}, {5, 1, 76, 2, 11, 3}, {5, 1, 79, 2, 11, 3}, {8, 1, 84, 2, 12, 4}, {5, 1, 79, 2, 11, 3}, {0, 1, 84, 2, 12, 7}},
  [SFX_COIN]  = {{3, 2, 83, 2, 9, 1}, {0, 2, 88, 2, 9, 4}},
  [SFX_SIZZLE]= {{0, 4, 0x02, 0, 4, 1}},
  [SFX_STEP]  = {{0, 4, 0x43, 0, 2, 1}},
  [SFX_BUY]   = {{4, 1, 67, 2, 10, 2}, {4, 1, 71, 2, 10, 2}, {4, 1, 74, 2, 10, 2}, {0, 1, 79, 2, 11, 5}},
  [SFX_POWER] = {{26, 1, 72, 2, 12, 7}, {0, 1, 84, 2, 13, 7}},
  [SFX_SAD]   = {{9, 1, 67, 2, 10, 3}, {9, 1, 66, 2, 10, 3}, {9, 1, 65, 2, 10, 3}, {0, 1, 64, 2, 11, 7}},
  [SFX_SCRUB] = {{0, 4, 0x12, 0, 4, 1}},
};
static struct { const Step *s; u8 t; } voice[2];
void sfx(int id) { int v = fx_data[id][0].ch == 2; voice[v].s = fx_data[id]; voice[v].t = 0; }
static u32 nreg(int n) {
  static const u16 P[12] = {2004, 1891, 1785, 1685, 1591, 1501, 1417, 1337, 1262, 1192, 1125, 1062};
  return 2048 - (P[n % 12] >> (n / 12 - 3));
}
void sfx_tick(void) {
  for (int i = 0; i < 2; i++) while (voice[i].s) {
    if (voice[i].t) { voice[i].t--; break; }
    const Step *s = voice[i].s; u16 e = s->vol << 12 | s->dec << 8;
    if (!s->vol) { voice[i].s = NULL; break; }
    if (s->ch == 1) { SND1SWEEP = 8; SND1CNT = e | s->duty << 6; SND1FREQ = nreg(s->note) | 0x8000; }
    else if (s->ch == 2) { SND2CNT = e | s->duty << 6; SND2FREQ = nreg(s->note) | 0x8000; }
    else { SND4CNT = e; SND4FREQ = s->note | 0x8000; }
    voice[i].t = s->wait; voice[i].s = s->wait ? s + 1 : NULL;
  }
}
