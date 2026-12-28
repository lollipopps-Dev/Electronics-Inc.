// Full-screen menus: terminal, stock room, workbench list, pause, morning news, evening results
#include "game.h"
#include <string.h>
void menu_open(void) { video_reset(); set_fade(32, 0); cv_clear(); cv_rect(0, 0, 240, 160, C_BG); for (int y = 14; y < 160; y += 4) cv_rect(0, y, 240, 1, C_K); }
void body(void) { cv_rect(0, 13, 240, 147, C_BG); for (int y = 16; y < 146; y += 4) cv_rect(0, y, 240, 1, C_K); cv_rect(0, 146, 240, 14, C_P1); cv_rect(0, 146, 240, 1, C_P3); }
void foot(const char *s) { char b[24]; cv_rect(0, 146, 240, 14, C_P1); cv_rect(0, 146, 240, 1, C_P3); txt(5, 149, fmt(b, I_COIN " %s%d", G.cash < 0 ? "-$" : "$", absi(G.cash)), C_Y); txtr(235, 149, s, C_G); }
static const char *cond_txt(const Item *i) { return i->flags & IF_BROKEN ? "BROKEN" : cond_name[i->cond]; }
static int cond_col(const Item *i) { return i->flags & IF_BROKEN ? C_R : i->cond > 2 ? C_GR : C_G; }

