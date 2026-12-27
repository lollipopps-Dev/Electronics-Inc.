// Playable intro: tour the town, talk the landlord down, sign the lease, hang the SOLD sign.
#include "game.h"
#include <string.h>
static void weather(void) { if (G.loc == L_FROST) snow_draw(22, 0, 0, 240, 108, 3); else if (G.loc == L_NEON) rain_draw(18, 0, 0, 240, 108, 3); }
void say(const char *who, const char *s, int face, int mood) {
  cv_panel(0, 114, 240, 46, C_M); cv_rect(0, 106, 240, 8, 0); if (who) { int w = txtw(who) + 10; cv_rect(8, 109, w, 12, C_M); cv_rect(8, 109, w, 1, C_M5); txt(13, 111, who, C_W); }
  int len = strlen(s);
  for (int i = 0, t = 0;; t++) {
    int done = i >= len;
    if (!done && t % 2 == 0) { i++; txt_wrap(11, 125, 218, s, C_W, i); if (i % 4 == 0) sfx(SFX_TALK); }
    if (!done && key_hit & (K_A | K_B)) { i = len; txt_wrap(11, 125, 218, s, C_W, 999); }
    else if (done) { if (t % 32 < 16) txt(226, 148, I_DOWN, C_Y); else cv_rect(224, 147, 12, 10, C_BG); if (key_hit & (K_A | K_START)) { sfx(SFX_MOVE); break; } }
    sparkle_step(0); if (face) portrait_draw(10, 13, !done && t % 12 < 6 ? FACE_TALK : mood, 1);
    neon_pic(g_frame); weather(); frame();
  }
}

