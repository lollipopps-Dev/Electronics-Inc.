// Close-up at the counter: talk, haggle, shake hands (or don't)
#include "game.h"
#include <string.h>
static const char *const l_open[4][5] = {
  {"I've wanted a %s for ages. Would you take $%d?", "Is that %s for sale? I've got $%d on me.", "Ooh, a %s! How about $%d?", "My kid broke my old %s. $%d for yours?", "A %s! I had one on every road trip. $%d?"},
  {"Clearing out my closet. This %s for $%d?", "Moving house. The %s goes for $%d.", "Found this %s. I'd want $%d for it.", "Grandma's attic had a %s! $%d?", "I never play my %s any more. $%d and it's yours."},
  {"Swap you my %s for your %s?", "My %s, your %s. What do you say?", "Trade? My %s for that %s.", "I'd give up my %s for that %s.", "One %s for one %s. Deal?"},
  {"My %s just died. Could you fix it for $%d?", "This %s won't turn on. Is $%d enough?", "Please save my %s! I can pay $%d.", "I sat on my %s. Don't laugh. $%d?", "My brother \"fixed\" this %s. $%d to undo it?"},
};
static const char *const l_own[4][5] = {                // the same, once the shop makes its own machines
  {"Is that the new %s? I've got $%d!", "Everyone's talking about the %s. $%d?", "You made the %s here? Wow! $%d?", "I saved up for a %s. Is $%d okay?", "One %s, please! Will you take $%d?"},
  {"I love my %s, but rent is due. $%d?", "I got two %s for my birthday! $%d for one?", "Would you buy back this %s for $%d?", "Moving house. My %s goes for $%d.", "Selling my %s for your next one! $%d?"},
  {"Swap you my %s for your %s?", "My %s, your %s. What do you say?", "Trade? My %s for that %s.", "I'd give up my %s for that %s.", "One %s for one %s. Deal?"},
  {"My %s just died. Could you fix it for $%d?", "You built this %s, so you can fix it! $%d?", "Please save my %s! I can pay $%d.", "I sat on my %s. Don't laugh. $%d?", "I wore out my %s already. $%d to fix it?"},
};
static const char *const l_yes[6] = {"Deal! You're the best.", "Sold! Pleasure doing business.", "Okay, that's fair.", "Yes! I'll tell my friends.", "Shake on it!", "You drive a fair bargain."};
static const char *const l_no[5] = {"Hmm, no. How about $%d?", "Too steep for me. $%d?", "Meet me closer to $%d?", "I was thinking $%d.", "Let's say $%d."};
static const char *const l_no_sell[5] = {"I can't go that low. $%d?", "It's worth more to me. $%d?", "Meet me closer to $%d?", "I was hoping for $%d.", "Let's say $%d."};
static const char *const l_mad[3] = {"Are you joking? $%d, tops.", "Ouch! No way. $%d.", "Be serious! $%d."};
static const char *const l_bye[4] = {"Forget it. I'm leaving.", "I'll try somewhere else.", "What a waste of time.", "And I walked all this way!"};
static int mood, slide, lo, hi, tip, cap;                  // lo..hi: where their limit can be, judging by what they said so far
static const Item *mine;
static void draw_scene(Visitor *v, int talking, int t) {
  int bob = isin(t * 2) / 90, sx = slide > 0 ? slide : 0;
  sparkle_step(0);
  if (v->kind == V_TRADE) { obj(68 - sx, 0 + bob, S64, T_DEVA, OP_DEVA, 1, 0); obj(68, 52 - bob + sx, S64, T_DEVB, OP_DEVB, 1, 0); if (!slide) obj(93, 52 + bob, S16, T_FX + FX_B_TRADE, OP_UI, 1, 0); }
  else obj(68 + (v->kind == V_BUY ? sx : -sx), 34 + bob, S64, T_DEVA, OP_DEVA, 1, 0);
  portrait_draw(3 - slide, 5 + (talking && t % 10 < 5 ? 1 : 0), talking && t % 12 < 6 ? FACE_TALK : mood, 1);
}
static int purse(void) { return G.cash > 0 ? G.cash : 0; }
// What happens to the register the moment you shake hands, and what the deal is worth to you in the end.
static int now(Visitor *v, int p) { return v->kind == V_REPAIR ? 0 : v->kind == V_SELL ? -p : sale_net(p); }
static int gain(Visitor *v, int p) {
  if (v->kind == V_BUY) return sale_net(p) - mine->paid;
  if (v->kind == V_SELL) return fixed_value(&v->theirs) - p - (v->theirs.flags & IF_BROKEN ? parts_cost(v->theirs.type) : 0);
  if (v->kind == V_TRADE) return item_value(&v->theirs) - item_value(mine) + sale_net(p);
  return p;
}
static int chance(Visitor *v, int p) { int w = hi - lo + 1; return clampi((v->kind == V_SELL ? p - lo + 1 : hi - p + 1) * 100 / w, 0, 100); }
static void set_tip(Visitor *v, int offer) {
  if (lo > hi) lo = hi = (lo + hi) / 2;
  tip = v->kind == V_SELL ? hi - (hi - lo) / 4 : lo + (hi - lo) / 4;
  tip = v->kind == V_SELL ? clampi(tip, cap, 9999) : clampi(tip, -9999, cap);      // the suggestion is always a price they accept
  if (v->kind == V_SELL && tip > purse()) tip = clampi(purse(), 1, 9999);
  if (v->kind == V_SELL ? tip >= offer : tip <= offer) tip = offer;
}
#define CX 136
#define CR 236
static void row(int y, const char *n, int v, int col, int sign) { char b[16]; txt(CX + 7, y, n, C_G); txtr(CR - 6, y, sign ? money(b, v) : fmt(b, "$%d", v), col); }
static void item_rows(int y, const char *pre, const Item *i) {
  char b[24], c[32]; item_name(b, i); if (pre && txtw(b) < 66) fmt(c, "%s%s", pre, b); else fmt(c, "%s", b);
  txt(CX + 7, y, c, C_W); if (pre && !*pre) return;
  txt(CX + 7, y + 10, i->flags & IF_BROKEN ? "BROKEN" : cond_name[i->cond], i->flags & IF_BROKEN ? C_R : i->cond > 2 ? C_GR : C_G);
}
// The deal in plain numbers: what it's worth, what it costs, what you make.  live = price being typed in
static void card(Visitor *v, int p, int live, int done) {
  static const char *const tag[4] = {"THEY WANT TO BUY", "THEY'RE SELLING", "TRADE OFFER", "REPAIR JOB"}; static const u8 tc[4] = {C_GR, C_Y, C_CY, C_O};
  char b[40]; int g = gain(v, p), k = v->kind, broke = v->theirs.flags & IF_BROKEN;
  cv_panel(CX, 1, CR - CX + 2, 109, done ? C_GR : tc[k]); cv_rect(CX + 2, 3, CR - CX - 2, 12, done ? C_GR : C_P1); txtc((CX + CR) / 2 + 1, 5, done ? "DEAL!" : tag[k], done ? C_K : tc[k]);
  if (k == V_TRADE) {
    item_rows(18, "Get ", &v->theirs); txtr(CR - 6, 28, fmt(b, "$%d", item_value(&v->theirs)), C_Y);
    item_rows(39, "Give ", mine); txtr(CR - 6, 49, fmt(b, "$%d", item_value(mine)), C_Y);
    row(60, p < 0 ? "You pay" : "They add", absi(p), p < 0 ? C_R : C_GR, 0);
  } else {
    item_rows(18, k == V_REPAIR ? "" : NULL, k == V_BUY ? mine : &v->theirs);
    if (k == V_BUY) { row(39, "Worth", item_value(mine), C_Y, 0); row(49, "You paid", mine->paid, C_G, 0); row(60, live ? "You ask" : "They pay", p, C_W, 0); }
    else if (k == V_SELL) { row(39, broke ? "Once fixed" : "Worth", fixed_value(&v->theirs), C_Y, 0); if (broke) row(49, "Parts", parts_cost(v->theirs.type), C_G, 0); row(broke ? 60 : 50, live ? "You offer" : "They want", p, C_W, 0); }
    else { txt(CX + 7, 28, fault_name(v->theirs.type, v->theirs.fault), C_O); row(39, "Usual fee", fee_usual(v->theirs.type), C_Y, 0); row(49, "Parts", 0, C_G, 0); row(60, live ? "You ask" : "They pay", p, C_W, 0); }
  }
  // the register now, then what you gain: green = in your hand, yellow = still to be earned
  int d = now(v, p), left = G.cash + d, later = g >= 0 && (k == V_SELL || k == V_REPAIR || k == V_TRADE); char c1[16], c2[16];
  fmt(c1, G.cash < 0 ? "-$%d" : "$%d", absi(G.cash)); fmt(c2, left < 0 ? "-$%d" : "$%d", absi(left));
  cv_rect(CX + 7, 69, CR - CX - 12, 1, C_P3); txt(CX + 7, 72, I_COIN, C_Y); txtr(CR - 6, 72, d ? c2 : c1, left < 0 ? C_R : d > 0 ? C_GR : C_W); if (d) { int x = CR - 9 - txtw(c2) - txtw(I_RIGHT); txt(x, 72, I_RIGHT, C_P5); txtr(x - 2, 72, c1, C_G); }
  txt(CX + 7, 81, k == V_REPAIR ? "WHEN" : k == V_SELL ? "IF" : k == V_TRADE ? "IN" : "YOU", C_P5); txt(CX + 7, 89, k == V_REPAIR || (k == V_SELL && broke) ? "FIXED" : k == V_SELL ? "SOLD" : k == V_TRADE ? "VALUE" : g < 0 ? "LOSE" : "MAKE", C_P5);
  money(b, g); int gc = g < 0 ? C_R : later ? C_Y : C_GR; if (txtw(b) * 2 < 62) txt2(CR - 6 - txtw(b) * 2, 82, b, C_W, gc); else txtr(CR - 6, 86, b, gc);
  if (done) return;
  if (live) { int c = chance(v, p); int q = c >= 70 ? C_GR : c >= 35 ? C_Y : C_R; cv_rect(CX + 3, 97, CR - CX - 4, 11, C_P1); txt(CX + 7, 99, c >= 70 ? "Likely" : c >= 35 ? "Maybe" : c > 0 ? "Risky" : "Too much", q); for (int i = 0; i < 5; i++) cv_rect(CX + 56 + i * 8, 100, 6, 5, i * 20 < c ? q : C_K); }
  else if (left < 0 && d < 0) { cv_rect(CX + 3, 97, CR - CX - 4, 11, C_P1); txt(CX + 7, 99, fmt(b, "You're $%d short", -d - purse()), C_R); }
  else { cv_rect(CX + 3, 97, CR - CX - 4, 11, C_P1); txt(CX + 7, 99, tip == p ? "Take the deal!" : k == V_TRADE && tip < 0 ? fmt(b, I_STAR " Pay only $%d", -tip) : fmt(b, k == V_SELL ? I_STAR " Offer $%d?" : I_STAR " Ask for $%d?", tip), C_CY); }
}
static void speech(Visitor *v, const char *s, int wait) {
  static const char *const hs[5] = {"", I_HEART " ", I_HEART I_HEART " ", I_HEART I_HEART I_HEART " ", I_HEART I_HEART I_HEART I_HEART " "}; char nb[48]; const char *nm = fmt(nb, "%s %s- %s", look_name[v->look], hs[clampi(bond_level(v->look), 0, 4)], traits[look_trait[v->look]].tag);
  cv_rect(0, 111, 240, 5, 0); cv_panel(0, 116, 240, 44, C_M); int w = txtw(nm) + 10; cv_rect(6, 111, w, 12, C_M); cv_rect(6, 111, w, 1, C_M5); txt(11, 113, nm, C_W);
  int L = strlen(s), i = 0;
  for (int t = 0;; t++) {
    if (i < L) { i += 1; txt_wrap(9, 127, wait ? 220 : 142, s, C_W, i); if (i % 5 == 0) sfx(SFX_TALK); if (key_hit & (K_A | K_B)) { i = L; txt_wrap(9, 127, wait ? 220 : 142, s, C_W, 999); } }
    else if (!wait) break; else { if (t % 32 < 16) txt(228, 149, I_DOWN, C_Y); else cv_rect(226, 148, 11, 9, C_BG); if (key_hit & (K_A | K_B)) break; }
    draw_scene(v, i < L, t); frame();
  }
}
static int slider(Visitor *v, int offer, int *out) {
  int p = v->kind == V_SELL ? tip : clampi(tip, -purse(), 9000), dirty = 1; char b[40];
  for (int t = 0;; t++) {
    if (dirty) {
      card(v, p, 1, 0); cv_rect(0, 111, 240, 5, 0); cv_panel(0, 116, 240, 44, C_Y);
      txt(10, 122, v->kind == V_TRADE ? (p < 0 ? "I'll pay you..." : "You add...") : v->kind == V_SELL ? "I'll give you..." : "My price...", C_G);
      fmt(b, "$%d", absi(p)); int w = txtw(b) * 2; txt2(64 - w / 2, 136, b, C_W, C_Y); txt(54 - w / 2, 140, I_LEFT, C_M5); txt(70 + w / 2, 140, I_RIGHT, C_M5);
      txt(134, 122, fmt(b, offer < 0 || v->kind == V_SELL ? "They want $%d" : "They offer $%d", absi(offer)), C_G);
      txt(134, 134, I_LEFT I_RIGHT " $1    " I_UP I_DOWN " $10", C_P5); txt(134, 146, I_A " say it   " I_B " back", C_P5); dirty = 0;
    }
    int o = p; if (key_rep & K_RIGHT) p++; if (key_rep & K_LEFT) p--; if (key_rep & K_UP) p += 10; if (key_rep & K_DOWN) p -= 10;
    p = v->kind == V_SELL ? clampi(p, 1, clampi(purse(), 1, offer)) : clampi(p, clampi(offer, -purse(), 9000), 9000);      // never worse than what is on the table
    if (o != p) { dirty = 1; sfx(SFX_MOVE); }
    draw_scene(v, 0, t); frame();
    if (key_hit & K_A) { *out = p; sfx(SFX_OK); return 1; } if (key_hit & K_B) { sfx(SFX_BACK); return 0; }
  }
}
static void stage(Visitor *v, const Item *shown, const Item *my) {
  video_reset(); set_fade(32, 0); load_picture(counterv_tiles, COUNTERV_NTILES, counterv_map);
  for (int i = 0; i < NCOL; i++) pal[i + 1] = master_pal[G.loc * NCOL + i];
  portrait_load(v->look); device_load(0, shown); if (v->kind == V_TRADE) device_load(1, my); cv_clear(); mood = v->mood ? FACE_ANGRY : FACE_NEUTRAL;
}
static void slide_in(Visitor *v) { for (slide = 80; slide > 0; slide -= 1 + slide / 7) { set_fade(clampi(slide / 2 - 8, 0, 32), 0); draw_scene(v, 0, 0); frame(); } slide = 0; set_fade(0, 0); }
u8 hag_ready;
static int choose(Visitor *v, const char *const *o, int n) {
  int sel = 0, dirty = 1;
  for (int t = 0;; t++) {
    if (dirty) { cv_rect(156, 119, 80, 38, C_BG); cv_rect(154, 119, 1, 38, C_P1); menu_list(158, 120, o, n, sel, 78); dirty = 0; }
    if (key_hit & K_DOWN) { sel = (sel + 1) % n; dirty = 1; sfx(SFX_MOVE); } if (key_hit & K_UP) { sel = (sel + n - 1) % n; dirty = 1; sfx(SFX_MOVE); }
    int a = key_hit & K_A; if (key_hit & K_B && sel != n - 1) { sel = n - 1; dirty = 1; sfx(SFX_MOVE); }
    hag_ready = 1; draw_scene(v, 0, t); frame(); if (a) { hag_ready = 0; return sel; }
  }
}
// The books: everything that changes when a deal is struck, by you or by your employee.
void deal_close(Visitor *v, int price) {
  Item *my = v->mine >= 0 ? &G.stock[v->mine] : NULL; int net = v->kind == V_REPAIR ? price : sale_net(price); remember(v->look, v->kind, v->kind == V_BUY ? my->type : v->theirs.type);
  if (v->kind == V_BUY) { goal_add(G_SELL, 1); if (is_console(my->type)) goal_add(G_CONSOLE, 1); goal_add(G_EARN, net); if (my->type >= NTYPES) G.own_sold++; G.cash += net; G.earned += net; G.t_sales += net; G.n_sold++; stock_remove(v->mine); }
  else if (v->kind == V_SELL) { G.cash -= price; G.t_buys += price; v->theirs.paid = price; stock_add(v->theirs); G.n_bought++; }
  else if (v->kind == V_TRADE) { goal_add(G_TRADE, 1); G.cash += net; if (price > 0) { G.t_sales += net; G.earned += net; } else G.t_buys -= price; v->theirs.paid = clampi(my->paid - price, 0, 9999); *my = v->theirs; G.seen |= 1u << v->theirs.type; book_add(my); G.n_traded++; }
  else { int j = job_free(); if (j >= 0) { Job *q = &G.jobs[j]; q->active = 1; q->type = v->theirs.type; q->look = v->look; q->days = 2; q->fee = price; q->fault = v->theirs.fault; } }
  G.t_served++; goal_add(G_SERVE, 1);
}
int scene_haggle(Visitor *v) {
  char b[96], nm[24], nm2[24]; Item *my = v->mine >= 0 ? &G.stock[v->mine] : NULL; mine = my; const Item *shown = v->kind == V_BUY ? my : &v->theirs;
  const Trait *tr = &traits[look_trait[v->look]]; int bonus = G.upg[U_COUNTER] * 3 + G.rep / 12 + tr->pct + case_bonus() + (bond_level(v->look) < 0 ? -8 : bond_level(v->look) * 2), high = v->kind != V_SELL, ref, limit, offer, deal = 0, price = 0;
  if (look_trait[v->look] == TR_COLLECT && (shown->cond == 4 || shown->flags & IF_GOLD || is_console(shown->type))) bonus += 8;
  int fair = look_trait[v->look] == TR_FAIR;              // fair dealers open close to their limit
  if (v->kind == V_BUY) {
    int k = bonus + (G.loc == L_HARBOR ? 10 : 0) + (is_console(my->type) ? 6 * G.upg[U_TV] + (G.loc == L_MALL ? 12 : 0) : 0), o1 = fair ? 86 : 72, o2 = fair ? 92 : 86;
    ref = item_value(my); limit = ref * (rrange(94, 122) + k) / 100; offer = limit * rrange(o1, o2) / 100; lo = clampi(offer * 100 / o2, ref * (94 + k) / 100, 9999); hi = clampi((offer + 1) * 100 / o1, 0, ref * (122 + k) / 100);
  } else if (v->kind == V_SELL) {
    int k = bonus / 2, o1 = fair ? 108 : 116, o2 = fair ? 116 : 140;
    ref = item_value(&v->theirs); limit = ref * clampi(rrange(46, 78) - k, 30, 90) / 100; offer = limit * rrange(o1, o2) / 100; lo = clampi(offer * 100 / o2, ref * clampi(46 - k, 30, 90) / 100, 9999); hi = clampi((offer + 1) * 100 / o1, 0, ref * clampi(78 - k, 30, 90) / 100);
  } else if (v->kind == V_TRADE) {
    int a = item_value(my), c = item_value(&v->theirs), val = a - c; ref = (a + c) / 2; int d = fair ? 8 : rrange(14, 26);
    limit = val + ref * (rrange(4, 22) + bonus) / 100; offer = limit - ref * d / 100; lo = clampi(offer + ref * (fair ? 8 : 14) / 100, val + ref * (4 + bonus) / 100, 9999); hi = clampi(offer + ref * (fair ? 8 : 26) / 100 + 1, -9999, val + ref * (22 + bonus) / 100);
  } else {
    int k = bonus + G.upg[U_BENCH] * 5, o1 = fair ? 88 : 74, o2 = fair ? 94 : 88; ref = fee_usual(v->theirs.type);
    limit = ref * (rrange(96, 128) + k) / 100; offer = limit * rrange(o1, o2) / 100; lo = clampi(offer * 100 / o2, ref * (96 + k) / 100, 9999); hi = clampi((offer + 1) * 100 / o1, 0, ref * (128 + k) / 100);
  }
  if (v->kind != V_TRADE) { if (offer < 1) offer = 1; if (limit < 2) limit = 2; }
  if (v->kind == V_SELL && limit > purse() && ref * 6 / 10 <= purse()) { limit = clampi(purse(), 1, 9999); lo = clampi(lo, 1, limit); hi = clampi(hi, limit, 9999); }      // they can see what is in the register
  cap = limit; int pat = clampi(v->patience + tr->heart + G.upg[U_COUNTER] / 2 + (bond_level(v->look) >= 3) - (bond_level(v->look) < 0), 2, 6), pmax = pat; set_tip(v, offer);
  stage(v, shown, my); card(v, offer, 0, 0); draw_heart_row(5, 101, pat, pmax); slide_in(v); int first = offer;
  if (rnd(100) < 65) { const char *hi = memory_line(b, v->look, 1); if (hi) { if (bond_level(v->look) > 0) mood = FACE_HAPPY; speech(v, hi, 1); mood = v->mood ? FACE_ANGRY : FACE_NEUTRAL; } }
  item_name(nm, &v->theirs); if (my) item_name(nm2, my); int r = rnd(5); const char *const (*lo_)[5] = shown->type >= NTYPES ? l_own : l_open;
  if (v->kind == V_TRADE) speech(v, fmt(b, lo_[2][r], nm, nm2), 1); else speech(v, fmt(b, lo_[v->kind][r], v->kind == V_BUY ? nm2 : nm, offer), 0);
  if (v->kind == V_TRADE) speech(v, fmt(b, offer > 0 ? "I'll add $%d on top." : offer < 0 ? "But you'd owe me $%d." : "Straight swap!", absi(offer)), 0);
  int sel = 0, done = 0;
  while (!done) {
    int need = -now(v, offer) - purse(); const char *const o[3] = {v->kind != V_REPAIR && need > 0 && now(v, offer) < 0 ? "PAY LESS?" : "ACCEPT", "HAGGLE", "NO THANKS"}; card(v, offer, 0, 0);
    sel = choose(v, o, 3);
    if (sel == 0) { price = offer; deal = 1; }
    else if (sel == 1) {
      if (slider(v, offer, &price)) {
        int ok = high ? price <= limit + ref / 40 : price >= limit - ref / 40;
        if (high ? price <= offer : price >= offer) ok = 1;
        if (ok) deal = 1;
        else {
          int gap = absi(price - limit) * 100 / (ref ? ref : 1), rude = gap > 40; pat -= rude ? 2 : 1; mood = rude ? FACE_ANGRY : FACE_NEUTRAL;
          offer += (limit - offer) * rrange(30, 55) / 100; if (rude) sfx(SFX_ERR);
          if (high) { hi = clampi(hi, -9999, price - 1); lo = clampi(lo, offer, 9999); } else { lo = clampi(lo, price + 1, 9999); hi = clampi(hi, -9999, offer); }
          set_tip(v, offer); card(v, offer, 0, 0); draw_heart_row(5, 101, pat, pmax);
          if (pat <= 0) { mood = FACE_ANGRY; speech(v, l_bye[rnd(4)], 1); add_rep(-2); add_bond(v->look, -3); done = 1; break; }
          if (offer < 0) speech(v, fmt(b, pat == 1 ? "Last chance: you add $%d." : "Hmm. You add $%d and we're good.", -offer), 0);
          else if (pat == 1) speech(v, fmt(b, "Last chance: $%d. Take it or leave it.", offer), 0);
          else speech(v, fmt(b, rude ? l_mad[high ? rnd(3) : 1 + rnd(2)] : (high ? l_no : l_no_sell)[rnd(5)], offer), 0);
        }
      } else { card(v, offer, 0, 0); speech(v, "So, what'll it be?", 0); }
    } else { mood = FACE_NEUTRAL; speech(v, v->kind == V_REPAIR ? "Oh. Okay then..." : "No problem. See you around!", 1); done = 1; }
    if (deal) {
      int pay = v->kind == V_SELL ? price : v->kind == V_TRADE && price < 0 ? -price : 0;
      if (pay > purse()) {                              // you can't cover it: that costs a heart, and they settle for the register if it's close enough
        int all = v->kind == V_SELL ? purse() : -purse(), okay = purse() > 0 && (v->kind == V_SELL ? all >= limit - ref / 40 : all <= limit + ref / 40);
        deal = 0; pat--; mood = okay ? FACE_NEUTRAL : FACE_ANGRY; sfx(SFX_ERR); if (okay) { offer = all; if (v->kind == V_SELL) hi = clampi(hi, -9999, all); else lo = clampi(lo, all, 9999); }
        set_tip(v, offer); card(v, offer, 0, 0); draw_heart_row(5, 101, pat, pmax);
        if (pat <= 0) { mood = FACE_ANGRY; speech(v, "You can't pay for it? Then I'm leaving.", 1); done = 1; }
        else if (okay) speech(v, fmt(b, "All you have is $%d? Fine, I'll take it.", purse()), 0);
        else speech(v, fmt(b, "You only have $%d. That's not enough for me.", purse()), 0);
        continue;
      }
      done = 1;
    }
  }
  if (deal) {
    int nice = high ? limit - price > ref / 10 : price - limit > ref / 10; add_rep(nice ? 1 : (int)rnd(2)); mood = FACE_HAPPY; sfx(SFX_CASH);
    card(v, price, 0, 1); sparkle_burst(188, 88, 16);
    if (high ? price > first : price < first) goal_add(G_HAGGLE, 1);
    add_bond(v->look, nice ? 2 : 1); deal_close(v, price); speech(v, v->kind == V_REPAIR ? fmt(b, "Thanks! I'll pay the $%d when it's fixed.", price) : l_yes[rnd(6)], 1);
  }
  fade_out(12); cv_clear(); return deal;
}
// ---------------------------------------------------------------- a regular with a story
static void favor_card(int r, const Item *it, int price) {
  const Chapter *c = chapter(r); char b[40]; cv_panel(CX, 1, CR - CX + 2, 109, C_M5); cv_rect(CX + 2, 3, CR - CX - 2, 12, C_P1); txtc((CX + CR) / 2 + 1, 5, "A FAVOR", C_M5);
  for (int i = 0; i < 3; i++) txt(CX + 36 + i * 11, 19, i < G.story[r].step ? I_STAR : I_STAR0, i < G.story[r].step ? C_Y : C_P3);
  int own = G.maker && !c->fix; txt(CX + 7, 33, c->fix ? "Please fix" : "Looking for", C_G); txt(CX + 7, 44, c->gold && !own ? fmt(b, "GOLD %s", favor_name(r)) : own ? is_console(it->type) ? "Your console" : "Your handheld" : favor_name(r), C_W);
  txt(CX + 7, 55, c->fix ? fault_name(c->type, c->fault) : c->gold ? own ? "MINT" : "Any shape" : fmt(b, c->cond ? "%s or better" : "Any shape", cond_name[c->cond]), c->fix ? C_O : C_CY);
  cv_rect(CX + 7, 69, CR - CX - 12, 1, C_P3); txt(CX + 7, 74, price ? "They pay" : "Reward", C_G); if (price) { fmt(b, "$%d", price); txt2(CR - 6 - txtw(b) * 2, 84, b, C_W, C_Y); } else txt_wrap(CX + 7, 85, 90, c->fix ? "A good fee and a friend" : "40% over the usual price", C_Y, 999);
}
int scene_story(int look) {
  int r = tale_of(look); Story *st = &G.story[r]; const Chapter *c = chapter(r); char b[160]; Item want = favor_item(r); Visitor v = {V_SELL, look, 5, want, -1, 0}; int m = favor_match(r); const char *nm = favor_name(r); mine = NULL;
  if (m >= 0) want = G.stock[m];
  stage(&v, &want, NULL); int fee = c->fix ? fee_usual(c->type) * 13 / 10 + 10 : m >= 0 ? favor_price(&want) : 0; favor_card(r, &want, fee); mood = st->step ? FACE_HAPPY : FACE_NEUTRAL; slide_in(&v); if (!G.met[look - 4]) G.met[look - 4] = 1;
  if (st->state == 0) {
    static const char *const o[2] = {"COUNT ON ME", "NOT NOW"}; speech(&v, fmt(b, c->ask, nm), 1); speech(&v, "Will you help me out?", 0);
    if (choose(&v, o, 2)) { st->next = G.day + 2; speech(&v, "That's all right. Maybe another time.", 1); }
    else if (c->fix) { int j = job_free(); if (j < 0) { st->next = G.day + 1; speech(&v, "Your bench looks full. I'll come back tomorrow!", 1); } else { G.jobs[j] = (Job){c->type, look, 4, 2, c->fault, fee}; st->state = 2; mood = FACE_HAPPY; sfx(SFX_WIN); speech(&v, "Thank you! It's on your bench. Take good care of it.", 1); } }
    else { st->state = 1; st->next = G.day + 2; mood = FACE_HAPPY; sfx(SFX_WIN); speech(&v, "Thank you! I'll drop by again. It's in your notebook.", 1); }
  } else if (m >= 0) {
    static const char *const o[2] = {"HERE YOU GO", "NOT YET"}; mood = FACE_HAPPY; speech(&v, fmt(b, "Is that a %s? You found one! I'll give you $%d.", nm, fee), 0);
    if (choose(&v, o, 2)) { st->next = G.day + 1; speech(&v, "Oh! Okay. I'll wait.", 1); }
    else {
      int net = sale_net(fee); G.cash += net; G.earned += net; G.t_sales += net; G.n_sold++; goal_add(G_SELL, 1); if (is_console(want.type)) goal_add(G_CONSOLE, 1); goal_add(G_EARN, net); if (want.type >= NTYPES) G.own_sold++; remember(look, V_BUY, want.type); stock_remove(m);
      const char *t = c->thanks; int gift = story_finish(r); sfx(SFX_CASH); sparkle_burst(100, 60, 16); speech(&v, t, 1);
      if (gift) { sfx(SFX_WIN); sparkle_burst(60, 60, 16); sparkle_burst(180, 50, 16); cv_panel(CX, 1, CR - CX + 2, 109, C_Y); txtc((CX + CR) / 2, 30, "STORY COMPLETE", C_Y); fmt(b, "+$%d", gift); txt2((CX + CR) / 2 - txtw(b), 48, b, C_W, C_GR); txtc((CX + CR) / 2, 74, "A friend for life", C_M5); speech(&v, "I'll always come back here.", 1); }
    }
  } else { st->next = G.day + 2; speech(&v, fmt(b, "Any luck with the %s? No rush. I believe in you!", nm), 1); }
  G.t_served++; goal_add(G_SERVE, 1); fade_out(12); cv_clear(); return 1;
}
