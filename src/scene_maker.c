// The endgame: moving to another street, selling up, trophies, and building your own brand of machines.
#include "game.h"
#include <string.h>
static const char *const ach_name[NACH] = {"MAXED OUT", "MOVING DAY", "BIG SALE", "HOUSE BRAND", "GOOD NEIGHBOR", "FULL SET", "ON A ROLL"};
static const char *const ach_text[NACH] = {"Buy every upgrade in the shop", "Move to a new street", "Sell a shop you built", "Sell 25 machines of your own", "Finish all six regulars' stories", "Own all 24 machines", "Finish 15 weekly goals"};
// ---------------------------------------------------------------- trophies
void trophies_draw(void) {
  cv_panel(20, 4, 200, 152, C_Y); cv_titlebar(22, 6, 196, "TROPHIES");
  for (int i = 0; i < NACH; i++) { int y = 21 + i * 19, on = G.ach >> i & 1; cv_rect(26, y - 1, 188, 18, C_P1); cv_rect(26, y - 1, 2, 18, on ? C_Y : C_P3); txt(36, y, I_STAR, on ? C_Y : C_P3); txt(48, y, ach_name[i], on ? C_W : C_G); txt(48, y + 9, ach_text[i], on ? C_G : C_P5); }
}
void trophy(int id) {                                   // drops in over whatever is on screen, then waits for a key
  if (G.ach >> id & 1) return;
  G.ach |= 1u << id; keep_trophies(); cv_panel(30, 34, 180, 92, C_Y); txtc(120, 82, "TROPHY UNLOCKED", C_Y); txt2(120 - txtw(ach_name[id]), 92, ach_name[id], C_W, C_M5); txtc(120, 111, ach_text[id], C_G);
  for (int f = 0;; f++) {
    int d = 26 - f, drop = d > 0 ? d * d / 5 : 0; if (f == 26) { sfx(SFX_WIN); for (int i = 0; i < 3; i++) sparkle_burst(80 + i * 40, 60, 8); } if (f > 26 && f % 40 == 0) sparkle_burst(rrange(50, 190), rrange(44, 80), 6);
    sparkle_step(0); obj_affine(0, 640, isin(f * 3) / 60); obj(104, 45 - drop, S16, T_FX + FX_TROPHY, OP_UI, 0, OF_AFF); neon_pic(g_frame); frame();
    if (f > 40 && key_hit & (K_A | K_START)) break;
  }
  sfx(SFX_OK); cv_clear();
}
// ---------------------------------------------------------------- the design studio
enum { R_BODY, R_SHELL, R_BTN, R_SCR, R_QUAL, R_EXTRA, R_NAME, R_DONE, NROW };
static const char *const kit_name[NKIT] = {KIT_NAMES}, *const shell_name[NSHELL] = {SHELL_NAMES}, *const btn_name[NBTN] = {BTN_NAMES}, *const scr_name[NSCR] = {SCR_NAMES};
static void studio_draw(int slot, int row, int first) {
  static const char *const n[NROW] = {"Body", "Shell", "Buttons", "Screen", "Quality", "Extra", "Name", ""}; const Design *d = &G.des[slot]; char b[48];
  const char *v[NROW] = {kit_name[d->body], shell_name[d->shell], btn_name[d->btn], scr_name[d->scr], qual_name[d->qual], extra_name[d->extra], d->name, ""};
  cv_clear(); cv_rect(0, 0, 240, 160, C_BG); for (int y = 14; y < 160; y += 4) cv_rect(0, y, 240, 1, C_K); cv_titlebar(0, 0, 240, "DESIGN STUDIO");
  cv_panel(4, 17, 98, 106, C_CY); for (int y = 24; y < 118; y += 8) cv_rect(8, y, 90, 1, C_P1); for (int x = 12; x < 98; x += 8) cv_rect(x, 21, 1, 98, C_P1); txtc(53, 111, d->body < KIT_HAND ? "HANDHELD" : "CONSOLE", C_CY);
  cv_panel(106, 17, 130, 106, C_M);
  for (int i = 0; i < NROW; i++) {
    int y = 21 + i * 12; if (i == row) { cv_rect(109, y, 124, 11, C_M); cv_rect(109, y, 124, 1, C_M5); }
    if (i == R_DONE) { txtc(171, y + 2, "START SELLING IT", i == row ? C_W : C_Y); continue; }
    txt(114, y + 2, n[i], i == row ? C_W : C_G); int w = txtw(v[i]); txtr(222, y + 2, v[i], i == row ? C_W : C_CY); if (i == row && i != R_NAME) { txt(222 - w - 9, y + 2, I_LEFT, C_Y); txt(225, y + 2, I_RIGHT, C_Y); }
  }
  Item it = {NTYPES + slot, d->qual + 2, 0, 0, 0}; int c = build_cost(NTYPES + slot), w = item_value(&it);
  cv_panel(4, 126, 232, 32, C_Y); int x = txt(12, 131, fmt(b, "Build $%d, worth $%d. ", c, w), C_W); txt(x, 131, "Profit ", C_G); txtr(228, 131, money(b, w - c), C_GR);
  txt(12, 145, row == R_NAME ? I_A " change the name" : row == R_DONE ? I_A " finish" : I_LEFT I_RIGHT " change", C_P5); txtr(228, 145, first ? "SELECT surprise me" : "SELECT surprise me   " I_B " cancel", C_P5);
}
int scene_studio(int slot, int first) {
  static const u8 cnt[6] = {NKIT, NSHELL, NBTN, NSCR, 3, NEXTRA}; Design *d = &G.des[slot], old = *d; int row = 0, dirty = 1, spin = 0, done = 0; char b[24]; music(MUS_BENCH);
  if (!d->used) { *d = (Design){.body = rnd(NKIT), .shell = rnd(NSHELL), .btn = rnd(NBTN), .scr = rnd(NSCR), .qual = 1}; strcpy(d->name, fmt(b, "MODEL %d", slot + 1)); }
  d->trend = 125; d->used = 1; video_reset(); set_fade(32, 0);
  for (int f = 0;; f++) {
    if (dirty) { own_refresh(); studio_draw(slot, row, first); Item it = {NTYPES + slot, 3, 0, 0, 0}; device_load(0, &it); dirty = 0; }
    if (f <= 12) set_fade(32 - f * 32 / 12, 0);
    int s = 352 + isin(f * 3) / 24; if (spin) spin--; obj_affine2(0, clampi(s * (16 - spin) / 16, 24, 400), s); sparkle_step(0); obj(21, 32, S64, T_DEVA, OP_DEVA, 0, OF_AFF); frame();
    if (key_rep & K_DOWN) { row = (row + 1) % NROW; dirty = 1; sfx(SFX_MOVE); } if (key_rep & K_UP) { row = (row + NROW - 1) % NROW; dirty = 1; sfx(SFX_MOVE); }
    int m = !!(key_rep & K_RIGHT) - !!(key_rep & K_LEFT); if (row < 6 && !m && key_hit & K_A) m = 1;
    if (m && row < 6) { u8 *p[6] = {&d->body, &d->shell, &d->btn, &d->scr, &d->qual, &d->extra}; *p[row] = (*p[row] + m + cnt[row]) % cnt[row]; dirty = 1; sfx(SFX_TALK); if (row == R_BODY) spin = 14; else if (row == R_EXTRA || row == R_QUAL) sparkle_burst(53, 66, 5); }
    if (key_hit & K_SELECT) { d->body = rnd(NKIT); d->shell = rnd(NSHELL); d->btn = rnd(NBTN); d->scr = rnd(NSCR); spin = 14; dirty = 1; sfx(SFX_COIN); sparkle_burst(53, 66, 10); }
    if (!first && key_hit & K_B) { sfx(SFX_BACK); *d = old; own_refresh(); break; }
    if (key_hit & K_A && row == R_NAME) { sfx(SFX_OK); fade_out(8); name_entry(d->name, "NAME YOUR MODEL", "Make it one to remember.", 0); fade_out(8); video_reset(); set_fade(32, 0); f = 0; dirty = 1; row = R_DONE; }
    else if ((key_hit & K_A && row == R_DONE) || key_hit & K_START) {
      sfx(SFX_WIN); cv_panel(20, 126, 200, 32, C_Y); txtc(120, 132, fmt(b, "%s", d->name), C_Y); txtc(120, 144, "ready for the shelves!", C_W);
      for (int i = 0; i < 100; i++) { if (i % 16 == 0 && i < 64) sparkle_burst(rrange(20, 90), rrange(30, 100), 6); int z = 352 + isin(i * 5) / 8; obj_affine(0, z, isin(i * 4) / 40); sparkle_step(0); obj(21, 32, S64, T_DEVA, OP_DEVA, 0, OF_AFF); frame(); if (i > 25 && key_hit & K_A) break; }
      done = 1; break;
    }
  }
  fade_out(10); cv_clear(); return done;
}
// ---------------------------------------------------------------- everything upgraded
static void stage(void) { cv_clear(); storefront_name(0); }      // your own shop, name over the door
void scene_maxed(void) {
  char b[96]; music(MUS_TITLE); show_post(G.loc); set_fade(32, 0); stage(); fade_in(20);
  for (int f = 0; f < 110; f++) { if (f % 14 == 0) { sparkle_burst(rrange(30, 210), rrange(16, 70), 8); sfx(f % 28 ? SFX_COIN : SFX_POWER); } sparkle_step(0); neon_pic(f); frame(); }
  trophy(ACH_MAX); stage(); portrait_load(G.look);
  say(G.owner, "Every upgrade. Every shelf. There's nothing left to buy.", 1, FACE_HAPPY);
  say(G.owner, "I've sold everybody else's machines for long enough.", 1, FACE_NEUTRAL);
  say(G.owner, fmt(b, "It's time %s made its own.", G.shop), 1, FACE_HAPPY);
  int sum = 0; for (int i = 0; i < G.nstock; i++) sum += item_value(&G.stock[i]); G.cash += sum; G.earned += sum; G.t_sales += sum; G.nstock = 0;
  if (sum) { sfx(SFX_CASH); say(NULL, fmt(b, "Everything on the shelves went in one last sale: +$%d", sum), 0, 0); }
  fade_out(14); scene_studio(0, 1); G.maker = 1; G.lot_sold = 0; G.hot = NTYPES; G.cold = 255;
  int n = 0; for (; n < 3; n++) { Item it = {NTYPES, G.des[0].qual + 2, 0, rnd(NFAULT), 0}; stock_add(it); }        // the first batch is on the house
  show_post(G.loc); set_fade(32, 0); stage(); portrait_load(G.look); fade_in(14); music(MUS_TITLE);
  say(G.owner, fmt(b, "The first three %s are on the shelf. No charge!", G.des[0].name), 1, FACE_HAPPY);
  say(NULL, "From now on everyone comes for your own machines. Build more and design new ones at the terminal.", 0, 0);
  fade_out(16); cv_clear();
}
// ---------------------------------------------------------------- a new street
int scene_move(void) {
  music(MUS_NIGHT); if (!pick_location(1)) { fade_out(12); cv_clear(); return 0; }
  int c = move_cost(G.loc); fade_out(14); landlord(1); contract_scene(); G.cash -= c; G.t_upg += c; G.lease_day = G.day; G.moves++; add_rep(-10); sold_scene(1);
  show_post(G.loc); set_fade(32, 0); stage(); fade_in(14); say(NULL, "The movers need the rest of the day. You open here tomorrow.", 0, 0); stage(); trophy(ACH_MOVE); stage(); fade_out(16); cv_clear(); return 1;
}
// ---------------------------------------------------------------- selling up
int scene_sell(void) {
  char b[112]; int price = shop_price(), buyer = 4 + rnd(NLOOKS - 4); const char *who = look_name[buyer];
  music(MUS_NIGHT); show_post(G.loc); set_fade(32, 0); stage(); portrait_load(buyer); fade_in(16);
  say(who, fmt(b, "So this is the famous %s. I'd love to take it over.", G.shop), 1, FACE_HAPPY);
  say(who, fmt(b, "The shop, the stock, the name on the sign. $%d for all of it.", price), 1, FACE_NEUTRAL);
  stage(); if (!ask("Sell the shop? You'll start again with a new one.", "SELL IT", "KEEP IT")) { stage(); say(who, "I understand. I wouldn't let go of it either.", 1, FACE_NEUTRAL); fade_out(12); cv_clear(); return 0; }
  sfx(SFX_CASH); sparkle_burst(120, 60, 16); stage(); say(who, "Deal! I'll keep the neon on. Promise.", 1, FACE_HAPPY); stage(); int sx = shop_x() + 16;
  for (int f = 0; f < 110; f++) {                       // the sign goes up one last time
    if (f >= 10) { int t = f - 10, s = t < 16 ? 256 + (16 - t) * (16 - t) * 3 : 256; obj_affine(0, s, t < 16 ? (16 - t) * 3 : 0); obj(sx, 58, S64x32, T_FX + FX_SOLD, OP_UI, 0, OF_AFF); }
    if (f == 26) { sfx(SFX_POWER); sparkle_burst(sx + 32, 74, 20); } r_bgy[2] = f >= 26 && f < 38 ? (f & 2) - 1 : 0; sparkle_step(0); neon_pic(f); frame();
  }
  r_bgy[2] = 0; trophy(ACH_SELL); stage();
  int total = price + (G.cash > 0 ? G.cash : 0), nest = clampi(total / 10, 300, 1500); music(MUS_TITLE);
  cv_panel(24, 10, 192, 140, C_CY); cv_titlebar(26, 12, 188, G.shop); static const char *const n[7] = {"Days open", "Machines sold", "Traded", "Repaired", "Earned in total", "Shop sold for", "You retire with"}; int v[7] = {G.day, G.n_sold, G.n_traded, G.n_fixed, G.earned, price, total};
  for (int i = 0; i < 7; i++) { txt(36, 32 + i * 12, n[i], C_G); txtr(204, 32 + i * 12, fmt(b, i > 3 ? "$%d" : "%d", v[i]), i > 4 ? C_Y : C_W); for (int k = 0; k < 9; k++) { neon_pic(g_frame); frame(); } sfx(SFX_TALK); }
  txt_wrap(36, 120, 168, fmt(b, "But you never could sit still. You keep $%d for a new start.", nest), C_CY, 999);
  for (int f = 0; f < 30 || !(key_hit & (K_A | K_START)); f++) { if (f % 50 == 0) sparkle_burst(rrange(40, 200), rrange(20, 60), 6); sparkle_step(0); neon_pic(g_frame); frame(); }
  sfx(SFX_OK); fade_out(30); cv_clear(); char me[NAME_MAX + 1]; int look = G.look, mus = G.music; strcpy(me, G.owner); G.sold_shops++; new_game(nest); strcpy(G.owner, me); G.look = look; G.music = mus; return 1;
}
