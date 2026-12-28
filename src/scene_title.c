#include "game.h"
static void star_sky(int n, int maxy) {
  for (int i = 0; i < n; i++) { int x = (i * 83 + 17) % 240, y = (i * 47 + 5) % maxy; int p = (g_frame / 8 + i * 5) % 24; obj(x, y, S8, T_FX + (p < 2 ? FX_SPARK2 : FX_SPARK3), OP_UI, 3, 0); }
}
u8 title_ready;                        // the title is waiting for START (read by the automated play-tests)
static int skip(void) { return key_hit & (K_A | K_START); }
static int fade_skip(int from, int to, int n) { for (int i = 0; i <= n; i++) { set_fade(from + (to - from) * i / n, 0); sparkle_step(0); frame(); if (skip()) return 1; } return 0; }
// The opening, about 13 seconds the first time the game starts. Any press skips it.
static int opening(void) {
  static const char who[] = "lollipopps-dev"; static const u8 cast[7] = {0, 6, 12, 3, 13, 20, 9};
  static const u16 dusk[] = {RGB(1, 0, 4), RGB(3, 1, 9), RGB(8, 2, 15), RGB(15, 4, 19)};
  // ---- 1: the name types itself in
  cv_clear(); set_fade(0, 0); int x0 = 120 - txtw(who) / 2;
  for (int f = 0; f < 150; f++) {
    int n = (f - 14) / 4; if (f >= 14 && (f - 14) % 4 == 0 && n < 14) { char b[2] = {who[n], 0}; x0 = txt(x0, 68, b, C_W) ; if (n % 2 == 0) sfx(SFX_TALK); }
    if (f > 74 && f < 98) cv_rect(120 - (f - 74) * 2, 82, (f - 74) * 4, 1, C_M);
    if (f == 98) { txtc(120, 88, "presents", C_P5); sfx(SFX_POWER); sparkle_burst(80, 74, 12); sparkle_burst(160, 74, 12); }
    sparkle_step(0); frame(); if (skip()) return 1;
  }
  if (fade_skip(0, 32, 16)) return 1;
  // ---- 2: a rain of broken machines, then they come back to life
  cv_clear(); grad_build(hgrad_buf, 162, dusk, 4); hgrad = hgrad_buf; music(MUS_TITLE);
  for (int w = 0; w < 2; w++) {
    for (int i = 0; i < 7; i++) { vcopy(spr_dev64 + cast[i] * 4096 + (w ? 0 : 2048), OBJVRAM + (T_SIGN + i * 64) * 32, 2048); obj_pal(2 + i, pal_dev + cast[i] * 16); }
    if (!w) { set_fade(32, 0); frame(); }
    for (int f = 0; f < (w ? 210 : 230); f++) {
      if (!w && f <= 16) set_fade(32 - f * 2, 0);
      if (w && f <= 24) set_fade(24 - f, 0x7FFF);
      if (!w && f == 20) { cv_panel(20, 124, 200, 34, C_P3); txtc(120, 130, "1998. Everyone is throwing out", C_W); }
      if (!w && f == 60) txtc(120, 142, "their old games.", C_W);
      if (w && f == 30) { cv_panel(20, 124, 200, 34, C_CY); txtc(120, 137, "Somebody has to fix them.", C_Y); }
      if (w && f == 0) { cv_clear(); sfx(SFX_WIN); for (int i = 0; i < 7; i++) sparkle_burst(24 + i * 32, i & 1 ? 84 : 44, 3); }
      sparkle_step(0);
      for (int i = 0; i < 7; i++) {
        if (!w) { int y = (f * 2 + i * 99) % 252 - 64, first = f * 2 >= y + 64 ; if (first) { obj_affine(i, 176, f * (i & 1 ? 2 : -2) + i * 40); obj(i * 31 - 5 + isin(f + i * 60) / 40, y, S64, T_SIGN + i * 64, 2 + i, 1, OF_AFFN | i << 8); } }
        else { int in = f < 30 ? (30 - f) * (30 - f) / 8 : 0; obj_affine(i, 192, isin(f * 2 + i * 36) / 50); obj(i * 32 - 8, (i & 1 ? 54 : 12) + (i & 1 ? in : -in) + isin(f * 3 + i * 36) / 60, S64, T_SIGN + i * 64, 2 + i, 1, OF_AFFN | i << 8); }
      }
      star_sky(16, 120); frame(); if (skip()) return 1;
    }
    if (!w) { sfx(SFX_POWER); for (int i = 0; i <= 8; i++) { set_fade(i * 4, 0x7FFF); frame(); } }
  }
  return fade_skip(0, 32, 18);
}
static void logo_draw(void) { for (int i = 0; i < 4; i++) obj(-4 + i * 64, 14, S64, T_LOGO + i * 64, OP_LOGO, 1, 0); rain_draw(26, 0, 0, 240, 156, 1); }
// Pick one of the three saves. fresh = 1: a place for a new game, 0: which one to continue. Returns 0 when backing out.
static int slot_pick(int fresh) {
  int sel = 0, dirty = 1; char b[48]; for (int i = NSLOT - 1; i >= 0; i--) if ((slot_peek(i) == NULL) == fresh) sel = i;
  for (;;) {
    if (dirty) {
      cv_clear(); cv_panel(14, 58, 212, 101, C_CY); cv_titlebar(16, 60, 208, fresh ? "NEW GAME: CHOOSE A SAVE" : "CONTINUE WHICH SHOP?");
      for (int i = 0; i < NSLOT; i++) {
        int y = 75 + i * 23; const Save *s = slot_peek(i); cv_rect(19, y, 202, 21, i == sel ? C_M : C_P1); if (i == sel) cv_rect(19, y, 202, 1, C_M5); txt(24, y + 7, fmt(b, "%d", i + 1), C_Y);
        if (!s) { txt(38, y + 7, "- empty -", i == sel ? C_W : C_P5); continue; }
        txt(38, y + 2, s->shop, C_W); txtr(216, y + 2, fmt(b, "Day %d", s->day), i == sel ? C_W : C_CY); txt(38, y + 12, loc_info[s->loc].name, i == sel ? C_W : C_G); txtr(216, y + 12, fmt(b, s->cash < 0 ? "-$%d" : "$%d", absi(s->cash)), C_Y);
      }
      txt(20, 147, I_A " choose   " I_B " back", C_P5); txtr(220, 147, "SELECT erase", C_P5); dirty = 0;
    }
    mframe(); const int full = slot_peek(sel) != NULL;
    if (key_rep & K_DOWN) { sel = (sel + 1) % NSLOT; dirty = 1; sfx(SFX_MOVE); } if (key_rep & K_UP) { sel = (sel + NSLOT - 1) % NSLOT; dirty = 1; sfx(SFX_MOVE); }
    if (key_hit & K_B) { sfx(SFX_BACK); return 0; }
    if (key_hit & K_SELECT && full) { cv_clear(); if (ask("Erase this shop? It can't be brought back.", "ERASE", "KEEP IT")) slot_erase(sel); dirty = 1; }
    if (key_hit & (K_A | K_START)) {
      if (!fresh && !full) { sfx(SFX_ERR); continue; }
      if (fresh && full) { cv_clear(); if (!ask("Start over here? The old shop will be replaced.", "START OVER", "GO BACK")) { dirty = 1; continue; } }
      sfx(SFX_OK); slot = sel; return 1;
    }
  }
}
int scene_title(void) {
  static u8 first = 1; static const u16 sky[] = {RGB(2, 1, 8), RGB(5, 2, 13), RGB(11, 4, 19), RGB(21, 5, 21), RGB(30, 11, 21), RGB(31, 21, 17)};
  video_reset(); int quick = !first; title_ready = 0; if (first) quick = opening();
  // ---- 3: the camera drops into town, the logo lands, the lights come on
  int L = quick ? 62 : 200, pan = quick ? 30 : 160; first = 0; video_reset(); set_fade(32, 0); cv_clear(); frame();
  dma3(title_tiles, (void *)SCENE_VRAM, TITLE_NTILES * 32);
  static const u8 sb[3] = {30, 26, 28};
  for (int l = 0; l < 3; l++) for (int i = 0; i < 640; i++) { u16 e = title_map[l * 640 + i]; SBB(sb[l])[i] = e + SCENE_T4; }
  for (int l = 0; l < 3; l++) for (int i = 640; i < 1024; i++) SBB(sb[l])[i] = SCENE_T4 + title_map[1280];   // empty sky under the wrap-around
  BGCNT(3) = 3 | 1 << 2 | 30 << 8; BGCNT(2) = 2 | 1 << 2 | 26 << 8; BGCNT(1) = 1 | 1 << 2 | 28 << 8;
  for (int i = 0; i < TITLE_NPAL * 16; i++) pal[i] = master_pal[title_pal[i]];
  dma3(spr_logo, (void *)(OBJVRAM + T_LOGO * 32), 8192); obj_pal(OP_LOGO, pal_logo);
  grad_build(hgrad_buf, 104, sky, 6); for (int i = 104; i < 162; i++) hgrad_buf[i] = sky[5];
  r_dispcnt = 0x1F40; r_bgx[1] = 6; hgrad = hgrad_buf;
  music(MUS_TITLE);
  u32 won = save_trophies(); int has = save_exists(), sel = 0, st = 0, t = 0; const char *op[2] = {"CONTINUE", "NEW GAME"}; int dirty = 1, res = -1;
  for (int f = 0; res < 0; f++) {
    if (f <= 32) set_fade(32 - f, 0); else if (f >= L && f <= L + 12) set_fade(12 - (f - L), 0x7FFF);
    int up = f < pan ? 96 * (pan - f) / pan * (pan - f) / pan : 0; r_bgy[1] = -up; r_bgy[2] = -up * 4 / 5; r_bgy[3] = -up * 3 / 5;
    int dark = f < L ? 22 : f < L + 40 ? ((f * 7) % 13 < 4 ? 18 : (L + 40 - f) / 3) : 0;
    r_bgx[3] = f / 6; r_bgx[2] = f / 3;
    // palette life: neon colours in the title palettes breathe
    for (int i = 0; i < TITLE_NPAL * 16; i++) { int c = title_pal[i]; if (c >= COL_N0 && c <= COL_N5) { int d = 5 + isin(f * 2 + c * 50) / 51; if ((f + c * 91) % 260 < 5) d = 18; pal[i] = mix(master_pal[c], 0x2000, d); } if (f <= L + 40) pal[i] = mix((title_pal[i] >= COL_N0 && title_pal[i] <= COL_N5) ? pal[i] : master_pal[title_pal[i]], RGB(3, 1, 9), dark); }
    pal_dirty = 1;
    if (f == L) { sfx(SFX_POWER); for (int i = 0; i < 4; i++) sparkle_burst(30 + i * 60, 40, 6); }
    sparkle_step(0);
    for (int i = 0; i < 4; i++) {                 // the logo lands in four pieces
      int d = L - 40 + i * 12 - f, drop = d > 0 ? d * d / 12 : 0; if (d == 0) { sfx(SFX_STEP); sparkle_burst(28 + i * 64, 60, 3); }
      if (drop < 90) obj(-4 + i * 64, 14 - drop + (f > L ? isin(f - L) / 100 : 0), S64, T_LOGO + i * 64, OP_LOGO, 1, 0);
    }
    if (f > L) for (int i = 0, n = 0; i < NACH; i++) if (won >> i & 1) { obj(n < 4 ? 2 + n * 12 : 188 + (n - 4) * 14, 143, S16, T_FX + FX_TROPHY, OP_UI, 0, 0); n++; }
    rain_draw(26, 0, 0, 240, 156, 1); star_sky(14, 60);
    if (f > L + 24) {
      title_ready = 1;
      if (st == 0) {
        if (dirty) { cv_clear(); txtc(120, 150, VERSION "   lollipopps-dev", C_P5); dirty = 0; }
        if (f % 48 == 0 || f == L + 25) { cv_rect(60, 74, 120, 12, 0); if (f / 48 % 2 == 0 || f == L + 25) txtc(120, 76, "PRESS START", C_W); }
        if (key_hit & (K_START | K_A)) { sfx(SFX_OK); rnd_seed(g_frame * 2654435761u + 77); st = 1; dirty = 1; sel = has ? 0 : 1; t = 0; }
      } else {
        if (dirty) { cv_rect(60, 70, 120, 40, 0); cv_panel(76, 72, 88, has ? 34 : 20, C_CY); if (has) menu_list(80, 77, op, 2, sel, 80); else menu_list(80, 75, op + 1, 1, 0, 80); dirty = 0; }
        if (has && key_hit & (K_UP | K_DOWN)) { sel ^= 1; sfx(SFX_MOVE); dirty = 1; }
        if (key_hit & K_B) { st = 0; dirty = 1; f |= 1; sfx(SFX_BACK); }
        if (t++ > 2 && key_hit & (K_A | K_START)) {
          int full = 0; for (int i = 0; i < NSLOT; i++) full += slot_peek(i) != NULL;
          sfx(SFX_OK); frame_hook = logo_draw; if (!full) { slot = 0; res = 0; } else if (sel == 0 && full == 1) { slot = save_exists() - 1; res = 1; } else if (slot_pick(sel)) res = !sel; else { cv_clear(); has = save_exists(); st = 0; dirty = 1; }
          frame_hook = NULL;
        }
      }
    } else if (f < L - 1 && skip()) { f = L - 1; set_fade(0, 0); }
    frame();
  }
  fade_out(28); cv_clear(); video_reset(); frame(); return res;
}
