// Three hands-on repair minigames. Each returns a score from 0 to 100.
#include "game.h"
static int lvl;
static void head(const char *title, const char *how) {
  cv_clear(); cv_rect(0, 0, 240, 16, C_BG); cv_titlebar(0, 0, 240, title);
  cv_panel(0, 120, 240, 40, C_CY); txt(8, 126, how, C_W);
}
static void hazard(int x, int y, int w, int h, int c) { cv_rect(x, y, w, h, c); }
static int solder(int joints) {
  static const u8 jx[6] = {104, 128, 96, 146, 150, 118}, jy[6] = {44, 74, 88, 58, 92, 98};
  u8 st[6] = {0}; int cur = 0, heat = 0, tot = 0, ix = 200 * 16, iy = 90 * 16, wait = 0, shake = 0, z0 = 0, z1 = 0, sp = 0, nw = 1; const char *msg = ""; int mc = C_W; int down = 0;
  while (cur < joints || wait) {
    if (nw && cur < joints) { int w = 15 + lvl * 5; z0 = rrange(46, 88 - w); z1 = z0 + w; sp = rrange(20, 27) + cur * 2 - lvl; heat = 0; nw = 0; down = 0;
      cv_rect(8, 137, 224, 18, C_BG); }
    if (!wait) {
      if (key_hit & K_A) down = 1;
      if (down && key_held & K_A) { heat += sp; if (g_frame % 5 == 0) sfx(SFX_SIZZLE); if (heat >= 1600) down = 2; }
      if ((down == 1 && !(key_held & K_A) && heat > 0) || down == 2) {
        int h = heat / 16, mid = (z0 + z1) / 2, s;
        if (down == 2 || h > z1) { s = 15; st[cur] = 2; msg = "BURNT!"; mc = C_R; sfx(SFX_ERR); shake = 12; }
        else if (h < z0) { s = 35; st[cur] = 2; msg = "COLD JOINT"; mc = C_O; sfx(SFX_ERR); shake = 6; }
        else if (absi(h - mid) <= 3 + lvl) { s = 100; st[cur] = 1; msg = "PERFECT!"; mc = C_Y; sfx(SFX_COIN); sparkle_burst(jx[cur], jy[cur], 10); }
        else { s = 82; st[cur] = 1; msg = "NICE"; mc = C_GR; sfx(SFX_OK); sparkle_burst(jx[cur], jy[cur], 4); }
        tot += s; cur++; wait = 34;
      }
    } else if (--wait == 0) { nw = 1; msg = ""; }
    // gauge
    cv_rect(12, 138, 157, 16, C_BG); cv_rect(12, 140, 156, 12, C_K); cv_rect(13, 141, 154, 10, C_P1); hazard(13 + z1 * 154 / 100, 141, 154 - z1 * 154 / 100, 10, C_R); hazard(13 + z0 * 154 / 100, 141, (z1 - z0) * 154 / 100, 10, C_GR);
    int m = (z0 + z1) / 2; cv_rect(13 + (m - 3 - lvl) * 154 / 100, 141, (6 + 2 * lvl) * 154 / 100, 10, C_Y);
    int hx = clampi(13 + heat * 154 / 1600, 13, 165); cv_rect(13, 144, hx - 13, 4, C_O); cv_rect(hx, 139, 2, 14, C_W);
    cv_rect(174, 140, 58, 12, C_BG); txt(174, 142, msg, mc);
    int t = cur < joints ? cur : joints - 1, tx = jx[t] * 16, ty = jy[t] * 16; ix += (tx - ix) / 5; iy += (ty - iy) / 5;
    int jit = down == 1 && !wait ? (int)(g_frame & 1) : 0; r_bgx[2] = shake ? (shake & 2) - 1 : 0; if (shake) shake--;
    sparkle_step(0);
    if (down == 1 && !wait && heat) { int p = g_frame % 24; obj(jx[t] - 4 + isin(p * 8) / 90, jy[t] - 14 - p, S8, T_FX + FX_PUFF, OP_UI, 1, OF_BLEND); }
    obj(ix / 16 - 1 + jit, iy / 16 - 30 + (wait || down != 1 ? -4 : 0), S32, T_FX + FX_IRON, OP_UI, 1, 0);
    for (int i = 0; i < joints; i++) obj(jx[i] - 8, jy[i] - 8, S16, T_FX + (st[i] == 1 ? FX_J_GOOD : st[i] == 2 ? FX_J_BAD : i == cur && down == 1 && !wait ? FX_J_HOT : FX_J_DULL), OP_UI, 2, 0);
    if (cur < joints && !wait) obj(jx[cur] - 8, jy[cur] - 8 , S16, T_FX + FX_RETICLE, OP_UI, 1, 0);
    frame();
  }
  r_bgx[2] = 0; return tot / joints;
}
static int cleaning(void) {
  u8 hp[21]; int left = 63, T = 60 * 12 + lvl * 110, t0 = T, x = 120, y = 60, acc = 0;
  cv_rect(60, 56, 120, 50, C_K); cv_rect(61, 57, 118, 48, C_P1); for (int i = 0; i < 11; i++) { cv_rect(66 + i * 10, 60, 7, 42, C_O); cv_rect(66 + i * 10, 60, 2, 42, C_Y); cv_rect(66 + i * 10, 98, 7, 4, C_K); }
  for (int i = 0; i < 21; i++) hp[i] = 3;
  while (T > 0 && left) {
    int dx = !!(key_held & K_RIGHT) - !!(key_held & K_LEFT), dy = !!(key_held & K_DOWN) - !!(key_held & K_UP);
    int s = key_held & K_A ? 3 : 2; x = clampi(x + dx * s, 62, 178); y = clampi(y + dy * s, 58, 104); T--;
    if (dx || dy) {
      if (++acc % 9 == 0) sfx(SFX_SCRUB);
      if (acc % 4 == 0) for (int i = 0; i < 21; i++) { int cx = 72 + i % 7 * 16, cy = 66 + i / 7 * 15; if (hp[i] && absi(cx - x) < 13 && absi(cy - y) < 12) { hp[i]--; left--; if (!hp[i]) sparkle_burst(cx, cy, 2); } }
    }
    cv_bar(12, 141, 150, 10, T, t0, T < t0 / 4 ? C_R : C_CY); char b[12]; cv_rect(170, 140, 60, 12, C_BG); txt(172, 142, fmt(b, "%d%%", (63 - left) * 100 / 63), C_Y);
    sparkle_step(0); obj(x - 8, y - 8 + ((dx || dy) && g_frame & 4 ? 1 : 0), S16, T_FX + FX_SPONGE, OP_UI, 0, 0);
    if ((dx || dy) && g_frame % 6 < 3) obj(x + rrange(-10, 4), y - 10, S8, T_FX + FX_PUFF, OP_UI, 0, 0);
    for (int i = 0; i < 21; i++) if (hp[i]) obj(64 + i % 7 * 16, 58 + i / 7 * 15, S16, T_FX + (hp[i] == 3 ? FX_DIRT0 : hp[i] == 2 ? FX_DIRT1 : FX_DIRT2), OP_UI, 0, 0);
    frame();
  }
  return (63 - left) * 100 / 63;
}
static int cable(void) {
  static const u8 fx[4] = {FX_A_UP, FX_A_RIGHT, FX_A_DOWN, FX_A_LEFT}; static const u16 key[4] = {K_UP, K_RIGHT, K_DOWN, K_LEFT}; int score = 100;
  for (int r = 0; r < 3; r++) {
    int n = 4 + r + (r == 2), pos = 0, T = 60 * (4 + r / 2) + lvl * 50, t0 = T, shake = 0, hold = 18; u8 seq[8]; for (int i = 0; i < n; i++) seq[i] = rnd(4);
    while ((T > 0 && pos < n) || hold) {
      if (pos < n && T > 0) {
        T--; u16 k = key_hit & (K_UP | K_DOWN | K_LEFT | K_RIGHT);
        if (k == key[seq[pos]]) { pos++; sfx(SFX_MOVE); sparkle_burst(120 - n * 10 + pos * 20 - 10, 78, 3); if (pos == n) sfx(SFX_COIN); }
        else if (k) { score -= 8; shake = 12; sfx(SFX_ERR); }
        if (!T) { score -= 10 * (n - pos); sfx(SFX_ERR); }
      } else hold--;
      cv_bar(12, 141, 150, 10, T, t0, T < t0 / 4 ? C_R : C_CY); char b[16]; cv_rect(170, 140, 62, 12, C_BG); txt(172, 142, fmt(b, "ROW %d/3", r + 1), C_Y);
      sparkle_step(0); int ox = 120 - n * 10 + (shake ? (shake & 2) * 2 - 2 : 0); if (shake) shake--;
      if (pos < n) obj(ox + pos * 20 + 2, 56 + isin(g_frame * 8) / 100, S16, T_FX + FX_DOWNPTR, OP_UI, 0, 0);
      for (int i = 0; i < n; i++) obj(ox + i * 20 + 2, 72, S16, T_FX + (i < pos ? FX_A_OK : fx[seq[i]]), OP_UI, 0, 0);
      frame();
    }
  }
  return clampi(score, 0, 100);
}
int scene_repair(int kind, const Item *it, const char *title) {
  static const char *const how[3] = {"Hold " I_A " to heat, let go in the green!", "Rub the sponge over the dirt! " I_A " = faster", "Seat the ribbon cable: copy the arrows!"};
  int tut = kind < 0; if (tut) kind = 0;
  lvl = tut ? 2 : G.upg[U_BENCH];
  video_reset(); set_fade(32, 0); load_picture(benchv_tiles, BENCHV_NTILES, benchv_map); (void)it;
  head(title, how[kind]); if (!tut) music(MUS_BENCH);
  fade_in(14);
  int s = kind == 0 ? solder(tut ? 3 : 5) : kind == 1 ? cleaning() : cable();
  if (tut) return s;
  const char *v = s >= 92 ? "PERFECT!" : s >= 70 ? "GREAT JOB" : s >= 45 ? "IT WORKS..." : "BOTCHED"; char b[24];
  sfx(s >= 70 ? SFX_WIN : s >= 45 ? SFX_OK : SFX_SAD);
  cv_panel(54, 44, 132, 48, s >= 70 ? C_Y : s >= 45 ? C_CY : C_R); txt2(120 - txtw(v), 51, v, C_W, s >= 70 ? C_Y : s >= 45 ? C_CY : C_R); txtc(120, 76, fmt(b, "QUALITY %d%%", s), C_G);
  for (int i = 0; i < 100; i++) { if (s >= 70 && i % 12 == 0 && i < 60) sparkle_burst(rrange(50, 190), rrange(40, 90), 5); sparkle_step(0); if (i > 20 && key_hit & K_A) break; frame(); }
  fade_out(14); cv_clear(); return s;
}
