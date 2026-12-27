// Close-up at the counter: talk, haggle, shake hands (or don't)
#include "game.h"
#include <string.h>
static const char *const l_open[4][3] = {
  {"I've wanted a %s for ages. Would you take $%d?", "Is that %s for sale? I've got $%d on me.", "Ooh, a %s! How about $%d?"},
  {"Clearing out my closet. $%d for this %s?", "Need the cash. $%d and this %s is yours.", "Found this %s. I'd want $%d for it."},
  {"Swap you my %s for your %s?", "My %s, your %s. What do you say?", "Trade? My %s for that %s."},
  {"My %s just died. Could you fix it for $%d?", "This %s won't turn on. $%d enough?", "Please save my %s! I can pay $%d."},
};
static const char *const l_yes[4] = {"Deal! You're the best.", "Sold! Pleasure doing business.", "Okay, that's fair.", "Yes! I'll tell my friends."};
static const char *const l_no[4] = {"Hmm, no. How about $%d?", "Too steep for me. $%d?", "Meet me closer to $%d?", "I was thinking $%d."};
static const char *const l_mad[3] = {"Are you joking? $%d, tops.", "Ouch! No way. $%d.", "Be serious! $%d."};
static const char *const l_bye[3] = {"Forget it. I'm leaving.", "I'll try somewhere else.", "What a waste of time."};
static int mood; static int slide;
static void draw_scene(Visitor *v, int talking, int t) {
  int bob = isin(t * 2) / 90;
  sparkle_step(0);
  if (v->kind == V_TRADE) { obj(76, 46 + bob, S64, T_DEVA, OP_DEVA, 1, 0); obj(170 + (slide > 0 ? slide : 0), 46 - bob, S64, T_DEVB, OP_DEVB, 1, 0); }
  else obj(122 + (slide > 0 ? slide * (v->kind == V_BUY ? 1 : -1) : 0), 46 + bob, S64, T_DEVA, OP_DEVA, 1, 0);
  portrait_draw(8 - slide, 5 + (talking && t % 10 < 5 ? 1 : 0), talking && t % 12 < 6 ? FACE_TALK : mood, 1);
}
static void info(int x, int y, int w, const char *tag, const Item *i, int col, int fee) {
  char b[24]; cv_panel(x, y, w, 36, col); txt(x + 6, y + 4, tag, col); txt(x + 6, y + 14, item_name(b, i), C_W);
  txt(x + 6, y + 24, i->flags & IF_BROKEN ? "BROKEN" : cond_name[i->cond], i->flags & IF_BROKEN ? C_R : i->cond > 2 ? C_GR : C_G);
  fmt(b, fee ? "Fee: $%d" : "$%d", fee ? fee : item_value(i)); txtr(x + w - 6, y + 24, b, C_Y);
}
static void speech(Visitor *v, const char *s, int wait) {
  cv_panel(0, 116, 240, 44, C_M); int w = txtw(look_name[v->look]) + 10; cv_rect(6, 111, w, 12, C_M); cv_rect(6, 111, w, 1, C_M5); txt(11, 113, look_name[v->look], C_W);
  int L = strlen(s), i = 0;
  for (int t = 0;; t++) {
    if (i < L) { i += 1; txt_wrap(9, 126, wait ? 220 : 142, s, C_W, i); if (i % 5 == 0) sfx(SFX_TALK); if (key_hit & (K_A | K_B)) { i = L; txt_wrap(9, 126, wait ? 220 : 142, s, C_W, 999); } }
    else if (!wait) break; else { if (t % 32 < 16) txt(228, 149, I_DOWN, C_Y); else cv_rect(226, 148, 11, 9, C_BG); if (key_hit & (K_A | K_B)) break; }
    draw_scene(v, i < L, t); frame();
  }
}
static int slider(Visitor *v, int offer, int high, int val, int *out) {
  int p = offer, dirty = 1; char b[32];
  for (int t = 0;; t++) {
    if (dirty) {
      cv_rect(0, 111, 240, 5, 0); cv_panel(0, 116, 240, 44, C_Y); txt(9, 121, v->kind == V_TRADE ? (p < 0 ? "I'd add..." : "You'd add...") : high ? "My price..." : "I'd pay...", C_G);
      const char *s = p < 0 ? "-$" : "$"; txt2(76 - txtw(fmt(b, "%s%d", s, absi(p))), 134, b, C_W, C_Y); txt(12, 138, I_LEFT, C_M5); txt(136, 138, I_RIGHT, C_M5);
      txt(152, 122, v->kind == V_TRADE ? fmt(b, "Even: %s$%d", val < 0 ? "-" : "", absi(val)) : fmt(b, "%s: $%d", v->kind == V_REPAIR ? "Usual" : "Value", val), C_CY);
      txt(152, 134, I_LEFT I_RIGHT " $1  " I_UP I_DOWN " $10", C_P5); txt(152, 146, I_A " offer  " I_B " back", C_P5); dirty = 0;
    }
    int o = p; if (key_rep & K_RIGHT) p++; if (key_rep & K_LEFT) p--; if (key_rep & K_UP) p += 10; if (key_rep & K_DOWN) p -= 10;
    p = v->kind == V_TRADE ? clampi(p, -400, 400) : clampi(p, 1, 1500); if (o != p) { dirty = 1; sfx(SFX_MOVE); }
    draw_scene(v, 0, t); frame();
    if (key_hit & K_A) { *out = p; sfx(SFX_OK); return 1; } if (key_hit & K_B) { sfx(SFX_BACK); return 0; }
  }
}
int scene_haggle(Visitor *v) {
  char b[96], nm[24], nm2[24]; Item *mine = v->mine >= 0 ? &G.stock[v->mine] : NULL; const Item *shown = v->kind == V_BUY ? mine : &v->theirs;
  int bonus = G.upg[U_COUNTER] * 3 + G.rep / 12, high = v->kind != V_SELL, tourist = G.loc == 1 && v->kind == V_BUY ? 10 : 0;
  int ref, limit, offer, val, deal = 0, price = 0;
  if (v->kind == V_BUY) { val = item_value(mine); ref = val; limit = val * (rrange(94, 122) + bonus + tourist) / 100; offer = limit * rrange(70, 86) / 100; }
  else if (v->kind == V_SELL) { val = item_value(&v->theirs); ref = val; limit = val * clampi(rrange(46, 78) - bonus / 2, 30, 90) / 100; offer = limit * rrange(116, 142) / 100; }
  else if (v->kind == V_TRADE) { int a = item_value(mine), c = item_value(&v->theirs); val = a - c; ref = (a + c) / 2; limit = val + ref * (rrange(2, 22) + bonus) / 100; offer = limit - ref * rrange(14, 26) / 100; }
  else { Item f = v->theirs; f.flags &= ~IF_BROKEN; val = 14 + item_value(&f) * 32 / 100; ref = val; limit = val * (rrange(96, 128) + bonus + G.upg[U_BENCH] * 5) / 100; offer = limit * rrange(72, 88) / 100; }
  if (offer < 1 && v->kind != V_TRADE) offer = 1; 
  if (limit < 2 && v->kind != V_TRADE) limit = 2;
  if (v->look == 6 && v->kind != V_TRADE) offer = (offer + limit) / 2;          // Gramps plays fair
  int pat = clampi(v->patience + G.upg[U_COUNTER] / 2, 2, 6), pmax = pat;
  // ---- set the stage
  video_reset(); set_fade(32, 0); load_picture(counterv_tiles, COUNTERV_NTILES, counterv_map);
  for (int i = 0; i < NCOL; i++) pal[i + 1] = master_pal[G.loc * NCOL + i];
  portrait_load(v->look); device_load(0, shown); if (v->kind == V_TRADE) device_load(1, mine); cv_clear(); mood = v->mood ? FACE_ANGRY : FACE_NEUTRAL;
  static const char *const tag[4] = {"WANTS TO BUY", "WANTS TO SELL", "WANTS TO TRADE", "NEEDS A REPAIR"}; static const u8 tc[4] = {C_GR, C_Y, C_CY, C_O};
  if (v->kind == V_TRADE) { info(74, 2, 82, "THEIRS", &v->theirs, C_CY, 0); info(158, 2, 80, "YOURS", mine, C_M, 0); }
  else info(118, 2, 118, tag[v->kind], shown, tc[v->kind], v->kind == V_REPAIR ? val : 0);
  draw_heart_row(4, 100, pat, pmax);
  for (slide = 80; slide > 0; slide -= 1 + slide / 7) { set_fade(clampi(slide / 2 - 8, 0, 32), 0); draw_scene(v, 0, 0); frame(); }
  slide = 0; set_fade(0, 0);
  item_name(nm, &v->theirs); if (mine) item_name(nm2, mine); int r = rnd(3);
  if (v->kind == V_BUY) fmt(b, l_open[0][r], nm2, offer);
  else if (v->kind == V_SELL) { if (r == 2) fmt(b, l_open[1][2], nm, offer); else fmt(b, l_open[1][r], offer, nm); }
  else if (v->kind == V_TRADE) { fmt(b, l_open[2][r], nm, nm2); }
  else fmt(b, l_open[3][r], nm, offer);
  speech(v, b, v->kind == V_TRADE);
  if (v->kind == V_TRADE) speech(v, fmt(b, offer > 0 ? "I'll add $%d on top." : offer < 0 ? "But you'd owe me $%d." : "Straight swap!", absi(offer)), 0);
  int sel = 0, done = 0;
  while (!done) {
    static const char *const o[3] = {"ACCEPT", "HAGGLE", "NO THANKS"}; int dirty = 1;
    for (int t = 0;; t++) {
      if (dirty) { cv_rect(156, 119, 80, 38, C_BG); cv_rect(154, 119, 1, 38, C_P1); menu_list(158, 120, o, 3, sel, 78); dirty = 0; }
      if (key_hit & K_DOWN) { sel = (sel + 1) % 3; dirty = 1; sfx(SFX_MOVE); } if (key_hit & K_UP) { sel = (sel + 2) % 3; dirty = 1; sfx(SFX_MOVE); }
      int a = key_hit & K_A; if (key_hit & K_B && sel != 2) { sel = 2; dirty = 1; sfx(SFX_MOVE); }
      draw_scene(v, 0, t); frame(); if (a) break;
    }
    if (sel == 0) { price = offer; deal = 1; }
    else if (sel == 1) {
      if (slider(v, offer, high, val, &price)) {
        int ok = high ? price <= limit + ref / 40 : price >= limit - ref / 40;
        if (high ? price <= offer : price >= offer) ok = 1;
        if (ok) deal = 1;
        else {
          int gap = absi(price - limit) * 100 / (ref ? ref : 1), rude = gap > 40; pat -= rude ? 2 : 1; mood = rude ? FACE_ANGRY : FACE_NEUTRAL;
          offer += (limit - offer) * rrange(30, 55) / 100; if (rude) sfx(SFX_ERR);
          draw_heart_row(4, 100, pat, pmax);
          if (pat <= 0) { mood = FACE_ANGRY; speech(v, l_bye[rnd(3)], 1); add_rep(-2); done = 1; break; }
          if (pat == 1) speech(v, fmt(b, "Last chance: $%d. Take it or leave it.", offer), 0);
          else if (offer < 0) speech(v, fmt(b, "Hmm. You add $%d and we're good.", -offer), 0);
          else speech(v, fmt(b, rude ? l_mad[rnd(3)] : l_no[rnd(4)], offer), 0);
        }
      } else { speech(v, "So, what'll it be?", 0); }
    } else { mood = FACE_NEUTRAL; speech(v, v->kind == V_REPAIR ? "Oh. Okay then..." : "No problem. See you around!", 1); done = 1; }
    if (deal) {
      int pay = v->kind == V_SELL ? price : v->kind == V_TRADE && price < 0 ? -price : 0;
      if (pay > G.cash) { sfx(SFX_ERR); speech(v, "Uh, your register looks a bit empty...", 0); deal = 0; continue; }
      done = 1;
    }
  }
  if (deal) {
    int nice = high ? limit - price > ref / 10 : price - limit > ref / 10; add_rep(nice ? 1 : (int)rnd(2)); mood = FACE_HAPPY; sfx(SFX_CASH);
    if (v->kind == V_BUY) { G.cash += price; G.earned += price; G.t_sales += price; G.n_sold++; stock_remove(v->mine); }
    else if (v->kind == V_SELL) { G.cash -= price; G.t_buys += price; v->theirs.paid = price; stock_add(v->theirs); G.n_bought++; }
    else if (v->kind == V_TRADE) { G.cash += price; if (price > 0) { G.t_sales += price; G.earned += price; } else G.t_buys -= price; v->theirs.paid = mine->paid; *mine = v->theirs; G.seen |= 1 << v->theirs.type; G.n_traded++; }
    else { int j = job_free(); if (j >= 0) { Job *q = &G.jobs[j]; q->active = 1; q->type = v->theirs.type; q->look = v->look; q->days = 2; q->fee = price; } }
    G.t_served++; sparkle_burst(150, 70, 16);
    if (v->kind != V_REPAIR && price) { fmt(b, v->kind == V_SELL || price < 0 ? "-$%d" : "+$%d", absi(price)); cv_rect(118, 82, 118, 18, 0); txt2(178 - txtw(b), 82, b, C_W, v->kind == V_SELL || price < 0 ? C_R : C_GR); }
    speech(v, v->kind == V_REPAIR ? "Thanks! Call me when it's done." : l_yes[rnd(4)], 1);
  }
  fade_out(12); cv_clear(); return deal;
}
