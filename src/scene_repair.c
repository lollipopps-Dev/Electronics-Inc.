// The repair bench: take the machine apart, fix the one bad part, put it back together.
// Nine faults, each with its own minigame that returns a score from 0 to 100.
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
static int typ, art;                                    // art: which set of drawings
static const char *pname(int p) { static const char *const n[4] = {"SHELL", "BUTTONS", "SCREEN", "BOARD"}; return p == 2 && is_console(typ) ? "DRIVE" : n[p]; }
static struct { s16 at, to; } part[4];                 // 0 = in the machine, 256 = in its tray
static int turn;                                        // 0 = facing up .. 128 = lying on its face
static u8 lit; static u8 screw[4]; static int care, shx;          // screw: 0 = tight .. 100 = out
static const u8 lay_of[4] = {1, 2, 3, 4}; static u8 mini[4];
// A shrunken affine sprite costs the full hardware time of its big box, and four trays blow the per-line sprite budget.
// So a part that rests in its tray is redrawn small in software and shown as one plain 64x64 sprite.
static EWRAM u32 mini_px[4][512];
static int part_px(const u8 *s, int x, int y) {
  static const u8 w[4] = {8, 4, 8, 4}; static const u16 base[4] = {0, 64, 96, 128}; int q = (x > 63) + 2 * (y > 63); x &= 63; y &= 63;
  int t = base[q] + (y >> 3) * w[q] + (x >> 3), b = s[t * 32 + (y & 7) * 4 + ((x & 7) >> 1)]; return x & 1 ? b >> 4 : b & 15;
}
static const u8 *layer_src(int l) { return spr_parts + art * PARTS_SIZE + (l == 3 && !lit ? 6 : l) * 4608; }
static void part_mini(int p, int on) {
  if (mini[p] == on) return;
  mini[p] = on; const u8 *s = layer_src(lay_of[p]); u32 dst = OBJVRAM + (T_PARTS + lay_of[p] * 144) * 32;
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
static void screws_draw(int w, int sx) {
  for (int i = 0; i < 4; i++) if (screw[i] < 100) { const u8 *q = dev_screws + art * 8 + i * 2; obj(120 + (q[0] - 48) * w / 256 - 4 + sx, 18 + q[1] - 4 - (screw[i] > 60 ? (screw[i] - 60) / 8 : 0), S8, T_FX + (screw[i] / 12 & 1 ? FX_SCREW1 : FX_SCREW0), OP_UI, 1, 0); }
}
static void turned_draw(int sx) {                       // the closed machine at any angle, seen from above
  static const s8 ox[4] = {-16, 32, -16, 32}, oy[4] = {-16, -16, 32, 32}; static const u8 sz[4] = {S64, S32x64, S64x32, S32}, tl[4] = {0, 64, 96, 128}, hw[4] = {32, 16, 32, 16}, hh[4] = {32, 32, 16, 16}, front[4] = {2, 3, 1, 0};
  for (int p = 0; p < 4; p++) if (part[p].at) part_draw(lay_of[p], p, sx, 0);
  int w = isin(64 + turn), aw = absi(w) < 12 ? 12 : absi(w), lift = isin(turn) / 32, flat = aw == 256; if (!flat) obj_affine2(4, aw, 256); if (w < 0) screws_draw(aw, sx);
  for (int k = w < 0 ? 3 : 0; k < 4; k++) if (k == 3 || !part[front[k] - 1].at) for (int i = 0; i < 4; i++) obj(120 + sx + ox[i] * aw / 256 - hw[i], 66 - lift + oy[i] - hh[i], sz[i], T_PARTS + front[k] * 144 + tl[i], OP_DEVA, 2, flat ? 0 : OF_AFFN | 4 << 8);
}
static void mat_draw(void) {
  static const u8 lay[4] = {2, 3, 1, 4}, pi[4] = {P_BUTTONS, P_SCREEN, P_SHELL, P_BOARD}; int sx = shx ? (shx & 2) - 1 : 0; if (shx) shx--;
  sparkle_step(0); if (turn) { turned_draw(sx); return; }
  for (int i = 0; i < 4; i++) { int p = pi[i]; if (part[p].at && part[p].at != 256) part_draw(lay[i], p, sx, 0); }
  for (int i = 0; i < 4; i++) { int p = pi[i]; if ((!part[p].at || part[p].at == 256) && p != hide) part_draw(lay[i], p, sx, 0); }
  part_draw(0, -1, sx, 0);
}
static void mat_fade(int n) { for (int i = 0; i <= n; i++) { set_fade(i * 32 / n, 0); mat_draw(); frame(); } }
static void tell(const char *s, const char *s2) { cv_panel(0, 120, 240, 40, C_CY); txt(10, 127, s, C_W); if (s2) txt(10, 142, s2, C_P5); }
static void trays(void) { for (int i = 0; i < 4; i++) { int x = i & 1 ? 212 : 28, y = i & 2 ? 106 : 57; cv_rect(x - 22, y, 44, 9, 0); txtc(x, y, pname(i), part[i].to ? C_Y : C_P3); } }
static void mat_open(const char *title) { load_picture(matv_tiles, MATV_NTILES, matv_map); cv_clear(); cv_titlebar(0, 0, 240, title); trays(); }
static void turn_over(const char *s, const char *s2) {   // flip the machine; s = NULL: no key needed
  int back = turn == 0; u16 want = back ? K_RIGHT : K_LEFT;
  if (s) { tell(s, s2); for (int f = 0;; f++) { rp_hint = want | H_TAP; obj(112 + (back ? 1 : -1) * (f / 4 % 6), 58, S16, T_FX + (back ? FX_A_RIGHT : FX_A_LEFT), OP_UI, 0, 0); mat_draw(); u16 k = key_hit; frame(); if (k & want) break; } }
  rp_hint = 0; sfx(SFX_BUY); int st = 4 + G.upg[U_TOOLS];
  for (int a = 0, half = 0; a < 128;) { a += st; if (a > 128) a = 128; if (!half && a >= 64) { half = 1; vcopy(layer_src(back ? 5 : 0), OBJVRAM + T_PARTS * 32, 4608); } turn = back ? a : 128 - a; mat_draw(); frame(); }
  sfx(SFX_STEP);
}
static void turn_screws(int out) {                     // hold A on each screw
  static const u8 ord[4] = {0, 1, 3, 2}; int step = 5 + 3 * G.upg[U_TOOLS], autod = G.upg[U_TOOLS] == 3; int hx = 200 * 16, hy = 100 * 16;
  for (int k = 0; k < 4; k++) {
    int i = ord[k]; const u8 *q = dev_screws + art * 8 + i * 2; int tx = 72 + q[0], ty = 18 + q[1], turning = 0; if (screw[i] == (out ? 100 : 0)) continue;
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
  char b[64]; turn_over("Screws are on the back. Turn it over: " I_RIGHT, tut ? "Every machine opens from behind." : NULL);
  tell("Hold " I_A " to undo the screws", tut ? "Take your time. Screws don't mind waiting." : NULL); turn_screws(1);
  turn_over("All loose! Turn it face up again: " I_LEFT, NULL);
  for (int p = 0; p < 4; p++) {
    if (p == target) continue;
    int right = p & 1; u16 want = right ? K_RIGHT : K_LEFT; tell(fmt(b, "Pull out the %s: press %s", pname(p), right ? I_RIGHT : I_LEFT), tut ? "Each part has its own tray." : NULL);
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
    tell(tut || left == 1 ? fmt(b, "Now put back the %s", pname(p)) : left == 3 ? "Which part goes in first?" : "And what goes in next?", "D-pad: choose a tray   " I_A ": place it");
    for (int f = 0;; f++) {
      int s = cy * 2 + cx; rp_hint = s == p ? K_A | H_TAP : ((p & 1) != cx ? (cx ? K_LEFT : K_RIGHT) : (cy ? K_UP : K_DOWN)) | H_TAP;
      obj((cx ? 212 : 28) + 6, (cy ? 92 : 43) + 2 + isin(f * 6) / 100, S16, T_FX + FX_CURSOR, OP_UI, 0, 0); mat_draw(); u16 h = key_hit; frame();
      if (h & K_LEFT && cx) { cx = 0; sfx(SFX_MOVE); } if (h & K_RIGHT && !cx) { cx = 1; sfx(SFX_MOVE); } if (h & K_UP && cy) { cy = 0; sfx(SFX_MOVE); } if (h & K_DOWN && !cy) { cy = 1; sfx(SFX_MOVE); }
      if (h & K_A) { if (s == p) break; sfx(SFX_ERR); if (part[s].at) { shx = 10; care -= 5; tell(fmt(b, "Not yet! First comes the %s.", pname(p)), "D-pad: choose a tray   " I_A ": place it"); } }
    }
    sfx(SFX_BUY); part[p].to = 0; rp_hint = 0; while (moving()) { mat_draw(); frame(); } sfx(SFX_OK); sparkle_burst(120, 66, 5); trays();
  }
  turn_over("All in! Turn it over: " I_RIGHT, NULL); tell("Hold " I_A " to tighten the screws", NULL); turn_screws(0); turn_over(NULL, NULL);
}
// ---------------------------------------------------------------- minigames that happen right on the mat
static int panel_fit(void) {                           // stop the sliding screen on the centre lines
  int tot = 0; char b[64];
  for (int ax = 0; ax < 2; ax++) {
    int amp = ax ? 22 * 16 : 34 * 16, p = -amp, v = 15 - lvl * 2, hold = 0, dx = 0, dy = -22;      // steady and slow: under one pixel per frame
    tell(ax ? "Now up and down. Press " I_A " at the line!" : fmt(b, "Press " I_A " when the %s is on the line", is_console(typ) ? "drive" : "screen"), "Close is fine. Miss it? Just try again.");
    if (ax) { cv_rect(66, 66, 108, 1, C_CY); cv_rect(64, 62, 4, 9, C_GR); cv_rect(172, 62, 4, 9, C_GR); } else { cv_rect(120, 18, 1, 98, C_CY); cv_rect(116, 18, 9, 3, C_GR); cv_rect(116, 114, 9, 3, C_GR); }
    for (;;) {
      if (!hold) { p += v; if (p >= amp) { p = amp; v = -absi(v); } if (p <= -amp) { p = -amp; v = absi(v); } }
      int d = p / 16; if (ax) { dx = 0; dy = d; } else dx = d;
      rp_hint = !hold && absi(d) <= 1 ? K_A | H_TAP : 0; hide = P_SCREEN; part_draw(3, -1, dx, dy); mat_draw(); u16 k = key_hit; frame();
      if (hold) { if (--hold == 0) break; }
      else if (k & K_A) {
        int e = absi(d); if (e > 12) { sfx(SFX_ERR); shx = 8; care -= 2; cv_rect(8, 126, 224, 28, C_BG); txt(10, 127, "Too far off. Have another go!", C_O); continue; }
        int s = e <= 3 ? 100 : 100 - (e - 3) * 5; tot += s; hold = 30; sfx(s >= 90 ? SFX_COIN : SFX_OK); sparkle_burst(120 + dx, 66 + dy, 6); cv_rect(8, 126, 224, 28, C_BG); txt(10, 127, e <= 3 ? "PERFECT!" : "Nice fit!", C_Y);
      }
    }
    if (ax) { cv_rect(64, 62, 112, 9, 0); } else cv_rect(116, 18, 9, 99, 0);
  }
  hide = -1; sfx(SFX_BUY); return tot / 2;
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
static int crack(void) {                                // hold A to lay glue, steer along the crack, stop whenever you like
  const u8 *q = dev_crack + art * 4; int X0 = 72 + q[0], X1 = 72 + q[1], cy = 18 + q[2], ph = rnd(256), n = 0, err = 0, tol = 3 + lvl / 2; char b[16];
  tell("The crack runs across the back...", NULL); turn_over(NULL, NULL); tell("Hold " I_A " to squeeze the glue. Steer: " I_UP I_DOWN, NULL);
  #define CRK(x) (cy + isin(((x) - X0) * 3 + ph) * 4 / 256 + isin((x) * 11) / 256)
  for (int x = X0; x < X1; x++) { cv_rect(x, CRK(x) - 1, 1, 3, C_K); cv_px(x, CRK(x), C_R); }
  int y = CRK(X0) * 16, t = 0; for (int x = X0; x < X1;) {
    y += (key_held & K_DOWN ? 10 : 0) - (key_held & K_UP ? 10 : 0); y = clampi(y, (cy - 14) * 16, (cy + 14) * 16);
    int on = key_held & K_A, aim = CRK(x + 1 < X1 ? x + 1 : x), d = absi(y / 16 - CRK(x)); rp_hint = K_A | (y / 16 < aim ? K_DOWN : y / 16 > aim ? K_UP : 0);
    if (on && ++t >= 5) { t = 0; cv_rect(x, y / 16 - 1, 1, 3, d <= tol ? C_CY : C_O); err += clampi((d - tol) * 10, 0, 100); n++; x++; if (x % 6 == 0) sfx(SFX_SIZZLE);
      cv_rect(170, 140, 60, 12, C_BG); txt(172, 142, fmt(b, "%d%%", 100 - err / n), C_Y); cv_bar(12, 141, 150, 10, x - X0, X1 - X0, C_CY); }
    obj(x - 1, y / 16 - 31 - (on ? 0 : 3), S32, T_FX + FX_PEN, OP_UI, 0, 0); mat_draw(); frame();
  }
  rp_hint = 0; for (int i = 0; i < 40; i++) { if (i == 5) sparkle_burst(120, cy, 14); mat_draw(); frame(); }
  cv_rect(X0 - 2, cy - 18, X1 - X0 + 4, 36, 0); turn_over(NULL, NULL); return 100 - err / n;
}
// ---------------------------------------------------------------- loose battery: match the plugs to the sockets
static const s16 plug_spr[3] = {FX_PLUGR, FX_PLUGB, FX_PLUGY}; static const u8 plug_col[3] = {C_R, C_B, C_Y}, sock_y[3] = {47, 67, 87};
static void wires(const s8 *end, int cur, int cx, int cyy) {
  cv_rect(90, 34, 66, 68, 0);
  for (int i = 0; i < 3; i++) { int x = i == cur ? cx : end[i] >= 0 ? 144 : 104, y = i == cur ? cyy : end[i] >= 0 ? sock_y[end[i]] : sock_y[i], y0 = sock_y[i], xm = 94 + i * 4; if (i != cur && end[i] < 0) x = xm;
    cv_rect(90, y0 - 1, xm - 90 + 2, 2, plug_col[i]); cv_rect(xm, y0 < y ? y0 - 1 : y - 1, 2, absi(y - y0) + 2, plug_col[i]); if (x > xm) cv_rect(xm, y - 1, x - xm, 2, plug_col[i]); }
}
static int battery(void) {
  int sc = 100; char b[48]; static const char *const sign[3] = {"+", "-", "T"};
  for (int r = 0; r < 2; r++) {
    u8 sock[3] = {0, 1, 2}; s8 end[3] = {-1, -1, -1}; for (int i = 2; i > 0; i--) { int j = rnd(i + 1), t = sock[i]; sock[i] = sock[j]; sock[j] = t; }
    int peek = r ? 130 + lvl * 25 : 0, cover = -1, sel = 1, cur = 0, x = 112 * 16, y = sock_y[1] * 16, slide = 0, first = 1, redraw = 1;
    cv_rect(40, 32, 44, 72, C_K); cv_rect(41, 33, 42, 70, r ? C_P3 : C_GR); cv_rect(41, 33, 42, 10, C_BG); txtc(62, 34, is_console(typ) ? "POWER" : r ? "SAVE" : "3 VOLT", C_W); for (int i = 0; i < 3; i++) { cv_rect(80, sock_y[i] - 4, 10, 8, C_K); cv_rect(81, sock_y[i] - 3, 8, 6, plug_col[i]); txt(68, sock_y[i] - 4, sign[i], C_W); }
    cv_rect(8, 126, 224, 28, C_BG); txt(10, 126, r ? "Remember these! The cover goes on soon." : "Match each plug to its socket", C_W);
    while (cur < 3 || slide) {
      if (peek && --peek == 0) { redraw = 1; sfx(SFX_STEP); cv_rect(8, 126, 224, 12, C_BG); txt(10, 126, "Now plug them in from memory", C_W); }
      int hid = r && !peek; if (hid != cover || redraw) { cover = hid; redraw = 0; cv_rect(158, 34, 40, 68, C_K); cv_rect(159, 35, 38, 66, C_P1); for (int i = 0; i < 3; i++) { int open = !hid || end[sock[i]] == i; cv_rect(160, sock_y[i] - 8, 30, 16, C_K); cv_rect(161, sock_y[i] - 7, 28, 14, open ? plug_col[sock[i]] : C_P3); txtc(176, sock_y[i] - 4, open ? sign[sock[i]] : "?", C_W); } }
      int busy = r && peek && first; if (!peek) first = 0;
      u16 k = busy ? 0 : key_hit; rp_hint = 0; int oy = y;
      if (cur < 3 && !slide) {
        if (k & K_UP && sel) { sel--; sfx(SFX_MOVE); } if (k & K_DOWN && sel < 2) { sel++; sfx(SFX_MOVE); }
        int near = absi(y - sock_y[sel] * 16) < 20; if (!busy) rp_hint = sock[sel] == cur ? (near ? K_A | H_TAP : 0) : (end[cur] < 0 && sock[0] == cur ? K_UP : sock[2] == cur ? K_DOWN : sel ? K_UP : K_DOWN) | H_TAP;
        if (k & K_A) { if (sock[sel] == cur) slide = 1; else { sfx(SFX_ERR); sc -= 10; sparkle_burst(152, sock_y[sel], 6); if (r) { peek = 50; redraw = 1; } cv_rect(8, 126, 224, 12, C_BG); txt(10, 126, "Zap! Wrong socket.", C_O); } }
      }
      y += (sock_y[sel] * 16 - y) / 3; if (absi(y - sock_y[sel] * 16) < 8) y = sock_y[sel] * 16;
      if (slide) { x += 64; if (x >= 144 * 16) { end[cur] = sel; slide = 0; x = 112 * 16; cur++; sfx(SFX_COIN); sparkle_burst(156, sock_y[sel], 6); redraw = 1; } }
      if (oy != y || slide || redraw || !(g_frame & 15)) wires(end, cur, x / 16, y / 16);
      cv_rect(8, 140, 224, 12, C_BG); if (cur < 3 && !busy) txt(10, 141, fmt(b, "%s plug:   " I_UP I_DOWN " choose    " I_A " plug in", cur == 0 ? "Red +" : cur == 1 ? "Blue -" : "Yellow T"), C_P5);
      sparkle_step(0); for (int i = 0; i < 3; i++) if (end[i] >= 0) obj(144, sock_y[end[i]] - 8, S16, T_FX + plug_spr[i], OP_UI, 0, 0); if (cur < 3) obj(x / 16, y / 16 - 8, S16, T_FX + plug_spr[cur], OP_UI, 0, 0); frame();
    }
    for (int i = 0; i < 24; i++) { sparkle_step(0); for (int j = 0; j < 3; j++) obj(144, sock_y[end[j]] - 8, S16, T_FX + plug_spr[j], OP_UI, 0, 0); frame(); }
  }
  return clampi(sc, 0, 100);
}
// ---------------------------------------------------------------- software: find the bugs hiding in the code
static void code_cell(int i, int v, int st) { static const char hx[] = "0123456789ABCDEF"; char b[3] = {hx[v >> 4], hx[v & 15], 0}; int x = 50 + i % 8 * 18, y = 35 + i / 8 * 14; cv_rect(x, y, 17, 13, st & 2 ? C_CY : C_BG); cv_rect(x + 1, y + 1, 15, 11, st & 1 ? C_R : C_BG); txtc(x + 8, y + 2, b, st & 1 ? C_W : C_GR); }
static int bugs(void) {
  enum { N = 6 }; u8 v[40]; for (int i = 0; i < 40; i++) v[i] = rnd(256);
  cv_rect(44, 22, 152, 86, C_K); cv_rect(45, 23, 150, 84, C_CY); cv_rect(46, 24, 148, 82, C_BG); txt(50, 25, "GAME.ROM", C_P5); for (int i = 0; i < 40; i++) code_cell(i, v[i], 0);
  int cur = 19, bug = 4, hop = 0, got = 0, T = 60 * 24 + lvl * 180, t0 = T, sc = 100, splat = 0, sp = 0; char b[24]; code_cell(cur, v[cur], 2);
  while (got < N && T > 0) {
    T--; int o = cur, ob = bug; u16 k = key_rep;
    if (k & K_LEFT && cur % 8) cur--; if (k & K_RIGHT && cur % 8 < 7) cur++; if (k & K_UP && cur > 7) cur -= 8; if (k & K_DOWN && cur < 32) cur += 8; if (o != cur) { sfx(SFX_MOVE); code_cell(o, v[o], o == bug); }
    if (key_hit & K_A) {
      if (cur == bug) { got++; hop = 0; splat = 24; sp = bug; sfx(SFX_COIN); sparkle_burst(58 + bug % 8 * 18, 41 + bug / 8 * 14, 8); v[bug] = rnd(256); do bug = rnd(40); while (absi(bug % 8 - cur % 8) + absi(bug / 8 - cur / 8) < 3); }
      else { sc -= 5; sfx(SFX_ERR); }
    } else if (++hop >= 200 + lvl * 40) { hop = 0; int n = bug + (rnd(2) ? (bug % 8 < 7 ? 1 : -1) : (bug < 32 ? 8 : -8)); bug = n; sfx(SFX_SCRUB); }
    if (ob != bug) code_cell(ob, v[ob], 0);
    if (g_frame % 6 == 0) v[bug] = rnd(256);
    code_cell(bug, v[bug], 1 | (cur == bug ? 2 : 0)); if (cur != bug) code_cell(cur, v[cur], 2);
    rp_hint = (cur % 8 < bug % 8 ? K_RIGHT : cur % 8 > bug % 8 ? K_LEFT : cur / 8 < bug / 8 ? K_DOWN : cur / 8 > bug / 8 ? K_UP : K_A) | H_TAP;
    cv_bar(12, 141, 150, 10, T, t0, T < t0 / 4 ? C_R : C_CY); cv_rect(168, 140, 64, 12, C_BG); txt(170, 142, fmt(b, "BUGS %d/%d", got, N), C_Y);
    sparkle_step(0); if (splat) { splat--; obj(50 + sp % 8 * 18, 33 + sp / 8 * 14, S16, T_FX + FX_SPLAT, OP_UI, 0, 0); }
    obj(50 + bug % 8 * 18 + (g_frame / 8 & 1), 25 + bug / 8 * 14, S16, T_FX + (g_frame / 6 & 1 ? FX_BUG1 : FX_BUG0), OP_UI, 0, 0); frame();
  }
  if (got == N) code_cell(bug, v[bug], 0);
  rp_hint = 0; cv_rect(8, 126, 224, 28, C_BG); txt(10, 126, got == N ? "All clean! Installing the fix..." : "Out of time. Saving what we have...", C_W);
  for (int f = 0; f < 60; f++) { cv_bar(12, 141, 216, 10, f, 59, C_GR); if (f % 10 == 0) sfx(SFX_TALK); sparkle_step(0); frame(); }
  return clampi(sc * got / N, 0, 100);
}
// ---------------------------------------------------------------- the manual: explains each repair the first time it comes up
static const char *const guide[NFAULT][3] = {
  {"Hold " I_A " to heat the joint.", "Let go when the bar is in the GREEN.", "Yellow is perfect. Red burns it!"},
  {"Move the sponge with the D-pad.", "Rub until every spot is gone.", "Hold " I_A " to scrub faster."},
  {"Look at the row of arrows.", "Press them in order, left to right.", "Take care: a mistake costs points."},
  {"The new part slides past a line.", "Press " I_A " when it is centered.", "Close is fine, and you can try again."},
  {"Watch the pads light up.", "Press the same ones in the same order.", "Each round adds one more."},
  {"Hold " I_LEFT " or " I_RIGHT " to push the needle.", "Keep it inside the green zone.", "Small taps work best."},
  {"Hold " I_A " to squeeze out glue.", "Steer with " I_UP " and " I_DOWN " along the crack.", "Let go of " I_A " to stop and think."},
  {"Pick a socket with " I_UP " and " I_DOWN ".", "Press " I_A " if color and sign match.", "Next, a cover hides them. Remember!"},
  {"A bug hides in the code. Find it!", "Move onto it with the D-pad and press " I_A ".", "Be quick, bugs crawl around."},
};
static void demo(int k, int f) {                        // a small moving picture, inside 16..112 x 46..106
  int t = f % 120, x = 64; static const u8 ar[4] = {FX_A_UP, FX_A_RIGHT, FX_A_DOWN, FX_A_LEFT};
  if (k == 0) { int h = t < 70 ? t : 70; cv_rect(20, 92, 88, 8, C_K); cv_rect(21, 93, 86, 6, C_P1); cv_rect(77, 93, 18, 6, C_GR); cv_rect(83, 93, 6, 6, C_Y); cv_rect(95, 93, 12, 6, C_R); cv_rect(21, 95, h * 65 / 70, 2, C_O); obj(x - 9, 42 - (t > 70 ? 4 : 0), S32, T_FX + FX_IRON, OP_UI, 0, 0); obj(x - 16, 64, S16, T_FX + (t >= 70 ? FX_J_GOOD : FX_J_HOT), OP_UI, 0, 0); if (t == 71) sparkle_burst(x - 8, 72, 6); }
  else if (k == 1) { obj(24 + t * 60 / 120, 66 + isin(t * 12) / 40, S16, T_FX + FX_SPONGE, OP_UI, 0, 0); for (int i = 0; i < 4; i++) if (24 + t * 60 / 120 < 26 + i * 18) obj(28 + i * 18, 66, S16, T_FX + FX_DIRT0, OP_UI, 0, 0); }
  else if (k == 2) { int n = t / 24; for (int i = 0; i < 4; i++) obj(26 + i * 20, 72, S16, T_FX + (i < n ? FX_A_OK : ar[(i * 3 + 1) & 3]), OP_UI, 0, 0); if (n < 4) obj(26 + n * 20, 56, S16, T_FX + FX_DOWNPTR, OP_UI, 0, 0); }
  else if (k == 3) { int d = t < 80 ? (80 - t) / 3 : 0; cv_rect(18, 48, 92, 56, C_BG); cv_rect(64, 48, 1, 56, C_CY); cv_rect(47 - d, 60, 34, 30, C_K); cv_rect(49 - d, 62, 30, 26, C_CY); cv_rect(51 - d, 76, 26, 10, C_B); if (t == 80) sparkle_burst(64, 74, 8); if (t >= 78) obj(90, 86, S16, T_FX + FX_A_OK, OP_UI, 0, 0); }
  else if (k == 4) { static const s8 px[4] = {0, 20, 0, -20}, py[4] = {-18, 0, 18, 0}; int l = t < 90 ? (t / 30 * 3 + 1) & 3 : -1; if (t % 30 > 22) l = -1; for (int i = 0; i < 4; i++) obj(56 + px[i], 67 + py[i], S16, T_FX + (i == l ? FX_A_OK : ar[i]), OP_UI, 0, 0); }
  else if (k == 5) { int z = 64 + isin(f) * 22 / 256, n = 64 + isin(f - 10) * 24 / 256; cv_rect(18, 66, 92, 18, C_K); cv_rect(19, 67, 90, 16, C_P1); cv_rect(z - 12, 67, 24, 16, C_GR); cv_rect(n - 1, 65, 3, 20, C_W); }
  else if (k == 6) { int e = t < 90 ? t * 80 / 90 : 80; cv_rect(20, 62, 88, 30, C_P3); for (int i = 0; i < 80; i++) { int yy = 77 + isin(i * 5) * 6 / 256; cv_rect(24 + i, yy - 1, 1, 3, i < e ? C_CY : C_K); } obj(23 + e, 77 + isin(e * 5) * 6 / 256 - 31, S32, T_FX + FX_PEN, OP_UI, 0, 0); }
  else if (k == 7) { int d = t < 60 ? 30 - t / 2 : 0; for (int i = 0; i < 2; i++) { cv_rect(80, 57 + i * 22, 24, 16, C_K); cv_rect(81, 58 + i * 22, 22, 14, i ? C_B : C_R); txtc(93, 61 + i * 22, i ? "-" : "+", C_W); obj(66 - (i ? d + 6 : d), 57 + i * 22, S16, T_FX + (i ? FX_PLUGB : FX_PLUGR), OP_UI, 0, 0); } }
  else { static const char *const w[2] = {"4A 0F C3 91", "7E B2 18 D5"}; if (t == 0 || f == 0) { cv_rect(18, 48, 92, 56, C_BG); txt(34, 60, w[0], C_GR); txt(34, 82, w[1], C_GR); } if (t < 80) obj(62, 76 + (t / 8 & 1), S16, T_FX + (t / 6 & 1 ? FX_BUG1 : FX_BUG0), OP_UI, 0, 0); else { obj(62, 76, S16, T_FX + FX_SPLAT, OP_UI, 0, 0); if (t == 80) sparkle_burst(70, 84, 8); } int c = t < 60 ? 60 - t : 0; obj(62 - c / 2, 76 - c / 2, S16, T_FX + FX_RETICLE, OP_UI, 0, 0); }
}
static void manual(int k) {
  char b[24]; cv_clear(); cv_rect(0, 0, 240, 160, C_BG); for (int i = 0; i < 240; i += 12) cv_rect(i, 0, 1, 160, C_P1);
  cv_rect(5, 7, 230, 142, C_K); cv_rect(6, 5, 113, 142, C_W); cv_rect(121, 5, 113, 142, C_W); cv_rect(117, 5, 2, 142, C_G); cv_rect(121, 5, 2, 142, C_G); cv_rect(6, 145, 113, 2, C_G); cv_rect(121, 145, 113, 2, C_G);
  cv_rect(6, 5, 111, 14, C_M); txt(12, 8, "REPAIR MANUAL", C_W); txtc(62, 25, fault_name(typ, k), C_K); cv_rect(16, 36, 92, 1, C_M);
  cv_rect(14, 44, 100, 64, C_K); cv_rect(15, 45, 98, 62, C_P1); txtc(62, 114, dev(typ)->name, C_K); txtc(62, 130, fmt(b, "- %d -", k * 2 + 1), C_K); txtc(178, 130, fmt(b, "- %d -", k * 2 + 2), C_K);
  txt(129, 10, "HOW TO FIX IT", C_K); cv_rect(129, 20, 96, 1, C_M);
  for (int i = 0; i < 3; i++) { int y = 27 + i * 34; cv_rect(128, y - 1, 11, 11, C_P1); txtc(134, y + 1, i == 0 ? "1" : i == 1 ? "2" : "3", C_W); txt_wrap(143, y, 86, guide[k][i], C_K, 999); }
  cv_rect(0, 149, 240, 11, C_K); txtc(120, 151, I_A " got it, let's fix this", C_Y); sfx(SFX_BUY);
  for (int f = 0;; f++) { if (f <= 10) set_fade(32 - f * 32 / 10, 0); rp_hint = f > 20 ? K_A | H_TAP : 0; sparkle_step(0); demo(k, f); u16 h = key_hit; frame(); if (f > 20 && h & (K_A | K_B | K_START)) break; }
  rp_hint = 0; sfx(SFX_OK); fade_out(8); G.manual |= 1 << k;
}
// ---------------------------------------------------------------- one whole repair
int scene_repair(int kind, const Item *it, const char *title) {
  static const char *const how[NFAULT] = {"Hold " I_A " to heat, let go in the green!", "Rub the sponge over the dirt! " I_A " = faster", "Seat the ribbon cable: copy the arrows!", "", "", "", "", "", "Find each bug and squash it with " I_A};
  int tut = kind < 0; if (tut) kind = 0;
  int target = faults[kind].part; lvl = tut ? 2 : G.upg[U_BENCH]; typ = it->type; art = art_id(typ); care = 100; shx = 0; hide = -1; rp_hint = 0; turn = lit = 0; char tb[64];
  memset(part, 0, sizeof part); memset(mini, 0, sizeof mini); memset(screw, 0, sizeof screw);
  video_reset(); set_fade(32, 0); mat_open(title); for (int l = 0; l < 5; l++) dma3(layer_src(l), (void *)(OBJVRAM + (T_PARTS + l * 144) * 32), 4608);
  dma3(spr_rfx, (void *)(OBJVRAM + T_SIGN * 32), RFX_NTILES * 32);
  obj_pal(OP_DEVA, art_pal(it)); obj_pal(OP_DEVB, pal_board); music(MUS_BENCH);
  if (!(G.manual >> kind & 1)) { manual(kind); mat_open(title); }
  tell("", NULL); for (int i = 0; i <= 14; i++) { set_fade(32 - i * 32 / 14, 0); mat_draw(); frame(); }
  teardown(target, tut);
  again:
  tell(kind == 3 && is_console(typ) ? "This drive is dead!" : fmt(tb, "%s", faults[kind].part_msg), I_A " start the repair     SELECT  manual"); sfx(SFX_BELL);
  for (int f = 0;; f++) { rp_hint = f > 20 ? K_A | H_TAP : 0; obj(112, 30 + isin(f * 6) / 70, S16, T_FX + FX_B_IDEA, OP_UI, 0, 0); if (f % 40 == 0) sparkle_burst(120, 66, 4); mat_draw(); u16 k = key_hit; frame(); if (f > 20 && k & K_SELECT) { mat_fade(8); manual(kind); mat_open(title); for (int i = 0; i <= 8; i++) { set_fade(32 - i * 4, 0); mat_draw(); frame(); } goto again; } if (f > 20 && k & K_A) break; }
  sfx(SFX_OK); rp_hint = 0; int s;
  if (kind < 3 || kind > 6) {
    mat_fade(8); load_picture(benchv_tiles, BENCHV_NTILES, benchv_map); head(title, how[kind]); fade_in(8);
    s = kind == 0 ? solder(tut ? 3 : 5) : kind == 1 ? cleaning() : kind == 2 ? cable() : kind == 7 ? battery() : bugs(); rp_hint = 0;
    fade_out(8); mat_open(title); tell("", NULL); for (int i = 0; i <= 8; i++) { set_fade(32 - i * 4, 0); mat_draw(); frame(); }
  } else s = kind == 3 ? panel_fit() : kind == 4 ? pads() : kind == 5 ? voltage() : crack();
  rp_hint = 0; sfx(SFX_WIN); sparkle_burst(120, 66, 14); assemble(target, tut);
  // ---- moment of truth
  s = s * clampi(care, 60, 100) / 100; const char *v = s >= 92 ? "PERFECT!" : s >= 70 ? "GREAT JOB" : s >= 45 ? "IT WORKS..." : "BOTCHED"; char b[24];
  tell("Power on...", NULL); for (int i = 0; i < 34; i++) { mat_draw(); frame(); }
  if (s >= 45) { lit = 1; vcopy(layer_src(3), OBJVRAM + (T_PARTS + 3 * 144) * 32, 4608); } sfx(s >= 45 ? SFX_POWER : SFX_SAD); if (s >= 45) for (int i = 8; i >= 0; i--) { set_fade(i * 2, 0x7FFF); mat_draw(); frame(); }
  if (s >= 70) sfx(SFX_WIN);
  cv_panel(0, 116, 240, 44, s >= 70 ? C_Y : s >= 45 ? C_CY : C_R); txt2(120 - txtw(v), 122, v, C_W, s >= 70 ? C_Y : s >= 45 ? C_CY : C_R); txtc(120, 144, fmt(b, "QUALITY %d%%", s), C_G);
  for (int i = 0; i < 150; i++) { rp_hint = i > 30 ? K_A | H_TAP : 0; if (s >= 70 && i % 12 == 0 && i < 72) sparkle_burst(rrange(80, 160), rrange(30, 100), 5); mat_draw(); u16 k = key_hit; frame(); if (i > 30 && k & K_A) break; }
  rp_hint = 0; mat_fade(14); cv_clear(); return s;
}