// ---------------------------------------------------------------- terminal
#define TOOLING 150
enum { T_ORDER, T_UPG, T_MARKET, T_ADS, T_SHOP, NTAB };
static void tab_draw(int t) {
  static const char *const n[NTAB] = {"ORDER", "UPGRADE", "MARKET", "ADS", "SHOP"}; cv_rect(0, 0, 240, 13, C_K);
  txt(3, 3, "L", C_Y); txt(232, 3, "R", C_Y);
  static const u8 wd[NTAB] = {41, 52, 48, 34, 38};
  for (int i = 0, x = 11; i < NTAB; x += wd[i++] + 1) { cv_rect(x, i == t ? 0 : 2, wd[i], i == t ? 13 : 10, i == t ? C_M : C_P1); if (i == t) cv_rect(x, 0, wd[i], 1, C_M5); txtc(x + wd[i] / 2 + 1, 3, i == T_ORDER && G.maker ? "BUILD" : n[i], i == t ? C_W : C_P5); }
}
static void order_draw(int sel) {
  char b[40]; body(); foot(I_A " buy   " I_B " exit");
  for (int i = 0; i < NLOTS; i++) {
    int y = 16 + i * 32; Item *l = &G.lots[i]; int sold = G.lot_sold >> i & 1; if (i == sel) { cv_rect(2, y, 236, 31, C_P1); cv_rect(2, y, 2, 31, C_M); }
    txt(44, y + 4, item_name(b, l), sold ? C_P3 : C_W); txt(44, y + 14, sold ? "SOLD OUT" : cond_txt(l), sold ? C_P3 : cond_col(l)); 
    if (!sold) { int br = l->flags & IF_BROKEN, g = fixed_value(l) - l->paid - (br ? parts_cost(l->type) : 0); int x = txt(44, y + 23, fmt(b, br ? "Fixed: $%d   Profit " : "Worth $%d   Profit ", fixed_value(l)), C_P5); txt(x, y + 23, money(b, g), g < 0 ? C_R : C_GR); txt2(232 - txtw(fmt(b, "$%d", l->paid)) * 2, y + 8, b, C_W, l->paid > G.cash ? C_R : C_Y); }
  }
}
static int own_top;                    // first design shown in the build list
static void build_draw(int sel) {
  char b[48]; body(); own_top = clampi(own_top, sel - 3, sel); foot(G.des[sel].used ? fmt(b, I_A " build %d/%d   SELECT redesign", G.lot_sold, build_cap()) : I_A " design a new model");
  for (int k = 0; k < 4; k++) {
    int i = own_top + k, y = 16 + k * 32, t = NTYPES + i; const Design *d = &G.des[i]; if (i == sel) { cv_rect(2, y, 236, 31, C_P1); cv_rect(2, y, 2, 31, C_M); }
    if (!d->used) { txt(44, y + 7, "+ NEW DESIGN", i == sel ? C_W : C_P5); txt(44, y + 18, fmt(b, "Tools and molds: $%d", TOOLING), C_P5); continue; }
    Item it = {t, d->qual + 2, 0, 0, 0}; int c = build_cost(t), have = 0; for (int q = 0; q < G.nstock; q++) have += G.stock[q].type == t;
    txt(44, y + 4, d->name, C_W); txt(44, y + 14, fmt(b, "%s   In stock: %d", qual_name[d->qual], have), C_G); int x = txt(44, y + 23, fmt(b, "Worth $%d   Profit ", item_value(&it)), C_P5), g = item_value(&it) - c; txt(x, y + 23, money(b, g), g < 0 ? C_R : C_GR);
    txt2(232 - txtw(fmt(b, "$%d", c)) * 2, y + 8, b, C_W, c > G.cash ? C_R : C_Y);
  }
}
enum { D_MOVE, D_SELL, D_STAFF, D_TROPHY, ND };
static void deed_draw(int sel) {
  static const char *const n[ND] = {"MOVE", "SELL UP", "STAFF", "TROPHIES"}; static const u16 need[ND] = {DEED_NEED, DEED_NEED, STAFF_NEED, 0}; char b[64]; body(); foot(I_A " choose   " I_B " exit");
  for (int i = 0; i < ND; i++) {
    int y = 15 + i * 33; cv_panel(8, y, 224, 31, i == sel ? C_M : C_P3); txt2(16, y + 3, n[i], C_W, i == sel ? C_M5 : C_G);
    if (G.earned < need[i]) { txt(16, y + 20, fmt(b, "Earn $%d in total to unlock", need[i]), C_P5); cv_bar(150, y + 6, 74, 8, G.earned, need[i], C_CY); continue; }
    if (i == D_MOVE) { txt(16, y + 20, "New street, new rent. Keep it all.", C_G); int m = 9999; for (int l = 0; l < NLOC; l++) if (l != G.loc && move_cost(l) < m) m = move_cost(l); txtr(224, y + 6, fmt(b, "from $%d", m), m <= G.cash ? C_Y : C_R); }
    else if (i == D_SELL) { txt(16, y + 20, "Cash out and start a new shop.", C_G); txtr(224, y + 6, fmt(b, "+$%d", shop_price()), C_GR); }
    else if (i == D_STAFF) { txt(16, y + 20, G.staff ? G.staff_task ? "Working at the bench." : "Working at the counter." : "Hire someone to help you out.", C_G); txtr(224, y + 6, G.staff ? look_name[G.staff - 1] : "HIRING", C_CY); }
    else { int k = 0; for (int q = 0; q < NACH; q++) k += G.ach >> q & 1; txt(16, y + 20, "What you've achieved so far.", C_G); txtr(224, y + 6, fmt(b, "%d of %d", k, NACH), C_CY); }
  }
}
static void upg_draw(int sel) {
  char b[48]; body(); foot(I_A " buy   " I_B " exit"); const UpgInfo *u = &upg_info[sel]; int L = G.upg[sel];
  int top = clampi(sel - 3, 0, NUPG - 6); txtr(235, 87, "", C_P5); if (top) txtc(120, 14, I_UP, C_Y); if (top < NUPG - 6) txtc(120, 90, I_DOWN, C_Y);
  for (int i = top; i < top + 6; i++) { int y = 20 + (i - top) * 12; if (i == sel) { cv_rect(4, y - 2, 232, 11, C_M); cv_rect(4, y - 2, 232, 1, C_M5); } txt(10, y, upg_info[i].name, i == sel ? C_W : C_G); for (int k = 0; k < 3; k++) cv_rect(120 + k * 13, y + 1, 11, 6, k < G.upg[i] ? C_CY : C_K); if (G.upg[i] < 3) txtr(230, y, fmt(b, "$%d", upg_info[i].cost[G.upg[i]]), upg_info[i].cost[G.upg[i]] <= G.cash ? C_Y : C_R); else txtr(230, y, "MAX", C_GR); }
  cv_panel(4, 97, 232, 46, C_CY); txt(12, 102, u->effect, C_W); txtr(230, 102, fmt(b, "%d/%d", sel + 1, NUPG), C_P5); txt(12, 114, fmt(b, "Now:  %s", u->lvl[L]), C_G);
  if (L < 3) txt(12, 126, fmt(b, "Next: %s", u->lvl[L + 1]), C_CY); else txt(12, 126, "Fully upgraded. A thing of beauty.", C_GR);
}
static void market_draw(int pg) {
  char b[24];
  if (G.maker) {
    body(); foot(I_B " exit"); txt(8, 16, "YOUR MODELS", C_P5); txtr(172, 16, "GOOD", C_P5); txtr(230, 16, "HYPE", C_P5); int y = 28;
    for (int i = 0; i < NDES; i++) if (G.des[i].used) { Item it = {NTYPES + i, 2, 0, 0, 0}; int t = trend_of(NTYPES + i) - 100, c = t > 15 ? C_GR : t < -8 ? C_R : C_G; txt(8, y, G.des[i].name, is_console(NTYPES + i) ? C_CY : C_W); txtr(172, y, fmt(b, "$%d", item_value(&it)), C_Y); txtr(218, y, fmt(b, "%s%d%%", t > 0 ? "+" : "", t), c); txt(222, y, t >= 0 ? I_UP : I_DOWN, c); y += 12; }
    cv_panel(8, 106, 224, 34, C_CY); txt_wrap(16, 112, 208, "New models start with a lot of hype. It fades, so keep designing!", C_W, 999); return;
  }
  body(); foot(pg ? I_UP " page 2/2   " I_B " exit" : I_DOWN " page 1/2   " I_B " exit"); txt(8, 16, pg ? "MODEL" : "MODEL", C_P5); txt(100, 16, "YEAR", C_P5); txtr(172, 16, "GOOD", C_P5); txtr(230, 16, "TREND", C_P5);
  for (int i = pg * 12; i < pg * 12 + 12; i++) { int y = 26 + i % 12 * 10, t = G.trend[i] - 100; Item it = {i, 2, 0, 0, 0}; int c = t > 15 ? C_GR : t < -15 ? C_R : C_G; if (i & 1) cv_rect(4, y - 1, 232, 10, C_P1);
    txt(8, y, dev(i)->name, is_console(i) ? C_CY : G.seen >> i & 1 ? C_W : C_P5); txt(100, y, dev(i)->year, C_P5); txtr(172, y, fmt(b, "$%d", item_value(&it)), C_Y); txtr(218, y, fmt(b, "%s%d%%", t > 0 ? "+" : "", t), c); txt(222, y, t >= 0 ? I_UP : I_DOWN, c); }
}
static const u16 ad_cost[2] = {25, 70};
static void ads_draw(int sel) {
  static const char *const n[2] = {"FLYERS", "RADIO SPOT"}, *const d[2] = {"A few more visitors today.", "Everyone hears about you today!"}; char b[24]; body(); foot(I_A " book   " I_B " exit");
  txt(10, 20, "Get the word out. One campaign per day.", C_G);
  for (int i = 0; i < 2; i++) { int y = 36 + i * 42; cv_panel(8, y, 224, 38, i == sel ? C_M : C_P3); txt2(16, y + 5, n[i], C_W, i == sel ? C_M5 : C_G); txt(16, y + 25, d[i], C_G); txtr(224, y + 9, fmt(b, "$%d", ad_cost[i]), ad_cost[i] <= G.cash ? C_Y : C_R); }
  if (G.ad) txtc(120, 128, G.ad == 1 ? "Flyers are out there working." : "You're on the air!", C_GR);
}
static void own_icons(void) { for (int i = 0; i < NDES; i++) if (G.des[i].used) { Item it = {NTYPES + i, 2, 0, 0, 0}; icon_load(i, &it); } }
static void order_icons(int sel, int f) {
  if (G.maker) { for (int k = 0; k < 4; k++) { int i = own_top + k; if (G.des[i].used) obj(8, 15 + k * 32 + (i == sel ? isin(f * 5) / 180 : 0), S32, T_ICON + i * 16, OP_WALK + i, 0, 0); } }
  else for (int i = 0; i < NLOTS; i++) if (!(G.lot_sold >> i & 1)) obj(8, 15 + i * 32 + (i == sel ? isin(f * 5) / 180 : 0), S32, T_ICON + i * 16, OP_WALK + i, 0, 0);
}
int scene_terminal(void) {
  int tab = 0, sel = 0, dirty = 1; own_top = 0; menu_open(); if (G.maker) own_icons(); else for (int i = 0; i < NLOTS; i++) icon_load(i, &G.lots[i]); const u8 cnt[NTAB] = {G.maker ? NDES : NLOTS, NUPG, G.maker ? 1 : 2, 2, ND};
  for (int f = 0;; f++) {
    if (dirty) { tab_draw(tab); if (tab == T_ORDER) { if (G.maker) build_draw(sel); else order_draw(sel); } else if (tab == T_UPG) upg_draw(sel); else if (tab == T_MARKET) market_draw(sel); else if (tab == T_ADS) ads_draw(sel); else deed_draw(sel); dirty = 0; }
    if (f <= 10) set_fade(32 - f * 32 / 10, 0);
    sparkle_step(0); if (tab == T_ORDER) order_icons(sel, f);
    frame();
    if (key_hit & (K_L | K_R | K_LEFT | K_RIGHT)) { tab = (tab + (key_hit & (K_R | K_RIGHT) ? 1 : NTAB - 1)) % NTAB; sel = 0; dirty = 1; sfx(SFX_MOVE); }
    if (key_rep & K_DOWN) { sel = (sel + 1) % cnt[tab]; dirty = 1; sfx(SFX_MOVE); } if (key_rep & K_UP) { sel = (sel + cnt[tab] - 1) % cnt[tab]; dirty = 1; sfx(SFX_MOVE); }
    if (key_hit & (K_B | K_START)) { sfx(SFX_BACK); break; }
    int redo = tab == T_ORDER && G.maker && key_hit & K_SELECT && G.des[sel].used;
    if (key_hit & K_A || redo) {
      dirty = 1; const char *err = NULL;
      if (tab == T_ORDER && G.maker) {
        int t = NTYPES + sel; Design *d = &G.des[sel];
        if (redo || !d->used) {
          if (d->used && des_in_use(sel)) err = "Sell or finish the ones you have first."; else if (TOOLING > G.cash) err = "Not enough cash.";
          else { fade_out(8); if (scene_studio(sel, 0)) { G.cash -= TOOLING; G.t_buys += TOOLING; } menu_open(); own_icons(); f = 0; }
        }
        else if (G.lot_sold >= build_cap()) err = "The workshop is done for today."; else if (build_cost(t) > G.cash) err = "Not enough cash.";
        else { int c = build_cost(t); Item it = {t, d->qual + 2, 0, rnd(NFAULT), c}; if (!stock_add(it)) err = "Your shelves are full."; else { G.cash -= c; G.t_buys += c; G.lot_sold++; sfx(SFX_BUY); sparkle_burst(24, 30 + (sel - own_top) * 32, 12); } }
      }
      else if (tab == T_SHOP) {
        if (sel == D_STAFF) { if (G.earned < STAFF_NEED) err = "Keep earning! It's not time yet."; else { sfx(SFX_OK); fade_out(8); scene_staff(); menu_open(); f = 0; if (G.maker) own_icons(); else for (int i = 0; i < NLOTS; i++) icon_load(i, &G.lots[i]); } }
        else if (sel == D_TROPHY) { sfx(SFX_OK); trophies_draw(); do { sparkle_step(0); frame(); } while (!(key_hit & (K_A | K_B | K_START))); sfx(SFX_BACK); }
        else if (G.earned < DEED_NEED) err = "Keep earning! It's not time yet.";
        else { sfx(SFX_OK); fade_out(8); cv_clear(); return sel + 1; }
      }
      else if (tab == 0) { Item l = G.lots[sel]; if (G.lot_sold >> sel & 1) err = "Already sold out."; else if (l.paid > G.cash) err = "Not enough cash."; else if (!stock_add(l)) err = "Your shelves are full."; else { G.cash -= l.paid; G.t_buys += l.paid; G.lot_sold |= 1 << sel; sfx(SFX_BUY); sparkle_burst(24, 30 + sel * 32, 10); } }
      else if (tab == 1) { int L = G.upg[sel]; if (L >= 3) err = "Already at the top!"; else if (upg_info[sel].cost[L] > G.cash) err = "Not enough cash."; else { G.cash -= upg_info[sel].cost[L]; G.t_upg += upg_info[sel].cost[L]; G.upg[sel]++; add_rep(2); sfx(SFX_WIN); sparkle_burst(140 + L * 13, 20 + sel * 13, 14); } }
      else if (tab == 3) { if (G.ad) err = "One campaign per day."; else if (ad_cost[sel] > G.cash) err = "Not enough cash."; else { G.cash -= ad_cost[sel]; G.t_buys += ad_cost[sel]; G.ad = sel + 1; sfx(SFX_BUY); } }
      if (err) { sfx(SFX_ERR); cv_rect(0, 146, 240, 14, C_R); txtc(120, 149, err, C_W); for (int i = 0; i < 40; i++) { if (tab == T_ORDER) order_icons(-1, 0); frame(); } }
    }
  }
  fade_out(8); cv_clear(); return 0;
}
// ---------------------------------------------------------------- stock room
int scene_stock(int pick) {
  int sel = 0, dirty = 1, pg = -1, got = -1; char b[40]; menu_open();
  for (int f = 0;; f++) {
    if (sel >= G.nstock) sel = G.nstock ? G.nstock - 1 : 0;
    if (dirty) {
      cv_titlebar(0, 0, 240, fmt(b, "STOCK ROOM  %d/%d", G.nstock, stock_cap())); body(); foot(G.nstock ? pick ? I_A " put on show   " I_B " back" : I_A " scrap   " I_B " exit" : I_B " exit"); int p = sel / 6; if (p != pg) { pg = p; for (int i = 0; i < 6; i++) if (p * 6 + i < G.nstock) icon_load(i, &G.stock[p * 6 + i]); }
      for (int i = 0; i < 6; i++) { int x = 6 + i % 3 * 42, y = 18 + i / 3 * 58, k = p * 6 + i; int open = k < stock_cap(); cv_rect(x, y, 40, 54, k == sel && G.nstock ? C_M : open ? C_P3 : C_K); cv_rect(x + 1, y + 1, 38, 52, open ? C_P1 : C_BG); if (k < G.nstock) { const Item *it = &G.stock[k]; txtc(x + 20, y + 42, fmt(b, "$%d", item_value(it)), C_Y); if (it->flags & IF_BROKEN) txt(x + 30, y + 3, I_WRENCH, C_R); if (it->flags & IF_GOLD) txt(x + 3, y + 3, I_STAR, C_Y); } }
      for (int i = 0; i * 6 < stock_cap(); i++) cv_rect(60 + i * 8, 137, 5, 4, i == p ? C_M : C_P3);
      cv_panel(134, 18, 104, 124, C_CY); if (G.nstock) { const Item *it = &G.stock[sel]; device_load(0, it); txtc(186, 88, item_name(b, it), C_W); txtc(186, 97, cond_txt(it), cond_col(it)); int g = item_value(it) - it->paid; txt(142, 109, "Worth", C_G); txtr(230, 109, fmt(b, "$%d", item_value(it)), C_Y); txt(142, 119, "You paid", C_G); txtr(230, 119, fmt(b, "$%d", it->paid), C_G); txt(142, 130, g < 0 ? "Loss" : "Profit", C_W); txtr(230, 130, money(b, g), g < 0 ? C_R : C_GR); } else txtc(186, 70, "Nothing here!", C_G);
      dirty = 0;
    }
    if (f <= 10) set_fade(32 - f * 32 / 10, 0);
    if (G.nstock) obj(154, 22 + isin(f * 3) / 120, S64, T_DEVA, OP_DEVA, 0, 0);
    for (int i = 0; i < 6; i++) if (pg * 6 + i < G.nstock) obj(10 + i % 3 * 42, 26 + i / 3 * 58, S32, T_ICON + i * 16, OP_WALK + i, 0, 0);
    frame(); int o = sel, n = G.nstock;
    if (n) { if (key_rep & K_RIGHT) sel = sel % 3 == 2 ? sel + 4 : sel + 1; if (key_rep & K_LEFT) sel = sel % 3 == 0 ? sel - 4 : sel - 1; if (key_rep & K_DOWN) sel += 3; if (key_rep & K_UP) sel -= 3; if (sel < 0) sel = o; if (sel >= n) sel = o / 6 != sel / 6 && o / 6 * 6 + 6 < n ? n - 1 : (key_rep & K_RIGHT ? n - 1 : o); if (o != sel) { dirty = 1; sfx(SFX_MOVE); } }
    if (key_hit & (K_B | K_START | K_SELECT)) { sfx(SFX_BACK); break; }
    if (n && key_hit & K_A && pick) { if (G.stock[sel].flags & IF_BROKEN) { sfx(SFX_ERR); cv_rect(0, 146, 240, 14, C_R); txtc(120, 149, "Fix it first. Nobody admires a broken one.", C_W); wait_frames(50); dirty = 1; } else { got = sel; break; } }
    else if (n && key_hit & K_A) { Item *it = &G.stock[sel]; int v = item_value(it) * 35 / 100 + 1; char q[80], nm[24]; if (ask(fmt(q, "Scrap the %s for $%d in parts?", item_name(nm, it), v), "SCRAP IT", "KEEP IT")) { G.cash += v; G.t_sales += v; stock_remove(sel); sfx(SFX_CASH); } pg = -1; dirty = 1; }
  }
  fade_out(8); cv_clear(); return got;
}
// ---------------------------------------------------------------- workbench
int scene_bench_menu(void) {
  int fixed = 0;
  for (;;) {
    u8 ids[MAX_JOBS + MAX_STOCK]; int n = 0, sel = 0, top = 0, dirty = 1, go = 0; char b[48], nm[24];
    for (int i = 0; i < MAX_JOBS; i++) if (G.jobs[i].active) ids[n++] = i;
    for (int i = 0; i < G.nstock; i++) if (G.stock[i].flags & IF_BROKEN || G.stock[i].cond < 4) ids[n++] = 100 + i;
    menu_open(); cv_titlebar(0, 0, 240, "WORKBENCH");
    for (int f = 0;; f++) {
      if (dirty) {
        body(); foot(n ? I_A " fix   " I_B " exit" : I_B " exit"); if (sel < top) top = sel; if (sel > top + 5) top = sel - 5;
        if (!n) txtc(120, 70, "Nothing to fix. Everything's mint!", C_G);
        for (int i = top; i < n && i < top + 6; i++) {
          int y = 17 + (i - top) * 21, s = i == sel; cv_rect(4, y, 164, 20, s ? C_M : C_P1); if (s) cv_rect(4, y, 164, 1, C_M5);
          if (ids[i] < 100) { Job *j = &G.jobs[ids[i]]; txt(9, y + 1, dev(j->type)->name, C_W); txt(9, y + 10, fmt(b, "%s  " I_CLOCK "%dd  %s", look_name[j->look], j->days, fault_name(j->type, j->fault)), s ? C_W : C_O); txtr(163, y + 1, fmt(b, "+$%d", j->fee), C_Y); }
          else { Item *it = &G.stock[ids[i] - 100]; txt(9, y + 1, item_name(nm, it), C_W); int x = txt(9, y + 10, cond_txt(it), s ? C_W : cond_col(it)); if (it->flags & IF_BROKEN) txt(x + 6, y + 10, fault_name(it->type, it->fault), s ? C_W : C_P5); txtr(163, y + 2, fmt(b, "Parts $%d", parts_cost(it->type)), s ? C_W : C_G); }
        }
        cv_panel(172, 17, 66, 126, C_CY); if (n) { Item it = {0}; if (ids[sel] < 100) { it.type = G.jobs[ids[sel]].type; it.flags = IF_BROKEN; txtc(205, 88, look_name[G.jobs[ids[sel]].look], C_O); txtc(205, 103, "THEY PAY", C_P5); fmt(b, "+$%d", G.jobs[ids[sel]].fee); txt2(205 - txtw(b), 116, b, C_W, C_GR); } else { it = G.stock[ids[sel] - 100]; txtc(205, 84, "MY STOCK", C_CY); txt(180, 95, "Now", C_G); txtr(232, 95, fmt(b, "$%d", item_value(&it)), C_G); Item g = it; g.flags &= ~IF_BROKEN; if (g.cond < 4) g.cond++; txt(180, 105, "Then", C_G); txtr(232, 105, fmt(b, "$%d", item_value(&g)), C_Y); int gn = item_value(&g) - item_value(&it) - parts_cost(it.type); txtc(205, 115, gn < 0 ? "YOU LOSE" : "YOU GAIN", C_P5); money(b, gn); if (txtw(b) < 27) txt2(205 - txtw(b), 125, b, C_W, gn < 0 ? C_R : C_GR); else txtc(205, 129, b, gn < 0 ? C_R : C_GR); } device_load(0, &it); }
        dirty = 0;
      }
      if (f <= 10) set_fade(32 - f * 32 / 10, 0);
      if (n) obj(173, 18 + isin(f * 3) / 250, S64, T_DEVA, OP_DEVA, 0, 0);
      frame();
      if (n && key_rep & K_DOWN) { sel = (sel + 1) % n; dirty = 1; sfx(SFX_MOVE); } if (n && key_rep & K_UP) { sel = (sel + n - 1) % n; dirty = 1; sfx(SFX_MOVE); }
      if (key_hit & (K_B | K_START)) { sfx(SFX_BACK); break; }
      if (n && key_hit & K_A) { int c = ids[sel] < 100 ? 0 : parts_cost(G.stock[ids[sel] - 100].type); if (c > G.cash) { sfx(SFX_ERR); cv_rect(0, 146, 240, 14, C_R); txtc(120, 149, "Can't afford the parts.", C_W); } else { G.cash -= c; G.t_buys += c; if (c) G.stock[ids[sel] - 100].paid += c; go = 1; sfx(SFX_OK); break; } }
    }
    fade_out(8); cv_clear(); if (!go) return fixed;
    Item it = {0}; Job *j = NULL; if (ids[sel] < 100) { j = &G.jobs[ids[sel]]; it.type = j->type; it.fault = j->fault; it.flags = IF_BROKEN; } else it = G.stock[ids[sel] - 100];
    int s = scene_repair(it.fault % NFAULT, &it, dev(it.type)->name); music(MUS_SHOP0 + G.loc); fixed = 1; menu_open(); cv_titlebar(0, 0, 240, "WORK DONE"); body(); foot(I_A " ok");
    if (j) {
      int story = j->active == 2 ? tale_of(j->look) : -1, pay = job_finish(j, s), gift = 0; const char *thx = NULL; if (story >= 0) { if (s >= 45) { thx = chapter(story)->thanks; gift = story_finish(story); } else story_failed(story); }
      portrait_load(j->look); it.flags = s >= 45 ? 0 : IF_BROKEN; device_load(0, &it); cv_panel(84, 30, 146, 100, C_M); if (!thx) txt(92, 36, look_name[j->look], C_M5);
      txt_wrap(92, thx ? 37 : 48, 130, thx ? thx : s >= 92 ? "Wow, it's better than new! Here's a little extra." : s >= 45 ? "It works again! Thank you so much." : "Hmm, it still acts up. I'll pay half.", C_W, 999); if (gift) txt(92, 95, "Plus a gift!", C_M5); txt2(92, 106, fmt(b, "+$%d", pay + gift), C_W, C_Y); sfx(SFX_CASH);
      for (int f = 0; f < 8 || !(key_hit & (K_A | K_B)); f++) { if (f <= 8) set_fade(32 - f * 4, 0); portrait_draw(12, 34, s >= 45 ? FACE_HAPPY : FACE_ANGRY, 0); obj(162, 63 + isin(f * 3) / 120, S64, T_DEVA, OP_DEVA, 0, 0); frame(); }
    } else {
      Item *q = &G.stock[ids[sel] - 100]; int v0 = item_value(q); stock_fixed(q, s);
      device_load(0, q); cv_panel(20, 30, 200, 100, C_CY); txt(100, 40, item_name(nm, q), C_W); txt(100, 54, cond_txt(q), cond_col(q)); txt(100, 70, "Before", C_G); txtr(210, 70, fmt(b, "$%d", v0), C_G); txt(100, 81, "Worth now", C_G); txtr(210, 81, fmt(b, "$%d", item_value(q)), C_Y); txt(100, 92, "Profit so far", C_G); { int g = item_value(q) - q->paid; txtr(210, 92, money(b, g), g < 0 ? C_R : C_GR); } txt(100, 110, s >= 45 ? "Back on the shelf!" : "No luck this time.", s >= 45 ? C_GR : C_R);
      for (int f = 0; f < 8 || !(key_hit & (K_A | K_B)); f++) { if (f <= 8) set_fade(32 - f * 4, 0); if (s >= 70 && f % 30 == 5) sparkle_burst(60, 80, 5); sparkle_step(0); obj(28, 46 + isin(f * 3) / 100, S64, T_DEVA, OP_DEVA, 0, 0); frame(); }
    }
    fade_out(8); cv_clear();
  }
}
// ---------------------------------------------------------------- pause
static void help_draw(void) {
  cv_panel(8, 8, 224, 144, C_CY); txt(16, 14, "HOW TO RUN A SHOP", C_Y); txt_wrap(16, 28, 208, I_RIGHT " Stand behind the counter and press " I_A " to serve.\n" I_RIGHT " The deal card shows what you make. Green is profit, red is a loss.\n" I_RIGHT " HAGGLE starts at the suggested price " I_STAR ". Pushing too far costs hearts.\n" I_RIGHT " Buy low, fix at the workbench, sell high.\n" I_RIGHT " Upgrades and ads: the terminal by the window.\n" I_RIGHT " R opens your notebook: goals, people, collection.\n" I_RIGHT " Rent is due nightly. Three nights in debt and it's over.", C_W, 999);
}
int scene_pause(void) {
  int sel = 0, dirty = 1; char b[40];
  for (;;) {
    if (dirty) {
      const char *o[5] = {"RESUME", "NOTEBOOK", "HOW TO PLAY", G.music ? "MUSIC: ON" : "MUSIC: OFF", "QUIT TO TITLE"}; cv_clear(); cv_panel(6, 22, 106, 80, C_M); cv_titlebar(8, 24, 102, "PAUSED"); menu_list(12, 39, o, 5, sel, 94);
      cv_panel(118, 22, 116, 118, C_CY); txt(126, 28, G.shop, C_Y); txt(126, 38, rank_name[G.rank], C_CY);
      static const char *const n[5] = {"Sold", "Bought", "Traded", "Fixed", "Earned"}; int v[5] = {G.n_sold, G.n_bought, G.n_traded, G.n_fixed, G.earned}; for (int i = 0; i < 5; i++) { txt(126, 54 + i * 12, n[i], C_G); txtr(226, 54 + i * 12, fmt(b, i == 4 ? "$%d" : "%d", v[i]), C_W); }
      txt(126, 118, "Rent tonight", C_G); txtr(226, 118, fmt(b, "$%d", rent_today()), C_R); cv_bar(126, 129, 100, 6, G.rep, 100, C_Y);
      cv_panel(6, 104, 106, 36, C_P3); txt(12, 107, "Saves every", C_P5); txt(12, 117, "morning.", C_P5); txt(12, 128, VERSION, C_P5); dirty = 0;
    }
    mframe();
    if (key_rep & K_DOWN) { sel = (sel + 1) % 5; dirty = 1; sfx(SFX_MOVE); } if (key_rep & K_UP) { sel = (sel + 4) % 5; dirty = 1; sfx(SFX_MOVE); }
    if (key_hit & (K_B | K_START)) { sfx(SFX_BACK); return 0; }
    if (key_hit & K_A) {
      sfx(SFX_OK); dirty = 1; if (sel == 0) return 0; if (sel == 1) return 2;
      if (sel == 2) { cv_clear(); help_draw(); do mframe(); while (!(key_hit & (K_A | K_B | K_START))); }
      if (sel == 3) { G.music ^= 1; music_enable(G.music); }
      if (sel == 4) { cv_clear(); if (ask("Quit? You'll restart from this morning.", "QUIT", "KEEP PLAYING")) return 1; }
    }
  }
}
// ---------------------------------------------------------------- morning paper
void scene_news(void) {
  char b[64]; int own = G.hot >= NTYPES; Item h = {G.hot, 3, 0, 0, 0}, c = {own ? G.hot : G.cold, 2, 0, 0, 0}; music(MUS_NIGHT); show_post(G.loc); set_fade(32, 0); cv_clear(); device_load(0, &h); icon_load(0, &c);
  cv_panel(10, 8, 220, 144, C_W); cv_rect(13, 11, 214, 20, C_W); txt(20, 17, "THE POCKET POST", C_K); txtr(220, 17, fmt(b, "DAY %d", G.day), C_K); cv_rect(13, 32, 214, 1, C_M);
  txt(92, 40, own ? "EVERYONE WANTS A" : "HOT TODAY", C_GR); txt2(92, 49, dev(G.hot)->name, C_W, C_M5); txt(92, 68, !own ? fmt(b, "Prices up %d%%. Stock up!", trend_of(G.hot) - 100) : trend_of(G.hot) >= 100 ? fmt(b, "Hype +%d%%. Build more!", trend_of(G.hot) - 100) : "The talk of the town today.", C_G);
  if (own) { txt(92, 84, "FROM THE WORKSHOP", C_CY); txt(92, 95, fmt(b, "%d models, %d sold", des_count(), G.own_sold), C_W); txt(92, 105, "Fresh designs sell best.", C_G); }
  else { txt(92, 84, "COOLING OFF", C_R); txt(92, 95, dev(G.cold)->name, C_W); txt(92, 105, fmt(b, "Down %d%%. Buy low?", 100 - G.trend[G.cold]), C_G); }
  cv_rect(16, 119, 208, 1, C_P3); txt_wrap(20, 123, 200, G.day == 1 ? "New shop opens today! Neighbors are curious." : event_text[G.event], C_Y, 999); txtr(222, 140, I_A " open up", C_CY);
  for (int f = 0;; f++) { if (f <= 20) set_fade(32 - f * 32 / 20, 0); neon_pic(f); obj(20, 38 + isin(f * 3) / 100, S64, T_DEVA, OP_DEVA, 0, 0); if (!own) obj(190, 84, S32, T_ICON, OP_WALK, 0, 0); frame(); if (f > 15 && key_hit & (K_A | K_START)) break; }
  sfx(SFX_OK); if (G.day == 1) { cv_clear(); help_draw(); for (int f = 0; f < 20 || !(key_hit & (K_A | K_START)); f++) { neon_pic(f); frame(); } sfx(SFX_OK); }
  fade_out(16); cv_clear();
}
// ---------------------------------------------------------------- evening results
int scene_results(void) {
  char b[64]; int wage = wage_today(), rent = rent_today() + wage, lost = 0; music(MUS_NIGHT); G.cash -= rent;
  for (int i = 0; i < MAX_JOBS; i++) if (G.jobs[i].active && --G.jobs[i].days == 0) { if (G.jobs[i].active == 2) story_failed(tale_of(G.jobs[i].look)); else add_bond(G.jobs[i].look, -3); G.jobs[i].active = 0; lost++; add_rep(-5); }
  static const u8 mail[4] = {0, 9, 22, 48}; if (G.upg[U_WEB]) { G.t_web = mail[G.upg[U_WEB]] * rrange(80, 120) / 100; G.cash += G.t_web; G.earned += G.t_web; }
  int net = G.t_sales + G.t_repair + G.t_web + G.t_arcade - G.t_buys - G.t_upg - rent; int old = G.rank; while (G.rank < 4 && G.earned >= rank_need[G.rank + 1]) G.rank++;
  if (G.cash < 0) G.strikes++; else G.strikes = 0;
  show_post(G.loc); for (int i = 0; i < NCOL; i++) if (i < COL_N0 || i > COL_N5) pal[i + 1] = mix(pal[i + 1], 0x2402, 12);
  set_fade(32, 0); cv_clear(); portrait_load(G.look); cv_panel(82, 4, 154, 152, C_CY); cv_titlebar(84, 6, 150, fmt(b, "DAY %d RESULTS", G.day)); fade_in(16);
  const char *const n[6] = {"Sales", "Repairs", "Arcade & mail", "Stock & parts", G.moves && G.lease_day == G.day ? "Moving costs" : "Upgrades", wage ? "Rent & wages" : "Rent"}; int v[6] = {G.t_sales, G.t_repair, G.t_arcade + G.t_web, -G.t_buys, -G.t_upg, -rent}; int mood = net >= 0 ? FACE_HAPPY : FACE_NEUTRAL;
  #define PF(k) for (int q = 0; q < (k); q++) { portrait_draw(10, 64, mood, 0); sparkle_step(0); neon_pic(g_frame); frame(); }
  for (int i = 0; i < 6; i++) { int y = 24 + i * 11; txt(90, y, n[i], C_G); int s = 0, a = absi(v[i]); do { s += a / 14 + 1; if (s > a) s = a; cv_rect(170, y, 60, 9, C_BG); txtr(230, y, fmt(b, "%s$%d", v[i] < 0 ? "-" : v[i] ? "+" : "", s), v[i] < 0 ? C_R : v[i] ? C_GR : C_P3); if (g_frame % 3 == 0) sfx(SFX_TALK); PF(1) } while (s < a && !(key_held & K_A)); if (s < a) { cv_rect(170, y, 60, 9, C_BG); txtr(230, y, fmt(b, "%s$%d", v[i] < 0 ? "-" : "+", a), v[i] < 0 ? C_R : C_GR); } PF(4) }
  cv_rect(90, 91, 140, 1, C_P3); txt(90, 95, "TODAY", C_W); fmt(b, "%s$%d", net < 0 ? "-" : "+", absi(net)); txt2(230 - txtw(b) * 2, 93, b, C_W, net < 0 ? C_R : C_GR); sfx(net >= 0 ? SFX_CASH : SFX_SAD); if (net >= 0) sparkle_burst(200, 100, 10); PF(14)
  int was = G.cash - net; txt(90, 112, "Cash", C_G); fmt(b, "%s$%d", G.cash < 0 ? "-" : "", absi(G.cash)); txtr(230, 112, b, G.cash < 0 ? C_R : C_Y); int ax = 227 - txtw(b) - txtw(I_RIGHT); txt(ax, 112, I_RIGHT, C_P5); txtr(ax - 3, 112, fmt(b, "%s$%d", was < 0 ? "-" : "", absi(was)), C_G);
  txt(90, 124, rank_name[G.rank], C_CY); if (G.rank < 4) cv_bar(90, 134, 140, 7, G.earned - rank_need[G.rank], rank_need[G.rank + 1] - rank_need[G.rank], C_M);
  if (lost) txt(90, 144, "A repair was late! " I_STAR " down", C_R); else if (G.strikes) txt(90, 144, fmt(b, "In debt! Warning %d of 3", G.strikes), C_R); else txtr(230, 144, I_A " next day", C_P5);
  if (G.rank > old) { PF(20) sfx(SFX_WIN); cv_panel(20, 20, 200, 40, C_Y); txtc(120, 26, G.rank == 4 ? "You built an empire!" : "RANK UP!", C_Y); txt2(120 - txtw(rank_name[G.rank]), 38, rank_name[G.rank], C_W, C_M5); for (int i = 0; i < 6; i++) { sparkle_burst(rrange(30, 210), rrange(20, 70), 5); PF(8) } }
  do { PF(1) } while (!(key_hit & (K_A | K_START))); sfx(SFX_OK);
  { int got[NACH] = {[ACH_BRAND] = G.own_sold >= 25, [ACH_FRIENDS] = stories_done() == NTALE, [ACH_BOOK] = book_count() == NTYPES, [ACH_GOALS] = G.goals_done >= 15}; for (int i = 0; i < NACH; i++) if (got[i] && !(G.ach >> i & 1)) { cv_clear(); trophy(i); } }
  if (G.strikes >= 3) {
    mood = FACE_ANGRY; music(-1); sfx(SFX_SAD); cv_clear(); cv_panel(30, 24, 180, 40, C_R); txt2(120 - txtw("LEASE ENDED"), 28, "LEASE ENDED", C_W, C_R); txtc(120, 50, fmt(b, "%s closed after %d days.", G.shop, G.day), C_G); PF(40) do { PF(1) } while (!(key_hit & (K_A | K_START)));
    u32 ach = G.ach; memset(&G, 0, sizeof G); G.ach = ach; save_game(); slot_erase(slot); return 0;
  }
  fade_out(20); cv_clear(); return 1;
}
