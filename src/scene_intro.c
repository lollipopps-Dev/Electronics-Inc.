// Playable intro: fix your first handheld, make a name, pick a street, light the sign.
#include "game.h"
#include <string.h>
static void say(const char *who, const char *s, int face, int rain) {
  cv_panel(0, 114, 240, 46, C_M); if (who) { int w = txtw(who) + 10; cv_rect(8, 109, w, 12, C_M); cv_rect(8, 109, w, 1, C_M5); txt(13, 111, who, C_W); }
  int len = strlen(s);
  for (int i = 0, t = 0;; t++) {
    int done = i >= len;
    if (!done && t % 2 == 0) { i++; txt_wrap(10, 124, 222, s, C_W, i); if (i % 4 == 0) sfx(SFX_TALK); }
    if (!done && key_hit & (K_A | K_B)) { i = len; txt_wrap(10, 124, 222, s, C_W, 999); }
    else if (done) { if (t % 32 < 16) txt(226, 148, I_DOWN, C_Y); else cv_rect(224, 147, 12, 10, C_BG); if (key_hit & (K_A | K_START)) { sfx(SFX_MOVE); break; } }
    if (face >= 0) portrait_draw(12, 18, !done && t % 12 < 6 ? FACE_TALK : FACE_NEUTRAL, 1);
    if (rain) rain_draw(12, 91, 20, 149, 66, 3);
    frame();
  }
}
static void attic(void) { video_reset(); set_fade(32, 0); load_picture(attic_tiles, ATTIC_NTILES, attic_map); cv_clear(); }

