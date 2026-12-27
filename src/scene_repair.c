// The repair bench: take the machine apart, fix the one bad part, put it back together.
// Seven faults, each with its own minigame that returns a score from 0 to 100.
#include "game.h"
#include <string.h>
static int lvl;
enum { H_TAP = 0x8000 };
u16 rp_hint;                          // what a perfect player would press now (H_TAP: let go first). Read by the automated play-tests.
static void head(const char *title, const char *how) {
  cv_clear(); cv_rect(0, 0, 240, 16, C_BG); cv_titlebar(0, 0, 240, title);
  cv_panel(0, 120, 240, 40, C_CY); txt(8, 126, how, C_W);
}
static void hazard(int x, int y, int w, int h, int c) { cv_rect(x, y, w, h, c); }
static int solder(int joints) {
  static const u8 jx[6] = {104, 128, 96, 146, 150, 118}, jy[6] = {44, 74, 88, 58, 92, 98};
  u8 st[6] = {0}; int cur = 0, heat = 0, tot = 0, ix = 200 * 16, iy = 90 * 16, wait = 0, shake = 0, z0 = 0, z1 = 0, sp = 0, nw = 1; const char *msg = ""; int mc = C_W; int down = 0;
  while (cur < joints || wait) {
    rp_hint = 0; if (nw && cur < joints) { int w = 15 + lvl * 5; z0 = rrange(46, 88 - w); z1 = z0 + w; sp = rrange(20, 27) + cur * 2 - lvl; heat = 0; nw = 0; down = 0;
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
    if (!wait && cur < joints) rp_hint = down == 0 ? K_A | H_TAP : heat + sp < (z0 + z1) * 8 ? K_A : 0;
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
    rp_hint = 0; for (int i = 0; i < 21; i++) if (hp[i]) { int cx = 72 + i % 7 * 16, cy = 66 + i / 7 * 15; rp_hint = (x < cx - 6 ? K_RIGHT : x > cx + 6 ? K_LEFT : 0) | (y < cy - 5 ? K_DOWN : y > cy + 5 ? K_UP : 0); if (!rp_hint) rp_hint = g_frame & 8 ? K_LEFT : K_RIGHT; break; }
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
      rp_hint = pos < n && T > 0 ? key[seq[pos]] | H_TAP : 0;
      cv_bar(12, 141, 150, 10, T, t0, T < t0 / 4 ? C_R : C_CY); char b[16]; cv_rect(170, 140, 62, 12, C_BG); txt(172, 142, fmt(b, "ROW %d/3", r + 1), C_Y);
      sparkle_step(0); int ox = 120 - n * 10 + (shake ? (shake & 2) * 2 - 2 : 0); if (shake) shake--;
      if (pos < n) obj(ox + pos * 20 + 2, 56 + isin(g_frame * 8) / 100, S16, T_FX + FX_DOWNPTR, OP_UI, 0, 0);
      for (int i = 0; i < n; i++) obj(ox + i * 20 + 2, 72, S16, T_FX + (i < pos ? FX_A_OK : fx[seq[i]]), OP_UI, 0, 0);
      frame();
    }
  }
  return clampi(score, 0, 100);
}
// ---------------------------------------------------------------- the mat: parts, trays, screws
static const char *const part_name[4] = {"SHELL", "BUTTONS", "SCREEN", "BOARD"};
static struct { s16 at, to; } part[4];                 // 0 = in the machine, 256 = in its tray
static u8 screw[4]; static int typ, care, shx;          // screw: 0 = tight .. 100 = out
static const u8 lay_of[4] = {1, 2, 3, 4}; static u8 mini[4];
// A shrunken affine sprite costs the full hardware time of its big box, and four trays blow the per-line sprite budget.
// So a part that rests in its tray is redrawn small in software and shown as one plain 64x64 sprite.
static EWRAM u32 mini_px[4][512];
static int part_px(const u8 *s, int x, int y) {
  static const u8 w[4] = {8, 4, 8, 4}; static const u16 base[4] = {0, 64, 96, 128}; int q = (x > 63) + 2 * (y > 63); x &= 63; y &= 63;
  int t = base[q] + (y >> 3) * w[q] + (x >> 3), b = s[t * 32 + (y & 7) * 4 + ((x & 7) >> 1)]; return x & 1 ? b >> 4 : b & 15;
}
static void part_mini(int p, int on) {
  if (mini[p] == on) return;
  mini[p] = on; const u8 *s = spr_parts + typ * 23040 + lay_of[p] * 4608; u32 dst = OBJVRAM + (T_PARTS + lay_of[p] * 144) * 32;
  if (!on) { vcopy(s, dst, 4608); return; }
  memset(mini_px[p], 0, 2048); u8 *o = (u8 *)mini_px[p];
  for (int y = 0; y < 40; y++) for (int x = 0; x < 40; x++) {
    int sx = x * 96 / 40, sy = y * 96 / 40, c = 0; for (int j = 0; j < 2 && !c; j++) for (int i = 0; i < 2 && !c; i++) c = part_px(s, sx + i, sy + j);
    if (c) { int X = x + 12, Y = y + 12; u8 *d = &o[((Y >> 3) * 8 + (X >> 3)) * 32 + (Y & 7) * 4 + ((X & 7) >> 1)]; *d |= X & 1 ? c << 4 : c; }
  }
  vcopy(mini_px[p], dst, 2048);
}
static void part_draw(int layer, int p, int dx, int dy) {   // layers: 0 back, 1 shell, 2 buttons, 3 screen, 4 board
  static const s8 ox[4] = {-16, 32, -16, 32}, oy[4] = {-16, -16, 32, 32}; static const u8 sz[4] = {S64, S32x64, S64x32, S32}, tl[4] = {0, 64, 96, 128}, hw[4] = {32, 16, 32, 16}, hh[4] = {32, 32, 16, 16};
  int at = p < 0 ? 0 : part[p].at, cx = 120 + dx, cy = 66 + dy, sc = 256 - at * 148 / 256; int tile = T_PARTS + layer * 144, pb = layer == 4 ? OP_DEVB : OP_DEVA;
  if (p >= 0) { part_mini(p, at == 256); if (at == 256) { obj((p & 1 ? 212 : 28) - 32, (p & 2 ? 92 : 43) - 32, S64, tile, pb, 2, 0); return; } }
  if (at) { int tx = p & 1 ? 212 : 28, ty = p & 2 ? 92 : 43; cx += (tx - cx) * at / 256; cy += (ty - cy) * at / 256 - isin(at / 2) / 12; obj_affine(p, sc, isin(at / 2) / (p & 1 ? 24 : -24)); }
  for (int i = 0; i < 4; i++) obj(cx + ox[i] * sc / 256 - hw[i], cy + oy[i] * sc / 256 - hh[i], sz[i], tile + tl[i], pb, 2, at ? OF_AFFN | p << 8 : 0);
}
static int moving(void) { int m = 0; for (int i = 0; i < 4; i++) { int d = part[i].to - part[i].at; if (d) { m = 1; int s = 14 + 3 * G.upg[U_TOOLS]; part[i].at += clampi(d, -s, s); } } return m; }
static int hide = -1;
static void mat_draw(void) {
  static const u8 lay[4] = {2, 3, 1, 4}, pi[4] = {P_BUTTONS, P_SCREEN, P_SHELL, P_BOARD}; int sx = shx ? (shx & 2) - 1 : 0; if (shx) shx--;
  sparkle_step(0);
  for (int i = 0; i < 4; i++) if (screw[i] < 100) { const u8 *q = dev_screws + typ * 8 + i * 2; obj(72 + q[0] - 4 + sx, 18 + q[1] - 4 - (screw[i] > 60 ? (screw[i] - 60) / 8 : 0), S8, T_FX + (screw[i] / 12 & 1 ? FX_SCREW1 : FX_SCREW0), OP_UI, 1, 0); }
  for (int i = 0; i < 4; i++) { int p = pi[i]; if (part[p].at && part[p].at != 256) part_draw(lay[i], p, sx, 0); }
  for (int i = 0; i < 4; i++) { int p = pi[i]; if ((!part[p].at || part[p].at == 256) && p != hide) part_draw(lay[i], p, sx, 0); }
  part_draw(0, -1, sx, 0);
}
static void mat_fade(int n) { for (int i = 0; i <= n; i++) { set_fade(i * 32 / n, 0); mat_draw(); frame(); } }
static void tell(const char *s, const char *s2) { cv_panel(0, 120, 240, 40, C_CY); txt(10, 127, s, C_W); if (s2) txt(10, 142, s2, C_P5); }
static void trays(void) { for (int i = 0; i < 4; i++) { int x = i & 1 ? 212 : 28, y = i & 2 ? 106 : 57; cv_rect(x - 22, y, 44, 9, 0); txtc(x, y, part_name[i], part[i].to ? C_Y : C_P3); } }
static void mat_open(const char *title) { load_picture(matv_tiles, MATV_NTILES, matv_map); cv_clear(); cv_titlebar(0, 0, 240, title); trays(); }
static void turn_screws(int out) {                     // hold A on each screw
  static const u8 ord[4] = {0, 1, 3, 2}; int step = 5 + 3 * G.upg[U_TOOLS], autod = G.upg[U_TOOLS] == 3; int hx = 200 * 16, hy = 100 * 16;
  for (int k = 0; k < 4; k++) {
    int i = ord[k]; const u8 *q = dev_screws + typ * 8 + i * 2; int tx = 72 + q[0], ty = 18 + q[1], turning = 0; if (screw[i] == (out ? 100 : 0)) continue;
    if (!out) { screw[i] = 99; }
    for (;;) {
      hx += (tx * 16 - hx) / 4; hy += (ty * 16 - hy) / 4; int near = absi(hx / 16 - tx) < 4 && absi(hy / 16 - ty) < 4;
      if (near && (autod || key_held & K_A)) { int v = screw[i] + (out ? step : -step); screw[i] = clampi(v, 0, 100); turning = 1; if (g_frame % 5 == 0) sfx(SFX_SCRUB); } else turning = 0;
      rp_hint = K_A; int jit = turning ? isin(g_frame * 40) / 150 : 0;
      obj(hx / 16 - 1 + jit, hy / 16 - 31, S32, T_FX + FX_DRIVER, OP_UI, 0, 0); mat_draw(); frame();
      if (screw[i] == (out ? 100 : 0)) { sfx(SFX_COIN); sparkle_burst(tx, ty, 3); break; }
    }
  }
  rp_hint = 0;
}
static void teardown(int target, int tut) {
  char b[64]; tell(tut ? "First, get inside. Hold " I_A " to undo each screw." : "Hold " I_A " to undo the screws", tut ? "Take your time. Screws don't mind waiting." : NULL); turn_screws(1);
  for (int p = 0; p < 4; p++) {
    if (p == target) continue;
    int right = p & 1; u16 want = right ? K_RIGHT : K_LEFT; tell(fmt(b, "Pull out the %s: press %s", part_name[p], right ? I_RIGHT : I_LEFT), tut ? "Each part has its own tray." : NULL);
    for (int f = 0;; f++) {
      rp_hint = want | H_TAP; obj(112 + (right ? 1 : -1) * (f / 4 % 6), 58, S16, T_FX + (right ? FX_A_RIGHT : FX_A_LEFT), OP_UI, 0, 0); mat_draw(); u16 k = key_hit; frame();
      if (k & want) break; if (k & (K_LEFT | K_RIGHT)) { sfx(SFX_ERR); shx = 10; care -= 4; }
    }
    sfx(SFX_BUY); part[p].to = 256; rp_hint = 0; while (moving()) { mat_draw(); frame(); } trays();
  }
}
static void assemble(int target, int tut) {
  char b[64]; int cx = 0, cy = 0; static const u8 ord[4] = {P_BOARD, P_SCREEN, P_BUTTONS, P_SHELL};
  for (int k = 0; k < 4; k++) {
    int p = ord[k]; if (p == target) continue;
    int left = 0; for (int i = 0; i < 4; i++) left += part[i].at != 0;
    tell(tut || left == 1 ? fmt(b, "Now put back the %s", part_name[p]) : left == 3 ? "Which part goes in first?" : "And what goes in next?", "D-pad: choose a tray   " I_A ": place it");
    for (int f = 0;; f++) {
      int s = cy * 2 + cx; rp_hint = s == p ? K_A | H_TAP : ((p & 1) != cx ? (cx ? K_LEFT : K_RIGHT) : (cy ? K_UP : K_DOWN)) | H_TAP;
      obj((cx ? 212 : 28) + 6, (cy ? 92 : 43) + 2 + isin(f * 6) / 100, S16, T_FX + FX_CURSOR, OP_UI, 0, 0); mat_draw(); u16 h = key_hit; frame();
      if (h & K_LEFT && cx) { cx = 0; sfx(SFX_MOVE); } if (h & K_RIGHT && !cx) { cx = 1; sfx(SFX_MOVE); } if (h & K_UP && cy) { cy = 0; sfx(SFX_MOVE); } if (h & K_DOWN && !cy) { cy = 1; sfx(SFX_MOVE); }
      if (h & K_A) { if (s == p) break; sfx(SFX_ERR); if (part[s].at) { shx = 10; care -= 5; tell(fmt(b, "Not yet! The %s goes in before that.", part_name[p]), "D-pad: choose a tray   " I_A ": place it"); } }
    }
    sfx(SFX_BUY); part[p].to = 0; rp_hint = 0; while (moving()) { mat_draw(); frame(); } sfx(SFX_OK); sparkle_burst(120, 66, 5); trays();
  }
  tell("Close it up. Hold " I_A " to tighten the screws", NULL); turn_screws(0);
}
// ---------------------------------------------------------------- minigames that happen right on the mat
static int panel_fit(void) {                           // stop the drifting screen on the centre lines, twice
  int tot = 0; char b[40];
  for (int r = 0; r < 2; r++) {
    int ph = rnd(256), dx = 0, dy = -26, ax = 0; tell(r ? "Now the glass. Same again!" : "Press " I_A " when the new screen lines up", NULL); cv_rect(120, 20, 1, 92, C_CY);
    for (int f = 0, hold = 0;; f++) {
      int sp = 6 - lvl + r; if (sp < 2) sp = 2; if (!hold) { ph += sp; if (ax == 0) dx = isin(ph) * 38 / 256; else dy = isin(ph) * 24 / 256; }
      int d = ax ? dy : dx, nd = ax ? isin(ph + sp) * 24 / 256 : isin(ph + sp) * 38 / 256; (void)d; rp_hint = !hold && absi(nd) <= 1 ? K_A | H_TAP : 0;
      hide = P_SCREEN; int save = part[P_SCREEN].at; part_draw(3, -1, dx, dy); hide = P_SCREEN; mat_draw(); part[P_SCREEN].at = save; u16 k = key_hit; frame();
      if (hold && --hold == 0) { ph = rnd(256); if (++ax == 2) break; cv_rect(120, 20, 1, 92, 0); cv_rect(74, 66, 92, 1, C_CY); }
      else if (!hold && k & K_A) { int e = absi(ax ? dy : dx) * (ax ? 3 : 2), s = clampi(106 - e * 7 + lvl * 2, 0, 100); tot += s; hold = 26; sfx(s >= 90 ? SFX_COIN : s > 50 ? SFX_OK : SFX_ERR); if (s > 80) sparkle_burst(120 + dx, 66 + dy, 6); cv_rect(8, 141, 200, 10, C_BG); txt(10, 142, s >= 92 ? "PERFECT!" : fmt(b, "%d%% straight", s), s >= 70 ? C_Y : C_O); }
    }
    cv_rect(74, 66, 92, 1, 0); hide = -1; sfx(SFX_BUY);
  }
  return tot / 4;
}
static int pads(void) {                                 // watch the pads light up, then repeat
  static const u8 fx[4] = {FX_A_UP, FX_A_RIGHT, FX_A_DOWN, FX_A_LEFT}; static const u16 key[4] = {K_UP, K_RIGHT, K_DOWN, K_LEFT}; static const s8 px[4] = {0, 24, 0, -24}, py[4] = {-24, 0, 24, 0}; int score = 100; u8 seq[6];
  for (int r = 0; r < 3; r++) {
    int n = 3 + r - (lvl > 1), pos = 0, lit = -1, lt = 0, T = 0, bad = 0; for (int i = 0; i < n; i++) seq[i] = rnd(4);
    tell("Watch the new pads...", NULL); int show = 1, slot = 30 + lvl * 3;
    while (pos < n || lt) {
      T++; rp_hint = 0; u16 k = key_hit & (K_UP | K_DOWN | K_LEFT | K_RIGHT);
      if (show) { int s = (T - 20) / slot, q = (T - 20) % slot; lit = T >= 20 && s < n && q < slot - 8 ? seq[s] : -1; if (T >= 20 && s < n && q == 0) sfx(SFX_TALK); if (T >= 20 + n * slot) { show = 0; lit = -1; tell("Your turn! Press them in the same order.", NULL); } }
      else {
        if (lt && --lt == 0) lit = -1;
        if (pos < n) { rp_hint = key[seq[pos]] | H_TAP; for (int i = 0; i < 4; i++) if (k & key[i]) { lit = i; lt = 14; if (seq[pos] == i) { bad = 0; pos++; sfx(SFX_MOVE); sparkle_burst(120 + px[i], 66 + py[i], 3); if (pos == n) sfx(SFX_COIN); } else { bad = 14; score -= 9; shx = 10; sfx(SFX_ERR); } break; } }
      }
      if (bad) bad--;
      for (int i = 0; i < n; i++) cv_rect(104 + i * 12, 144, 8, 6, i < pos ? C_GR : C_P1);
      for (int i = 0; i < 4; i++) obj(112 + px[i], 58 + py[i] - (lit == i ? 2 : 0), S16, T_FX + (lit == i ? (bad ? fx[i] : FX_A_OK) : fx[i]), OP_UI, 0, 0);
      mat_draw(); frame();
    }
  }
  return clampi(score, 0, 100);
}
static int voltage(void) {                              // keep the needle inside the moving zone
  int nx = 40 * 64, v = 0, zc = 100, T = 60 * 8, in = 0, W = 17 + lvl * 4, drift = 0; tell("Hold " I_LEFT I_RIGHT " to keep the needle in the green", NULL); char b[16];
  cv_panel(16, 88, 208, 24, C_P5);
  for (int f = 0; f < T; f++) {
    zc = 104 + isin(f) * 40 / 256 + isin(f * 2 + 60) * 22 / 256; if (f % 40 == 0) drift = rrange(-3, 3);
    v += (key_held & K_RIGHT ? 9 : 0) - (key_held & K_LEFT ? 9 : 0) + drift; v = v * 15 / 16; nx = clampi(nx + v, 4 * 64, 200 * 64); int n = nx / 64, ok = absi(n - zc) <= W; in += ok;
    int e = nx + v * 8 - zc * 64; rp_hint = e < -200 ? K_RIGHT : e > 200 ? K_LEFT : 0;
    cv_rect(19, 90, 202, 20, C_K); cv_rect(20, 92, 200, 16, C_P1); cv_rect(18 + zc - W, 92, W * 2, 16, ok ? C_GR : C_O); cv_rect(17 + n, 90, 3, 20, C_W); if (ok && f % 20 == 0) sfx(SFX_TALK);
    cv_bar(12, 141, 150, 10, T - f, T, C_CY); cv_rect(170, 140, 60, 12, C_BG); txt(172, 142, fmt(b, "%d%%", in * 100 / (f + 1)), C_Y);
    mat_draw(); frame();
  }
  cv_rect(16, 88, 208, 24, 0); trays(); return clampi(in * 108 / T, 0, 100);
}
static int crack(void) {                                // steer the glue along the crack
  int a = 5 + (int)rnd(4), ph = rnd(256), y = 66 * 16, err = 0, n = 0; tell("Glue the crack: steer with " I_UP I_DOWN, NULL); char b[16];
  #define CRK(x) (66 + isin(((x) - 80) * a / 2 + ph) * 9 / 256 + isin((x) * 7) * 3 / 256)
  for (int x = 80; x < 160; x++) { cv_rect(x, CRK(x) - 1, 1, 3, C_K); cv_px(x, CRK(x), C_R); }
  y = CRK(80) * 16;
  for (int f = 0; f < 60; f++) { obj(80 - 1, y / 16 - 31, S32, T_FX + FX_PEN, OP_UI, 0, 0); mat_draw(); frame(); }
  int sp = 7 - lvl; for (int f = 0, x = 80; x < 160; f++) {
    y += (key_held & K_DOWN ? 14 : 0) - (key_held & K_UP ? 14 : 0); y = clampi(y, 48 * 16, 86 * 16); int t = CRK(x + 1), d = absi(y / 16 - CRK(x)); rp_hint = y / 16 < t ? K_DOWN : y / 16 > t ? K_UP : 0;
    if (f % sp == 0) { cv_rect(x, y / 16 - 1, 1, 3, d <= 2 + lvl / 2 ? C_CY : C_O); err += clampi((d - 1 - lvl / 2) * 14, 0, 100); n++; x++; if (x % 6 == 0) sfx(SFX_SIZZLE); cv_rect(170, 140, 60, 12, C_BG); txt(172, 142, fmt(b, "%d%%", 100 - err / n), C_Y); cv_bar(12, 141, 150, 10, x - 80, 80, C_CY); }
    obj(x - 1, y / 16 - 31, S32, T_FX + FX_PEN, OP_UI, 0, 0); mat_draw(); frame();
  }
  for (int i = 0; i < 40; i++) { if (i == 5) sparkle_burst(120, 66, 14); mat_draw(); frame(); }
  cv_rect(72, 40, 96, 60, 0); return 100 - err / n;
}
// ---------------------------------------------------------------- one whole repair
int scene_repair(int kind, const Item *it, const char *title) {
  static const char *const how[7] = {"Hold " I_A " to heat, let go in the green!", "Rub the sponge over the dirt! " I_A " = faster", "Seat the ribbon cable: copy the arrows!", "", "", "", ""};
  int tut = kind < 0; if (tut) kind = 0;
  int target = faults[kind].part; lvl = tut ? 2 : G.upg[U_BENCH]; typ = it->type; care = 100; shx = 0; hide = -1; rp_hint = 0;
  memset(part, 0, sizeof part); memset(mini, 0, sizeof mini); memset(screw, 0, sizeof screw);
  video_reset(); set_fade(32, 0); mat_open(title); dma3(spr_parts + typ * 23040, (void *)(OBJVRAM + T_PARTS * 32), 23040);
  obj_pal(OP_DEVA, (it->flags & IF_GOLD ? pal_devgold : pal_dev) + typ * 16); obj_pal(OP_DEVB, pal_board); music(MUS_BENCH);
  tell("", NULL); for (int i = 0; i <= 14; i++) { set_fade(32 - i * 32 / 14, 0); mat_draw(); frame(); }
  teardown(target, tut);
  tell(faults[kind].part_msg, I_A " start the repair"); sfx(SFX_BELL);
  for (int f = 0;; f++) { rp_hint = f > 20 ? K_A | H_TAP : 0; obj(112, 30 + isin(f * 6) / 70, S16, T_FX + FX_B_IDEA, OP_UI, 0, 0); if (f % 40 == 0) sparkle_burst(120, 66, 4); mat_draw(); u16 k = key_hit; frame(); if (f > 20 && k & K_A) break; }
  sfx(SFX_OK); rp_hint = 0; int s;
  if (kind < 3) {
    mat_fade(8); load_picture(benchv_tiles, BENCHV_NTILES, benchv_map); head(title, how[kind]); fade_in(8);
    s = kind == 0 ? solder(tut ? 3 : 5) : kind == 1 ? cleaning() : cable(); rp_hint = 0;
    fade_out(8); mat_open(title); tell("", NULL); for (int i = 0; i <= 8; i++) { set_fade(32 - i * 4, 0); mat_draw(); frame(); }
  } else s = kind == 3 ? panel_fit() : kind == 4 ? pads() : kind == 5 ? voltage() : crack();
  rp_hint = 0; sfx(SFX_WIN); sparkle_burst(120, 66, 14); assemble(target, tut);
  // ---- moment of truth
  s = s * clampi(care, 60, 100) / 100; const char *v = s >= 92 ? "PERFECT!" : s >= 70 ? "GREAT JOB" : s >= 45 ? "IT WORKS..." : "BOTCHED"; char b[24];
  tell("Power on...", NULL); for (int i = 0; i < 34; i++) { mat_draw(); frame(); }
  sfx(s >= 45 ? SFX_POWER : SFX_SAD); if (s >= 45) for (int i = 8; i >= 0; i--) { set_fade(i * 2, 0x7FFF); mat_draw(); frame(); }
  if (s >= 70) sfx(SFX_WIN);
  cv_panel(0, 116, 240, 44, s >= 70 ? C_Y : s >= 45 ? C_CY : C_R); txt2(120 - txtw(v), 122, v, C_W, s >= 70 ? C_Y : s >= 45 ? C_CY : C_R); txtc(120, 144, fmt(b, "QUALITY %d%%", s), C_G);
  for (int i = 0; i < 150; i++) { rp_hint = i > 30 ? K_A | H_TAP : 0; if (s >= 70 && i % 12 == 0 && i < 72) sparkle_burst(rrange(80, 160), rrange(30, 100), 5); mat_draw(); u16 k = key_hit; frame(); if (i > 30 && k & K_A) break; }
  rp_hint = 0; mat_fade(14); cv_clear(); return s;
}