static const char keys[4][11] = {"ABCDEFGHIJ", "KLMNOPQRST", "UVWXYZ-'.!", "0123456789"};
void name_entry(char *out, const char *title, const char *hint, int avatar) {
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
  static const u8 *const t[NLOC] = {post0_tiles, post1_tiles, post2_tiles, post3_tiles, post4_tiles}; static const u16 *const m[NLOC] = {post0_map, post1_map, post2_map, post3_map, post4_map}; static const u16 n[NLOC] = {POST0_NTILES, POST1_NTILES, POST2_NTILES, POST3_NTILES, POST4_NTILES};
  u16 k = r_dispcnt; video_reset(); r_dispcnt = k; load_picture(t[l], n[l], m[l]);
}
int shop_x(void) { return G.loc == L_HARBOR ? 122 : 72; }
void storefront_name(int dim) { int x = shop_x(); cv_rect(x + 5, 69, 86, 9, C_BG); txtc(x + 48, 70, G.shop, dim ? C_P3 : C_Y); }
void neon_pic(int f) { for (int c = COL_N0; c <= COL_N5; c++) { int d = 4 + isin(f * 3 + c * 60) / 64; pal[c + 1] = mix(master_pal[c], 0x2000, (f + c * 77) % 200 < 4 ? 20 : clampi(d, 0, 16)); } pal_dirty = 1; }
// ---------------------------------------------------------------- where?
static int mv;                          // choosing a street for a move instead of a first shop
static void loc_panel(int l) {
  char b[48]; const LocInfo *i = &loc_info[l]; cv_clear(); cv_rect(0, 0, 240, 16, C_BG); cv_rect(0, 16, 240, 1, C_M); txtc(120, 4, mv ? "WHERE TO NEXT?" : "WHERE WILL YOU OPEN YOUR SHOP?", C_W);
  cv_panel(6, 84, 228, 73, C_M); txt2(18, 92, i->name, C_W, C_M5); for (int k = 0; k < NLOC; k++) cv_rect(192 + k * 7, 90, 5, 4, k == l ? C_M : C_P3);
  txt(18, 114, "+", C_GR); txt(28, 114, i->pro, C_W); txt(18, 126, "-", C_R); txt(28, 126, i->con, C_G);
  txt(18, 141, fmt(b, "Rent $%d", i->rent), C_Y); txt(78, 141, "Crowd", C_CY); for (int k = 0; k < 3; k++) txt(108 + k * 9, 141, I_STAR, k < i->crowd ? C_CY : C_P1);
  if (mv) txtr(222, 141, fmt(b, "Move for $%d", move_cost(l)), move_cost(l) <= G.cash ? C_GR : C_R); else txtr(222, 141, I_LEFT I_RIGHT " look  " I_A " pick", C_P5);
}
#define LOCY 40
int pick_location(int moving) {
  int from = G.loc, l = moving && from == 0 ? 1 : 0; mv = moving; G.loc = l; show_post(l); r_bgy[2] = LOCY; loc_panel(l); fade_in(24);
  for (int f = 0;; f++) {
    neon_pic(f); if (l == L_NEON) rain_draw(16, 0, 17, 240, 84, 2); else if (l == L_FROST) snow_draw(20, 0, 17, 240, 84, 2);
    if (key_hit & (K_LEFT | K_RIGHT | K_L | K_R)) {
      int d = key_hit & (K_RIGHT | K_R) ? 1 : NLOC - 1; sfx(SFX_MOVE);
      for (int i = 0; i < 9; i++) { r_mosaic = i * 0x11; set_fade(i * 3, 0x3003); frame(); }
      do l = (l + d) % NLOC; while (moving && l == from); G.loc = l; show_post(l); r_bgy[2] = LOCY; loc_panel(l);
      for (int i = 8; i >= 0; i--) { r_mosaic = i * 0x11; set_fade(i * 3, 0x3003); frame(); }
    }
    if (moving && key_hit & K_B) { sfx(SFX_BACK); G.loc = from; mv = 0; return 0; }
    if (moving && key_hit & (K_A | K_START) && move_cost(l) > G.cash) { sfx(SFX_ERR); cv_rect(12, 138, 214, 14, C_R); txtc(120, 141, "You can't afford the move yet.", C_W); wait_frames(50); loc_panel(l); }
    else if (key_hit & (K_A | K_START)) { sfx(SFX_OK); char b[80]; if (ask(moving ? fmt(b, "Move to %s for $%d?", loc_info[l].name, move_cost(l)) : fmt(b, "Meet the owner in %s?", loc_info[l].name), "LET'S TALK", "KEEP LOOKING")) break; loc_panel(l); }
    frame();
  }
  G.loc = l; mv = 0; return 1;
}
// ---------------------------------------------------------------- the landlord
static const struct { const char *name, *hello, *pitch, *yes, *no, *bye; } own[NLOC] = {
  {"MR. VOLT", "You're here about the corner unit? Prime spot. The neon alone brings them in.", "I've had three offers this week. $%d a day.", "You've got nerve. I like nerve. Done.", "In this street? $%d, and I'm being kind.", "Don't short out the block, kid."},
  {"CAPT. MARLA", "Ahoy! That little shop's been empty since the bait man retired.", "Smells mostly fine now. Say, $%d a day?", "Ha! You haggle like a sailor. Agreed!", "Easy there, that sinks me. $%d?", "Fair winds, shopkeeper!"},
  {"MRS. BIRCH", "Oh, a young person! My late husband fixed radios in there for forty years.", "I couldn't take less than $%d a day, dear.", "He'd have liked you. Very well, dear.", "Oh dear, the roof needs mending. $%d?", "I'll bring biscuits on Sunday."},
  {"CHAD PRIME", "Welcome to Starlight Mall! Foot traffic, synergy, a pretzel stand. You get it.", "Corporate says $%d a day. Plus our 5% cut.", "Okay, okay! I'll make it work upstairs.", "My boss would freak. Best I can do is $%d.", "Remember: no food near the fountain!"},
  {"OLD FROST", "Hm. Shop, is it? Last fella left in a blizzard. Never came back for his stove.", "Stove's included. $%d a day.", "Hmph. Fair enough. You'll need the warmth.", "Wood isn't free up here. $%d.", "Shovel's by the door. You'll want it."},
};
static void lease_card(int base, int p, int live, int tip) {
  char b[32]; int week = (base - p) * 7; cv_panel(116, 8, 118, 94, C_Y); cv_rect(118, 10, 114, 12, C_P1); txtc(175, 12, "THE LEASE", C_Y);
  txt(124, 27, "Usual rent", C_G); txtr(225, 27, fmt(b, "$%d", base), C_G); txt(124, 38, live == 2 ? "Agreed" : live ? "You offer" : "They ask", C_G); txtr(225, 38, fmt(b, "$%d", p), C_W);
  cv_rect(124, 49, 102, 1, C_P3); txt(124, 53, week >= 0 ? "SAVES A WEEK" : "EXTRA A WEEK", C_P5); fmt(b, "$%d", absi(week)); txt2(225 - txtw(b) * 2, 63, b, C_W, week >= 0 ? C_GR : C_R);
  if (tip) { cv_rect(119, 88, 112, 11, C_P1); txt(124, 90, fmt(b, I_STAR " Try offering $%d", tip), C_CY); }
}
void landlord(int moving) {
  int base = loc_info[G.loc].rent, ask_ = base * 122 / 100, lim = base * rrange(86, 98) / 100, tip = base * 95 / 100, tries = 3, p = tip; char b[96]; const char *who = own[G.loc].name;
  show_post(G.loc); for (int i = 0; i < NCOL; i++) if (i < COL_N0) pal[i + 1] = mix(pal[i + 1], 0x2402, 14);
  set_fade(32, 0); cv_clear(); portrait_load(L_OWNER + G.loc); fade_in(16);
  say(who, own[G.loc].hello, 1, FACE_NEUTRAL); lease_card(base, ask_, 0, tip); say(who, fmt(b, own[G.loc].pitch, ask_), 1, FACE_NEUTRAL);
  while (tries) {
    int dirty = 1;
    for (;;) {
      if (dirty) {
        lease_card(base, p, 1, tip); cv_rect(0, 106, 240, 8, 0); cv_panel(0, 114, 240, 46, C_Y); txt(12, 121, "Your offer", C_G); txt2(16, 134, fmt(b, "$%d", p), C_W, C_Y); txt(78, 121, "Tries", C_G); draw_heart_row(108, 121, tries, 3);
        txt(78, 138, I_LEFT I_RIGHT " $1  " I_UP I_DOWN " $5", C_P5); txt(152, 121, I_A " offer this", C_W); txt(152, 138, fmt(b, I_B " pay $%d", ask_), C_P5); dirty = 0;
      }
      int o = p; if (key_rep & K_RIGHT) p++; if (key_rep & K_LEFT) p--; if (key_rep & K_UP) p += 5; if (key_rep & K_DOWN) p -= 5;
      p = clampi(p, base / 2, ask_); if (o != p) { dirty = 1; sfx(SFX_MOVE); }
      portrait_draw(10, 13, FACE_NEUTRAL, 1); neon_pic(g_frame); weather(); frame();
      if (key_hit & K_B) { p = ask_; break; } if (key_hit & K_A) break;
    }
    if (p >= lim) { ask_ = p; break; }
    tries--; sfx(SFX_ERR); int low = p < lim * 85 / 100; ask_ -= (ask_ - lim) * (low ? 20 : 45) / 100;
    lease_card(base, ask_, 0, 0); say(who, fmt(b, own[G.loc].no, ask_), 1, low ? FACE_ANGRY : FACE_NEUTRAL); if (tip < p + 1) tip = p + 1; if (tip > ask_) tip = ask_; p = tip;
  }
  G.rent = ask_; sfx(SFX_CASH); sparkle_burst(180, 70, 14); lease_card(base, ask_, 2, 0);
  if (tries) say(who, own[G.loc].yes, 1, FACE_HAPPY); else say(who, fmt(b, "That's my final word: $%d a day. Welcome aboard.", ask_), 1, FACE_NEUTRAL);
  say(who, moving ? "Bring your sign over. It'll look good up there." : "Let's put it on paper. What's the shop called?", 1, FACE_HAPPY); fade_out(14);
}
// ---------------------------------------------------------------- paper, pen, stamp
void contract_scene(void) {
  char b[48]; video_reset(); load_picture(contract_tiles, CONTRACT_NTILES, contract_map); set_fade(32, 0); cv_clear();
  txt2(120 - txtw("SHOP LEASE"), 15, "SHOP LEASE", C_K, C_K); cv_rect(60, 34, 120, 1, C_K);
  const char *l[5] = {"Building", "Owner", "Rent", "Shop name", "Tenant"}, *v[5] = {loc_info[G.loc].name, own[G.loc].name, "", G.shop, G.owner}; char rent[24]; v[2] = fmt(rent, "$%d per day", G.rent);
  for (int i = 0; i < 5; i++) { txt(60, 41 + i * 13, l[i], C_K); txtr(180, 41 + i * 13, v[i], C_K); for (int x = 60; x < 180; x += 3) cv_px(x, 51 + i * 13, C_K); }
  txt(60, 132, "X", C_K); cv_rect(70, 140, 110, 1, C_K); txt(60, 144, "Sign here", C_K); fade_in(16);
  // hold A: the pen writes
  int n = 0, L = strlen(G.owner), W = clampi(20 + L * 9, 34, 100), N = W * 3; int px = 74, py = 130;
  cv_panel(48, 107, 144, 16, C_M); txtc(120, 111, "Hold " I_A " to sign the lease", C_W);
  for (int f = 0; n < N; f++) {
    if (key_held & K_A) {
      if (n == 0) { cv_rect(48, 107, 144, 16, C_W); cv_rect(46, 107, 2, 16, 0); }
      for (int k = 0; k < 2 && n < N; k++, n++) {        // a looping scrawl, taller on the first stroke
        int a = n * 11 + L * 40, big = n < 26 ? 9 : 4 + (G.owner[(n / 27) % L] & 3); px = 74 + n / 3 + isin(a + 64) * 4 / 256; py = 132 + isin(a) * big / 256 + isin(n * 3) * 2 / 256; cv_rect(px, py, 2, 2, C_B);
      }
      if (f % 7 == 0) sfx(SFX_SCRUB);
    }
    obj(px, py - 30 + (key_held & K_A ? 0 : -3 + isin(f * 5) / 128), S32, T_FX + FX_PEN, OP_UI, 0, 0); frame();
  }
  for (int f = 0; f < 90; f++) {                          // stamp it
    if (f < 14) { int s = 256 + (14 - f) * 50; obj_affine(0, s, -10); obj(124, 88, S64x32, T_FX + FX_SOLD, OP_UI, 0, OF_AFF); }
    else { obj_affine(0, 256, -10); obj(124, 88, S64x32, T_FX + FX_SOLD, OP_UI, 0, OF_AFF); if (f == 14) { sfx(SFX_POWER); sparkle_burst(156, 104, 16); } }
    r_bgy[0] = r_bgy[2] = f >= 14 && f < 24 ? (f & 2) - 1 : 0; sparkle_step(0); if (f > 40 && key_hit & K_A) break; frame();
  }
  r_bgy[0] = r_bgy[2] = 0; (void)b; fade_out(14);
}
// ---------------------------------------------------------------- SOLD, then the lights come on
void sold_scene(int moving) {
  show_post(G.loc); set_fade(32, 0); cv_clear(); int sx = shop_x() + 16; fade_in(20); char b[64];
  for (int f = 0; f < 150; f++) {
    neon_pic(f); weather(); sparkle_step(0);
    if (f >= 20) { int t = f - 20, s = t < 16 ? 256 + (16 - t) * (16 - t) * 3 : 256, a = t < 16 ? (16 - t) * 3 : isin(t * 9) * (t < 70 ? 70 - t : 0) / 2600; obj_affine(0, s, a); obj(sx, 58, S64x32, T_FX + FX_SOLD, OP_UI, 0, OF_AFF); }
    if (f == 36) { sfx(SFX_POWER); sfx(SFX_CASH); sparkle_burst(sx + 32, 74, 20); }
    r_bgy[2] = f >= 36 && f < 48 ? (f & 2) - 1 : 0; r_bgx[2] = f >= 36 && f < 48 ? (f >> 1 & 2) - 1 : 0;
    if (f == 60) { cv_panel(14, 128, 212, 26, C_Y); txtc(120, 137, fmt(b, "%s is yours, %s!", G.shop, G.owner), C_W); }
    if (f > 80 && key_hit & K_A) break;
    frame();
  }
  portrait_load(L_OWNER + G.loc); cv_clear(); say(own[G.loc].name, own[G.loc].bye, 1, FACE_HAPPY); cv_clear();
  int w = txtw(G.shop) * 2 + 24;
  for (int f = 0; f < 230; f++) {
    int on = f > 80 || (f > 30 && (f * 7 % 23) < (f - 30) / 3);
    if (f < 16) { obj_affine(0, 256, f * 3); obj(sx, 58 + f * f / 2, S64x32, T_FX + FX_SOLD, OP_UI, 0, OF_AFF); }
    if (f == 30 || f == 52 || f == 68) sfx(SFX_SIZZLE);
    if (f == 81) { sfx(SFX_WIN); sparkle_burst(80, 40, 10); sparkle_burst(160, 40, 10); }
    if (f >= 16 && f % 2 == 0 && f < 88) { cv_panel(120 - w / 2, 22, w, 28, on ? C_M : C_P1); txt2(120 - txtw(G.shop), 28, G.shop, on ? C_W : C_P3, on ? C_M5 : C_P1); storefront_name(!on); }
    if (f == 110) { cv_panel(10, 128, 220, 26, C_CY); txtc(120, 137, moving ? "New street, same shop. Welcome home!" : "The lights are on. You're in business!", C_W); }
    neon_pic(f); weather(); sparkle_step(0); if (f > 130 && key_hit & K_A) break; frame();
  }
  fade_out(20); cv_clear();
}
void scene_intro(void) {
  music(MUS_NIGHT); G.loc = L_NEON; show_post(0); set_fade(32, 0); cv_clear(); fade_in(40);
  say(NULL, G.sold_shops ? "The old shop is sold. But your hands are already itching." : "1998. Everyone is throwing out their old handhelds.", 0, 0);
  char tin[80]; say(NULL, G.sold_shops ? fmt(tin, "You kept your toolbox and $%d for a fresh start.", G.cash) : "You have a toolbox, $300 in a coffee tin, and a plan.", 0, 0);
  fade_out(14); if (!G.sold_shops) G.owner[0] = 0;
  video_reset();
  name_entry(G.owner, "WHO ARE YOU?", "Type your name and pick a look.", 1); fade_out(14);
  pick_location(0); fade_out(14); landlord(0);
  G.shop[0] = 0; video_reset(); cv_clear();
  name_entry(G.shop, "NAME YOUR SHOP", "It goes on the lease, and up in lights.", 0); fade_out(14);
  contract_scene(); sold_scene(0);
  if (G.sold_shops) return;               // you know how this works
  // a freebie: something the last tenant left behind
  Item it = {0, 2, IF_BROKEN, 0, 0}; show_post(G.loc); for (int i = 0; i < NCOL; i++) pal[i + 1] = mix(pal[i + 1], 0x1401, 16);
  set_fade(32, 0); cv_clear(); device_load(0, &it); fade_in(14); sfx(SFX_BELL);
  cv_panel(14, 112, 212, 42, C_CY); txtc(120, 121, "Under the counter: an old BRICK PAL.", C_W); txtc(120, 136, "It's dead. For now.   " I_A " fix it up", C_Y);
  for (int f = 0; f < 16 || !(key_hit & (K_A | K_START)); f++) { int s = f < 20 ? 40 + f * 14 : 320 + isin(f * 4) / 16; if (f == 20) sparkle_burst(120, 60, 14); sparkle_step(0); obj_affine(0, s, isin(f * 2) / 50); obj(88, 28, S64, T_DEVA, OP_DEVA, 0, OF_AFF); frame(); }
  sfx(SFX_OK); fade_out(12); scene_repair(-1, &it, "YOUR FIRST REPAIR"); it.flags = 0; stock_add(it); G.n_fixed++; cv_clear();
}