static const char keys[4][11] = {"ABCDEFGHIJ", "KLMNOPQRST", "UVWXYZ-'.!", "0123456789"};
static void name_entry(char *out, const char *title, const char *hint, int avatar) {
  int cx = 0, cy = 0, n = strlen(out), dirty = 1; char b[4] = {0};
  if (avatar) portrait_load(G.look);
  int kx = avatar ? 88 : 47, bump = 0;
  for (int first = 1;; first = 0) {
    if (dirty) {
      cv_clear(); cv_panel(0, 0, 240, 160, C_CY); cv_titlebar(3, 3, 234, title); txt(8, 20, hint, C_P5);
      cv_rect(kx, 34, 146, 18, C_K); cv_rect(kx + 1, 35, 144, 16, C_P1);
      for (int i = 0; i < NAME_MAX; i++) { cv_rect(kx + 4 + i * 14, 48, 11, 1, i == n ? C_Y : C_P3); if (i < n) { b[0] = out[i]; txt2(kx + 5 + i * 14, 35, b, C_W, C_M5); } }
      for (int y = 0; y < 4; y++) for (int x = 0; x < 10; x++) { b[0] = keys[y][x]; int s = x == cx && y == cy; if (s) { cv_rect(kx + x * 14 + 2, 60 + y * 15, 13, 13, C_M); cv_rect(kx + x * 14 + 2, 60 + y * 15, 13, 1, C_M5); } txtc(kx + 9 + x * 14, 63 + y * 15, b, s ? C_W : C_G); }
      const char *bt[3] = {"SPACE", "DELETE", "DONE"};
      for (int i = 0; i < 3; i++) { int s = cy == 4 && clampi(cx / 3, 0, 2) == i; cv_rect(kx + 2 + i * 48, 122, 44, 13, s ? C_M : C_P1); txtc(kx + 24 + i * 48, 125, bt[i], s ? C_W : i == 2 && n ? C_Y : C_G); }
      txtc(120, 145, avatar ? "L/R: look   " I_B ": delete   START: done" : I_B ": delete   START: done", C_P5);
      if (avatar) { cv_rect(10, 34, 70, 101, C_P1); cv_rect(10, 34, 70, 1, C_P3); cv_rect(11, 122, 68, 13, C_BG); txt(14, 125, "L" I_LEFT, C_Y); txt(63, 125, I_RIGHT "R", C_Y); txtc(45, 125, "LOOK", C_W); }
      dirty = 0;
    }
    if (avatar) { portrait_draw(13, 27 - bump, bump ? FACE_HAPPY : FACE_NEUTRAL, 0); if (bump) bump--; }
    if (first) fade_in(1);
    frame();
    int ox = cx, oy = cy;
    if (key_rep & K_RIGHT) cx = cy == 4 ? (cx / 3 >= 2 ? 0 : (cx / 3 + 1) * 3) : (cx + 1) % 10;
    if (key_rep & K_LEFT) cx = cy == 4 ? (cx < 3 ? 6 : (cx / 3 - 1) * 3) : (cx + 9) % 10;
    if (key_rep & K_DOWN) { cy = (cy + 1) % 5; }
    if (key_rep & K_UP) { cy = (cy + 4) % 5; }
    if (ox != cx || oy != cy) { sfx(SFX_MOVE); dirty = 1; }
    if (avatar && key_hit & (K_L | K_R)) { G.look = (G.look + (key_hit & K_R ? 1 : 3)) % 4; portrait_load(G.look); bump = 8; sfx(SFX_OK); }
    int del = key_rep & K_B, done = key_hit & K_START;
    if (key_hit & K_A) {
      if (cy < 4) { if (n < NAME_MAX) { out[n++] = keys[cy][cx]; out[n] = 0; sfx(SFX_TALK); } else sfx(SFX_ERR); }
      else if (cx < 3) { if (n && n < NAME_MAX) { out[n++] = ' '; out[n] = 0; sfx(SFX_TALK); } }
      else if (cx < 6) del = 1; else done = 1;
      dirty = 1;
    }
    if (del && n) { out[--n] = 0; dirty = 1; sfx(SFX_BACK); }
    if (done) { while (n && out[n - 1] == ' ') out[--n] = 0; if (n) { sfx(SFX_WIN); break; } sfx(SFX_ERR); }
  }
}
void show_post(int l) {
  static const u8 *const t[3] = {post0_tiles, post1_tiles, post2_tiles}; static const u16 *const m[3] = {post0_map, post1_map, post2_map}; static const u16 n[3] = {POST0_NTILES, POST1_NTILES, POST2_NTILES};
  u16 k = r_dispcnt; video_reset(); r_dispcnt = k; load_picture(t[l], n[l], m[l]);
}
void storefront_name(int dim) { int x = G.loc == 1 ? 122 : 72; cv_rect(x + 5, 69, 86, 9, C_BG); txtc(x + 48, 70, G.shop, dim ? C_P3 : C_Y); }
void neon_pic(int f) { for (int c = COL_N0; c <= COL_N5; c++) { int d = 4 + isin(f * 3 + c * 60) / 64; pal[c + 1] = mix(master_pal[c], 0x2000, (f + c * 77) % 200 < 4 ? 20 : clampi(d, 0, 16)); } pal_dirty = 1; }
static void loc_panel(int l) {
  char b[48]; const LocInfo *i = &loc_info[l]; cv_clear(); cv_rect(0, 0, 240, 14, C_BG); txtc(120, 3, "WHERE WILL YOU OPEN YOUR SHOP?", C_W);
  cv_panel(6, 100, 228, 58, C_M); txt2(14, 103, i->name, C_W, C_M5); txt(14, 122, i->l1, C_G); txt(14, 132, i->l2, C_G);
  txt(14, 145, fmt(b, "RENT $%d/day", i->rent), C_Y); txt(98, 145, "CROWD", C_CY); for (int k = 0; k < 3; k++) txt(130 + k * 9, 145, I_STAR, k < 3 - l ? C_CY : C_P1);
  txtr(228, 145, I_LEFT I_RIGHT " " I_A " pick", C_P5);
}
static void pick_location(void) {
  int l = 0; show_post(0); r_bgy[2] = 17; loc_panel(0); fade_in(24);
  for (int f = 0;; f++) {
    neon_pic(f); if (l != 1) { if (l == 0) rain_draw(20, 0, 14, 240, 100, 2); } 
    if (key_hit & (K_LEFT | K_RIGHT | K_L | K_R)) {
      int d = key_hit & (K_RIGHT | K_R) ? 1 : 2; sfx(SFX_MOVE);
      for (int i = 0; i < 9; i++) { r_mosaic = i * 0x11; set_fade(i * 3, 0x3003); frame(); }
      l = (l + d) % 3; show_post(l); r_bgy[2] = 17; loc_panel(l);
      for (int i = 8; i >= 0; i--) { r_mosaic = i * 0x11; set_fade(i * 3, 0x3003); frame(); }
    }
    if (key_hit & (K_A | K_START)) { sfx(SFX_OK); char b[48]; if (ask(fmt(b, "Sign the lease in %s?", loc_info[l].name), "SIGN IT", "KEEP LOOKING")) break; loc_panel(l); }
    frame();
  }
  G.loc = l; sfx(SFX_BUY);
}
void scene_intro(void) {
  Item it = {0, 2, IF_BROKEN, 0, 0};
  music(MUS_NIGHT); attic(); fade_in(50);
  for (int i = 0; i < 40; i++) { rain_draw(12, 91, 20, 149, 66, 3); frame(); }
  say(NULL, "1998. Rain on the roof, and a cardboard box in the attic.", -1, 1);
  portrait_load(6);
  say("GRAMPS", "Found that lot at the old arcade, kiddo. All of 'em dead as a doornail.", 6, 1);
  say("GRAMPS", "But dead just means nobody's cared enough yet. Here, take my soldering iron.", 6, 1);
  sfx(SFX_BUY); device_load(0, &it); cv_clear();
  for (int i = 0; i < 90; i++) { int s = i < 20 ? 40 + i * 14 : 320 + isin(i * 6) / 16; obj_affine(0, s, i < 20 ? (20 - i) * 6 : isin(i * 3) / 60); if (i == 20) sparkle_burst(120, 60, 14); sparkle_step(0); obj(88, 28, S64, T_DEVA, OP_DEVA, 0, OF_AFF); rain_draw(12, 91, 20, 149, 66, 3); frame(); }
  fade_out(16);
  scene_repair(-1, &it, "YOUR FIRST REPAIR");
  sfx(SFX_POWER); fade_out_to(12, 0x7FFF); it.flags = 0; device_load(0, &it); attic(); set_fade(32, 0x7FFF);
  for (int i = 0; i < 110; i++) {
    if (i <= 32) set_fade(32 - i, 0x7FFF);
    if (i == 30) { sfx(SFX_WIN); txtc(120, 102, "IT LIVES!", C_Y); } if (i % 16 == 0) sparkle_burst(rrange(90, 150), rrange(30, 90), 6);
    sparkle_step(0); obj_affine(0, 330 + isin(i * 4) / 16, isin(i * 3) / 50); obj(88, 28, S64, T_DEVA, OP_DEVA, 0, OF_AFF); rain_draw(12, 91, 20, 149, 66, 3); frame();
  }
  portrait_load(6);
  say("GRAMPS", "Ha! Listen to that chime. You've got the touch.", 6, 1);
  say("GRAMPS", "People would pay good money for this. You ought to open a shop. What name goes on the lease?", 6, 1);
  fade_out(14); strcpy(G.owner, ""); video_reset();
  name_entry(G.owner, "WHO ARE YOU?", "Type your name and pick a look.", 1); fade_out(14);
  pick_location();
  G.shop[0] = 0; fade_out(14); video_reset(); cv_clear();
  name_entry(G.shop, "NAME YOUR SHOP", "This goes up in lights over the counter.", 0); fade_out(14);
  // the sign flickers on
  show_post(G.loc); cv_clear(); int w = txtw(G.shop) * 2 + 24; char b[64];
  for (int f = 0; f < 230; f++) {
    if (f <= 24) set_fade(32 - f * 32 / 24, 0);
    int on = f > 90 || (f > 40 && (f * 7 % 23) < (f - 40) / 3);
    if (f == 40 || f == 62 || f == 78) sfx(SFX_SIZZLE);
    if (f == 91) { sfx(SFX_WIN); sparkle_burst(80, 40, 10); sparkle_burst(160, 40, 10); }
    if (f % 2 == 0 && f < 96) { cv_panel(120 - w / 2, 26, w, 26, on ? C_M : C_P1); txt2(120 - txtw(G.shop), 31, G.shop, on ? C_W : C_P3, on ? C_M5 : C_P1); storefront_name(!on); }
    if (f == 120) { cv_panel(20, 128, 200, 26, C_CY); txtc(120, 137, fmt(b, "%s's shop is open for business!", G.owner), C_W); }
    neon_pic(f); sparkle_step(0); if (f > 140 && key_hit & K_A) break; frame();
  }
  fade_out(24); cv_clear();
}
