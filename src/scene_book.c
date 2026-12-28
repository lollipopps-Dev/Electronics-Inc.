// The notebook (goals, people, collection), the display case and the staff page.
#include "game.h"
#include <string.h>
enum { B_GOALS, B_PEOPLE, B_BOOK, NB };
static void tabs(int t) {
  static const char *const n[NB] = {"GOALS", "PEOPLE", "COLLECTION"}; static const u8 wd[NB] = {60, 64, 88}; cv_rect(0, 0, 240, 13, C_K); txt(3, 3, "L", C_Y); txt(232, 3, "R", C_Y);
  for (int i = 0, x = 12; i < NB; x += wd[i++] + 1) { cv_rect(x, i == t ? 0 : 2, wd[i], i == t ? 13 : 10, i == t ? C_M : C_P1); if (i == t) cv_rect(x, 0, wd[i], 1, C_M5); txtc(x + wd[i] / 2 + 1, 3, n[i], i == t ? C_W : C_P5); }
}
static void hearts(int x, int y, int look) { int l = bond_level(look); if (l < 0) { txt(x, y, "COLD", C_B); return; } for (int i = 0; i < 4; i++) txt(x + i * 9, y, I_HEART, i < l ? C_R : C_P1); }
static const char *favor_text(char *b, int r) {
  const Chapter *c = chapter(r); const char *n = tales[r].look < NLOOKS ? look_name[tales[r].look] : "";
  if (G.story[r].state == 2) return fmt(b, "%s: %s is on your bench", n, dev(c->type)->name);
  return fmt(b, c->gold ? "%s: a golden %s" : "%s: a %s, %s or better", n, favor_name(r), cond_name[c->cond]);
}
static void goals_draw(void) {
  char b[80]; body(); int left = G.goal_until - G.day; txt(8, 17, "THIS WEEK", C_Y); txtr(232, 17, left <= 1 ? "Last day!" : fmt(b, "%d days left", left), left <= 1 ? C_O : C_P5);
  for (int i = 0; i < 3; i++) {
    const Goal *g = &G.goal[i]; int y = 28 + i * 22; cv_rect(6, y, 228, 20, C_P1); cv_rect(6, y, 2, 20, g->done ? C_GR : C_M); txt(13, y + 2, goal_text(b, g), g->done ? C_GR : C_W);
    txtr(230, y + 2, g->done ? I_CHECK " done" : fmt(b, "$%d", goal_reward()), g->done ? C_GR : C_Y); cv_bar(13, y + 12, 160, 5, g->have, g->need, g->done ? C_GR : C_M); txtr(230, y + 11, fmt(b, "%d/%d", g->have, g->need), C_G);
  }
  txt(8, 97, "FAVORS", C_Y); int n = 0; for (int r = 0; r < NTALE && n < 4; r++) if (G.story[r].state) { int have = favor_match(r) >= 0; txt(8, 108 + n * 9, favor_text(b, r), have ? C_GR : C_W); if (have) txtr(234, 108 + n * 9, I_CHECK, C_GR); n++; }
  if (!n) txt(8, 109, "Nobody needs anything right now.", C_P5); if (n < 3) txtr(232, 97, "All three goals: triple bonus", C_P5); foot(fmt(b, "Goals done: %d   " I_B " exit", G.goals_done));
}
static void people_draw(int sel) {
  char b[96]; body(); foot(I_UP I_DOWN " look   " I_B " exit"); int pg = sel / 6;
  for (int i = pg * 6; i < pg * 6 + 6; i++) { int y = 16 + i % 6 * 15, k = i + 4, met = G.met[i]; if (i == sel) { cv_rect(4, y, 154, 14, C_M); cv_rect(4, y, 154, 1, C_M5); }
    txt(9, y + 4, met ? look_name[k] : "???", met ? C_W : C_P5); if (met) hearts(116, y + 4, k); int r = tale_of(k); if (met && r >= 0) for (int q = 0; q < 3; q++) txt(74 + q * 9, y + 4, q < G.story[r].step ? I_STAR : I_STAR0, q < G.story[r].step ? C_Y : i == sel ? C_M5 : C_P3); }
  for (int p = 0; p < 3; p++) cv_rect(72 + p * 8, 108, 5, 3, p == pg ? C_M : C_P3);
  cv_panel(162, 15, 74, 98, C_CY); cv_panel(4, 113, 232, 32, C_M); int k = sel + 4, r = tale_of(k);
  if (!G.met[sel]) { txtc(199, 60, "?", C_P5); txt(12, 120, "You haven't done business yet.", C_P5); return; }
  portrait_load(k); int x = txt(12, 118, traits[look_trait[k]].tag, C_CY); txt(x, 118, fmt(b, G.met[sel] == 1 ? ", 1 deal" : ", %d deals", G.met[sel]), C_G);
  const char *m = r >= 0 && G.story[r].state ? favor_text(b, r) : r >= 0 && G.story[r].step >= 3 ? "Story complete. A friend for life!" : memory_line(b, k, 0); char w[96]; const char *cut = m && r >= 0 && G.story[r].state ? strchr(m, ':') + 2 : NULL; if (m) txt(12, 130, !cut ? m : fmt(w, G.story[r].state == 1 ? "Wants %s" : "%s", cut), C_W);
}
static void shade(int bank) { for (int i = 1; i < 16; i++) pal[256 + bank * 16 + i] = 0x2C66; pal_dirty = 1; }       // unknown machines are shadows
static void book_icons(int pg) { for (int i = 0; i < 12; i++) { int t = pg * 12 + i; vcopy(spr_dev32 + t * 1024, OBJVRAM + (T_DEVB + i * 16) * 32, 512); if (G.book[t]) obj_pal(3 + i, (G.book[t] & 8 ? pal_devgold : pal_dev) + t * 16); else shade(3 + i); } }
static void book_draw(int sel) {
  char b[48]; body(); foot(fmt(b, "Found %d of %d   " I_B " exit", book_count(), NTYPES)); int pg = sel / 12, k = G.book[sel];
  for (int i = 0; i < 12; i++) { int t = pg * 12 + i, x = 4 + i % 4 * 34, y = 16 + i / 4 * 42, q = G.book[t]; cv_rect(x, y, 33, 40, t == sel ? C_M : C_P3); cv_rect(x + 1, y + 1, 31, 38, C_P1); if (q) for (int s = 0; s < 5; s++) cv_rect(x + 4 + s * 5, y + 35, 4, 2, s < (q & 7) ? (q & 7) == 5 ? C_Y : C_CY : C_BG); if (q & 8) txt(x + 23, y + 3, I_STAR, C_Y); }
  cv_panel(142, 15, 95, 128, k ? C_CY : C_P3); Item it = {sel, 3, k & 8 ? IF_GOLD : 0, 0, 0}; device_load(0, &it); if (!k) shade(OP_DEVA);
  txtc(190, 80, k ? dev(sel)->name : "???", C_W); txtc(190, 89, k ? fmt(b, "%s   %s", dev(sel)->year, cond_name[clampi((k & 7) - 1, 0, 4)]) : "Not found yet", k ? C_CY : C_P5); if (k) txt_wrap(147, 100, 85, dev(sel)->blurb, C_G, 999); else txt_wrap(147, 100, 85, "Own one to fill this page.", C_P5, 999);
}
void scene_notebook(void) {
  int tab = 0, sel = 0, dirty = 1, pg = -1; menu_open();
  for (int f = 0;; f++) {
    if (dirty) { tabs(tab); if (tab == B_GOALS) goals_draw(); else if (tab == B_PEOPLE) people_draw(sel); else { if (pg != sel / 12) book_icons(pg = sel / 12); book_draw(sel); } dirty = 0; }
    if (f <= 10) set_fade(32 - f * 32 / 10, 0);
    if (tab == B_PEOPLE && G.met[sel]) portrait_draw(167, 15, bond_level(sel + 4) >= 2 ? FACE_HAPPY : bond_level(sel + 4) < 0 ? FACE_ANGRY : FACE_NEUTRAL, 0);
    if (tab == B_BOOK) { obj(158, 17 + isin(f * 3) / 120, S64, T_DEVA, OP_DEVA, 0, 0); for (int i = 0; i < 12; i++) obj(4 + i % 4 * 34, 17 + i / 4 * 42, S32, T_DEVB + i * 16, 3 + i, 0, 0); }
    frame(); int o = sel, n = tab == B_PEOPLE ? NREG : NTYPES;
    if (key_hit & (K_L | K_R) || (tab == B_GOALS && key_hit & (K_LEFT | K_RIGHT))) { tab = (tab + (key_hit & (K_R | K_RIGHT) ? 1 : NB - 1)) % NB; sel = o = 0; pg = -1; dirty = 1; sfx(SFX_MOVE); }
    else if (tab == B_PEOPLE) { if (key_rep & K_DOWN) sel = (sel + 1) % n; if (key_rep & K_UP) sel = (sel + n - 1) % n; if (key_rep & K_RIGHT) sel = (sel + 6) % n; if (key_rep & K_LEFT) sel = (sel + n - 6) % n; }
    else if (tab == B_BOOK) { if (key_rep & K_RIGHT) sel = sel % 4 < 3 ? sel + 1 : (sel + 9) % n; if (key_rep & K_LEFT) sel = sel % 4 ? sel - 1 : (sel + 15) % n; if (key_rep & K_DOWN) sel = (sel + 4) % n; if (key_rep & K_UP) sel = (sel + n - 4) % n; }
    if (o != sel) { dirty = 1; sfx(SFX_MOVE); }
    if (key_hit & (K_B | K_START | K_SELECT)) { sfx(SFX_BACK); break; }
  }
  fade_out(8); cv_clear();
}
// ---------------------------------------------------------------- display case
static void case_open(void) { menu_open(); cv_titlebar(0, 0, 240, "DISPLAY CASE"); for (int i = 0; i < NCASE; i++) if (G.case_on >> i & 1) icon_load(i, &G.shown[i]); }
void scene_case(void) {
  int sel = 0, dirty = 1; char b[80], nm[24]; case_open();
  for (int f = 0;; f++) {
    if (dirty) {
      int on = G.case_on >> sel & 1; const Item *it = &G.shown[sel]; body(); foot(on ? I_A " take out   " I_B " exit" : I_A " put on show   " I_B " exit");
      for (int i = 0; i < NCASE; i++) { int x = 6 + i * 46; cv_rect(x, 24, 44, 54, i == sel ? C_M : C_P3); cv_rect(x + 1, 25, 42, 52, C_P1); cv_rect(x + 1, 66, 42, 11, C_P3); if (!(G.case_on >> i & 1)) txtc(x + 22, 44, "+", C_P5); else { if (G.shown[i].flags & IF_GOLD) txt(x + 4, 68, I_STAR, C_Y); if (G.shown[i].cond == 4) txt(x + 32, 68, I_CHECK, C_GR); } }
      cv_panel(6, 84, 228, 58, C_CY); if (on) { txt(14, 90, item_name(nm, it), C_W); txtr(226, 90, cond_name[it->cond], C_GR); } else txt(14, 90, "An empty spot", C_P5);
      txt_wrap(14, 103, 212, "Pieces on show are never sold. Each one gets you better offers, mint and gold ones even more.", C_G, 999); txtr(226, 131, fmt(b, "Offers +%d%%", case_bonus()), C_Y); dirty = 0;
    }
    if (f <= 10) set_fade(32 - f * 32 / 10, 0);
    for (int i = 0; i < NCASE; i++) if (G.case_on >> i & 1) obj(12 + i * 46, 32 + (i == sel ? isin(f * 4) / 160 : 0), S32, T_ICON + i * 16, OP_WALK + i, 0, 0);
    sparkle_step(0); frame();
    if (key_rep & K_RIGHT) { sel = (sel + 1) % NCASE; dirty = 1; sfx(SFX_MOVE); } if (key_rep & K_LEFT) { sel = (sel + NCASE - 1) % NCASE; dirty = 1; sfx(SFX_MOVE); }
    if (key_hit & (K_B | K_START)) { sfx(SFX_BACK); break; }
    if (key_hit & K_A) {
      dirty = 1; const char *err = NULL;
      if (G.case_on >> sel & 1) { if (stock_add(G.shown[sel])) { G.case_on &= ~(1 << sel); sfx(SFX_OK); } else err = "Your shelves are full."; }
      else if (!G.nstock) err = "Nothing in stock to show.";
      else { sfx(SFX_OK); fade_out(8); int k = scene_stock(1); if (k >= 0) { G.shown[sel] = G.stock[k]; stock_remove(k); G.case_on |= 1 << sel; sfx(SFX_WIN); sparkle_burst(28 + sel * 46, 46, 12); } case_open(); f = 0; }
      if (err) { sfx(SFX_ERR); cv_rect(0, 146, 240, 14, C_R); txtc(120, 149, err, C_W); wait_frames(40); }
    }
  }
  fade_out(8); cv_clear();
}
// ---------------------------------------------------------------- staff: the three people you did not pick at the start
void scene_staff(void) {
  int sel = 0, dirty = 1; char b[80]; menu_open();
  for (int f = 0;; f++) {
    int who[3], n = 0; for (int i = 0; i < 4; i++) if (i != G.look) who[n++] = i; int cur = G.staff ? G.staff - 1 : who[sel]; const StaffInfo *s = &staff_info[cur];
    if (dirty) {
      cv_titlebar(0, 0, 240, G.staff ? "YOUR EMPLOYEE" : "HELP WANTED"); body(); foot(G.staff ? I_A " choose   " I_B " exit" : I_A " hire   " I_B " exit"); cv_panel(162, 15, 74, 98, C_CY); portrait_load(cur);
      if (!G.staff) for (int i = 0; i < 3; i++) { int y = 17 + i * 32; const StaffInfo *q = &staff_info[who[i]]; cv_panel(4, y, 154, 30, i == sel ? C_M : C_P3); txt(12, y + 6, look_name[who[i]], C_W); txtr(150, y + 6, fmt(b, "$%d a day", q->wage), C_Y); txt(12, y + 17, q->tag, C_CY); }
      else {
        txt2(8, 16, look_name[cur], C_W, C_M5); txt(8, 33, s->tag, C_CY); txt(8, 45, fmt(b, "$%d a day", wage_today()), C_Y); int l = staff_level(); for (int i = 0; i < 3; i++) txt(120 + i * 10, 45, i < l ? I_STAR : I_STAR0, i < l ? C_Y : C_P3);
        const char *o[3] = {G.staff_task == TASK_COUNTER ? "Counter  " I_CHECK : "Counter", G.staff_task == TASK_BENCH ? "Workbench  " I_CHECK : "Workbench", "Let go"}; cv_panel(4, 58, 154, 48, C_M); menu_list(8, 64, o, 3, sel, 146);
      }
      cv_panel(4, 114, 232, 30, C_P3); txt_wrap(12, 119, 216, !G.staff ? s->about : sel == 0 ? "Serves customers while you are away from the counter." : sel == 1 ? "Fixes customer jobs first, then broken stock. You pay for the parts." : "Say goodbye. You can hire again any time.", C_W, 999); dirty = 0;
    }
    if (f <= 10) set_fade(32 - f * 32 / 10, 0);
    portrait_draw(167, 15, G.staff ? FACE_HAPPY : FACE_NEUTRAL, 0); sparkle_step(0); frame();
    if (key_rep & K_DOWN) { sel = (sel + 1) % 3; dirty = 1; sfx(SFX_MOVE); } if (key_rep & K_UP) { sel = (sel + 2) % 3; dirty = 1; sfx(SFX_MOVE); }
    if (key_hit & (K_B | K_START)) { sfx(SFX_BACK); break; }
    if (key_hit & K_A) {
      if (!G.staff) { if (ask(fmt(b, "Hire %s for $%d a day?", look_name[cur], s->wage), "WELCOME!", "NOT NOW")) { G.staff = cur + 1; G.staff_days = 0; G.staff_task = s->bench ? TASK_BENCH : TASK_COUNTER; sel = 0; sfx(SFX_WIN); sparkle_burst(198, 60, 14); } }
      else if (sel < 2) { G.staff_task = sel; sfx(SFX_OK); }
      else if (ask(fmt(b, "Let %s go? Their experience is lost.", look_name[cur]), "GOODBYE", "KEEP")) { G.staff = 0; sel = 0; sfx(SFX_BACK); }
      dirty = 1;
    }
  }
  fade_out(8); cv_clear();
}
