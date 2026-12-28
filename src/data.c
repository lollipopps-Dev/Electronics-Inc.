#include "game.h"
#include <string.h>
EWRAM Save G; u8 slot;
__attribute__((section(".rodata.saveid"), used, aligned(4))) const char save_id[] = "SRAM_V113";   // tells emulators which save chip to use

const DevInfo dev_info[NTYPES] = {
  {"BRICK PAL", "1989", 40, "The grey classic. Survives anything."},
  {"POCKET PAL", "1996", 46, "Slimmer, redder, fits in your jeans."},
  {"COLORBIT", "1998", 58, "56 colors at once. Mind blown."},
  {"GEAR HAND", "1991", 62, "Eats six batteries for breakfast."},
  {"BOBCAT", "1990", 74, "Huge, ahead of its time, loved by few."},
  {"SWANLING", "1999", 82, "Elegant import. Plays either way up."},
  {"ADVENT", "2001", 68, "32 bits of purple perfection."},
  {"ADVENT FOLD", "2003", 90, "Clamshell with a front light. Fancy!"},
  {"DUOSCREEN", "2004", 98, "Two screens. Twice the dust."},
  {"NEO POUCH", "1999", 135, "Clicky stick. Collectors swoon."},
  {"NOMADIX", "1995", 190, "A whole console in your hands."},
  {"VIRTUA RED", "1995", 280, "Rare, red, and a headache."},
  {"PIXEL PET", "1997", 28, "Feed it or face the guilt."},
  {"MICRO PAL", "2005", 78, "Tiny. Lost behind every sofa."},
  {"GLIDE ONE", "2005", 112, "Wide, glossy, full of fingerprints."},
  {"TILT-A-TON", "2001", 124, "Tilt to play. Please don't throw."},
  {"TURBO DUKE", "1990", 158, "Real console cards on the bus!"},
  {"VECTRA MINI", "1983", 172, "Glowing lines on a tiny tube."},
  {"FAMI BOX", "1985", 150, "The one that saved the business."},
  {"MEGA FORGE", "1989", 165, "Black, loud, and very fast."},
  {"SUPER PRISM", "1991", 180, "Purple sliders, golden age."},
  {"PLAY ORBIT", "1995", 205, "Discs! Best played upside down."},
  {"DREAM SPIRAL", "1999", 255, "Gone too soon. Never forgotten."},
  {"LASER KING", "1991", 420, "Cost a month's pay when new."},
};
const char *const cond_name[5] = {"ROUGH", "WORN", "GOOD", "GREAT", "MINT"};
const LocInfo loc_info[NLOC] = {
  {"NEON DOWNTOWN", 60, 620, 3, "Crowds of buyers, all day long", "Impatient guests, high rent"},
  {"HARBOR WALK", 45, 720, 2, "Tourists pay 10% extra, love trades", "Few repair jobs, rainy days"},
  {"MAPLE HILL", 30, 800, 1, "Cheap rent, patient, many repairs", "Fewer visitors come by"},
  {"STARLIGHT MALL", 72, 660, 3, "Consoles everywhere, sell 12% higher", "The mall keeps 5% of every sale"},
  {"FROSTPINE", 34, 830, 1, "Repairs pay 20% more, rare finds", "Quiet, and parts cost 50% more"},
};
const Trait traits[6] = {
  {"Easygoing", 0, 1, 500}, {"Bargain hunter", -9, 0, 0}, {"Big spender", 10, 0, 0}, {"Collector", 4, 0, 200}, {"In a hurry", 5, -1, -700}, {"Fair dealer", 0, 0, 0},
};
const u8 look_trait[NLOOKS] = {TR_EASY, TR_EASY, TR_EASY, TR_EASY, TR_EASY, TR_BARGAIN, TR_FAIR, TR_SPENDER, TR_RUSH, TR_SPENDER, TR_COLLECT, TR_EASY,
  TR_FAIR, TR_BARGAIN, TR_RUSH, TR_SPENDER, TR_BARGAIN, TR_COLLECT, TR_EASY, TR_COLLECT, TR_RUSH, TR_EASY};
const Fault faults[NFAULT] = {
  {"Loose solder", "Cold solder joints!", P_BOARD}, {"Dirty contacts", "The contacts are filthy!", P_BOARD}, {"Loose ribbon", "The ribbon cable slipped!", P_SCREEN},
  {"Dead screen", "This panel is dead!", P_SCREEN}, {"Worn pads", "The button pads are worn!", P_BUTTONS}, {"Bad voltage", "The voltage is all over!", P_BOARD}, {"Cracked shell", "There's the crack!", P_SHELL},
  {"Loose battery", "The battery plugs fell off!", P_BOARD}, {"Software bugs", "There are bugs in the code!", P_BOARD},
};
const char *fault_name(int t, int f) { return is_console(t) && f == 3 ? "Dead drive" : is_console(t) && f == 7 ? "Loose plugs" : faults[f].name; }
const UpgInfo upg_info[NUPG] = {
  {"DISPLAY SHELF", {140, 420, 1100}, {"Wooden shelf", "Steel display", "Glass showcase", "Neon vault"}, "More room for stock"},
  {"WORKBENCH", {120, 380, 950}, {"Old desk", "Tidy bench", "Pro station", "Repair lab"}, "Easier repairs, better fees"},
  {"COUNTER", {130, 400, 1000}, {"Plank counter", "Retro counter", "Glass counter", "Neon counter"}, "Better offers from everyone"},
  {"SHOP SIGN", {110, 360, 900}, {"Painted plank", "Neon tube", "Double neon", "Marquee"}, "More customers every day"},
  {"ARCADE", {200, 550, 1200}, {"Storage boxes", "One cabinet", "Two cabinets", "Full row"}, "Coins while people wait"},
  {"LOUNGE", {100, 320, 800}, {"Bare floor", "Sofa & rug", "Cozy corner", "Claw machine"}, "Reputation grows daily"},
  {"DEMO TVS", {180, 520, 1250}, {"Empty wall", "One TV", "Twin TVs", "Demo wall"}, "Consoles sell for 6% more each"},
  {"JUKEBOX", {90, 300, 820}, {"Silence", "Boombox", "Jukebox", "Neon jukebox"}, "Guests wait much longer"},
  {"TOOLKIT", {100, 340, 880}, {"Butter knife", "Basic drivers", "Pro drivers", "Power driver"}, "15% cheaper parts, fast teardown"},
  {"WEBSITE", {160, 460, 1150}, {"Not online", "Web page", "Web shop", "Worldwide"}, "Mail orders pay you every night"},
};
const char *const look_name[NLOOKS] = {"MAX", "NOVA", "REMY", "SAGE", "RIO", "VEX", "GRAMPS", "ODETTE", "KENJI", "LUX", "BYTE", "FINN", "AMIRA", "DUKE", "ZADIE", "PIXIE", "SARGE", "MEI", "OTIS", "IVY", "COSMO", "NILS"};
const char *const rank_name[5] = {"GARAGE SELLER", "LOCAL SHOP", "TOWN FAVORITE", "RETRO LEGEND", "ELECTRONICS INC."};
const u16 rank_need[5] = {0, 1000, 4000, 11000, 28000};
const char *const event_text[NEVENT] = {
  "Clear skies over the shop today.",
  "RETRO FEST in town! Expect a crowd.",
  "Bad weather today. Fewer visitors.",
  "Collectors are about. Mint and gold sell high!",
  "SWAP MEET today! Everybody wants to trade.",
  "Power surge last night! Lots of broken gear.",
};
_Static_assert(ART_NTYPES == NTYPES && ART_NLOOKS == NLOOKS + NLOC, "art and tables disagree");

int item_value(const Item *i) {
  static const u8 cm[5] = {45, 70, 100, 125, 155};
  int v = dev(i->type)->value * trend_of(i->type) / 100 * cm[i->cond] / 100;
  if (i->flags & IF_BROKEN) v = v * 42 / 100;
  if (i->flags & IF_GOLD) v = v * 22 / 10;
  if (G.event == EV_COLLECT && (i->cond == 4 || i->flags & IF_GOLD)) v = v * 125 / 100;
  return v < 5 ? 5 : v;
}
int fixed_value(const Item *i) { Item f = *i; f.flags &= ~IF_BROKEN; return item_value(&f); }
int parts_cost(int t) { return (4 + dev(t)->value / 12) * (100 - 15 * G.upg[U_TOOLS]) / 100 * (G.loc == L_FROST ? 3 : 2) / 2; }
int fee_usual(int t) { return (14 + dev(t)->value * 32 / 100) * (G.loc == L_FROST ? 120 : 100) / 100; }
int sale_net(int p) { return G.loc == L_MALL && p > 0 ? p - (p * 5 + 50) / 100 : p; }
char *money(char *b, int v) { return fmt(b, "%s$%d", v < 0 ? "-" : "+", absi(v)); }
const char *item_name(char *b, const Item *i) { return fmt(b, "%s%s", i->flags & IF_GOLD ? "GOLD " : "", dev(i->type)->name); }
int stock_cap(void) { static const u8 c[4] = {6, 9, 13, MAX_STOCK}; return c[G.upg[U_SHELF]]; }
int rent_today(void) { return G.rent * (100 + 12 * ((G.day - G.lease_day) / 7)) / 100; }
int rep_stars(void) { return clampi(G.rep / 20, 0, 5); }
void add_rep(int d) { G.rep = clampi(G.rep + d, 0, 100); }
int stock_add(Item it) { if (G.nstock >= stock_cap()) return 0; G.seen |= 1u << it.type; book_add(&it); G.stock[G.nstock++] = it; return 1; }
void stock_remove(int i) { for (; i < G.nstock - 1; i++) G.stock[i] = G.stock[i + 1]; G.nstock--; }
int job_free(void) { for (int i = 0; i < MAX_JOBS; i++) if (!G.jobs[i].active) return i; return -1; }
// ---------------------------------------------------------------- your own brand
DevInfo own_info[NDES]; u8 own_pal[NDES][16];
const char *const qual_name[3] = {"BUDGET", "STANDARD", "PREMIUM"};
static const u16 kit_value[NKIT] = {KIT_VALUES}; static const u8 extra_value[NEXTRA] = {0, 14, 18, 22, 30, 40, 55};
const char *const extra_name[NEXTRA] = {"NONE", "STICKERS", "STEREO", "RUMBLE", "BACKLIGHT", "RADIO LINK", "GOLD TRIM"};
int des_value(const Design *d) { static const u8 q[3] = {80, 100, 140}; return (kit_value[d->body] + extra_value[d->extra]) * q[d->qual] / 100; }
void own_refresh(void) {                 // rebuild names, values and colours from the designs
  for (int i = 0; i < NDES; i++) {
    const Design *d = &G.des[i]; own_info[i] = (DevInfo){d->name, "NEW", des_value(d), "Made by you."};
    const u8 *sh = kit_shell + d->shell * 3, *pad = kit_pad + (d->shell == 2 ? 2 : 0); u8 col[8] = {sh[0], sh[1], sh[2], kit_btn[d->btn], kit_scr[d->scr * 2], kit_scr[d->scr * 2 + 1], pad[0], pad[1]};
    for (int k = 0; k < 16; k++) { int r = kit_role[d->body * 16 + k]; if (d->extra == NEXTRA - 1) { col[0] = kit_shell[4 * 3 + 1]; col[2] = kit_shell[5 * 3 + 1]; } own_pal[i][k] = r < 8 ? col[r] : pal_kit[d->body * 16 + k]; }
  }
}
const u8 *art_pal(const Item *i) { return i->type >= NTYPES ? own_pal[i->type - NTYPES] : (i->flags & IF_GOLD ? pal_devgold : pal_dev) + i->type * 16; }
int trend_of(int t) { return t < NTYPES ? G.trend[t] : G.des[t - NTYPES].trend; }
int des_count(void) { int n = 0; for (int i = 0; i < NDES; i++) n += G.des[i].used; return n; }
int des_in_use(int s) { for (int i = 0; i < G.nstock; i++) if (G.stock[i].type == NTYPES + s) return 1; for (int i = 0; i < MAX_JOBS; i++) if (G.jobs[i].active && G.jobs[i].type == NTYPES + s) return 1; return 0; }
int build_cost(int t) { static const u8 c[3] = {78, 96, 118}; return dev(t)->value * c[G.des[t - NTYPES].qual] / 100; }
int build_cap(void) { return 6; }        // machines per day
int maxed(void) { for (int i = 0; i < NUPG; i++) if (G.upg[i] < 3) return 0; return 1; }
int move_cost(int l) { return loc_info[l].rent * MOVE_DAYS; }
int shop_price(void) {                   // what a buyer pays: half the upgrades, most of the stock, and a good name
  int v = 400 + G.rep * 12 + G.earned / 20; for (int i = 0; i < NUPG; i++) for (int k = 0; k < G.upg[i]; k++) v += upg_info[i].cost[k] / 2;
  for (int i = 0; i < G.nstock; i++) v += item_value(&G.stock[i]) * 7 / 10; return v + G.maker * 3000;
}
static int weight(int i, int q) {
  static const u8 w[NTYPES] = {20, 16, 16, 13, 10, 9, 13, 10, 9, 5, 3, 1, 14, 10, 8, 6, 4, 3, 5, 5, 5, 4, 3, 1};
  int v = w[i] + ((i >= 7 && i < 12) || i > 13 ? q / (i < NHAND ? 1 : 2) : 0); return G.loc == L_MALL && is_console(i) ? v * 3 : v;
}
Item random_item(int q) {          // q shifts rarity and condition upward
  int tot = 0; Item it = {0}; int own = G.maker ? des_count() : 0;       // once you make your own, nobody brings anything else
  if (own) { int r = rnd(own); for (int i = 0; i < NDES; i++) if (G.des[i].used && r-- == 0) { it.type = NTYPES + i; break; } } else {
  for (int k = 0; k < NTALE; k++) if (G.story[k].state == 1 && favor_match(k) < 0 && rnd(100) < 9) {      // word gets around: what a regular is looking for turns up
      const Chapter *c = chapter(k); it.type = c->type; it.cond = clampi(c->cond - (int)rnd(2), 0, 4); if (c->gold) it.flags = IF_GOLD; it.fault = rnd(NFAULT); return it; }
  for (int i = 0; i < NTYPES; i++) tot += weight(i, q);
  int r = rnd(tot); for (int i = 0; i < NTYPES; i++) { r -= weight(i, q); if (r < 0) { it.type = i; break; } } }
  int c = rnd(100) + q * 4; it.cond = c < 22 ? 0 : c < 52 ? 1 : c < 80 ? 2 : c < 96 ? 3 : 4;
  if (rnd(100) < (G.event == EV_POWER ? 60 : 34)) { it.flags |= IF_BROKEN; if (it.cond > 2) it.cond = 2; }
  if (!own && rnd(100) < (G.loc == L_HARBOR || G.loc == L_FROST ? 6 : 3)) it.flags |= IF_GOLD;
  it.fault = rnd(NFAULT); return it;
}
static Item mk(int t, int c, int f, int p) { Item i = {t, c, f, rnd(NFAULT), p}; return i; }
void new_game(int cash) {             // trophies and what the manual already explained survive a new shop
  u32 ach = G.ach; u16 man = G.manual; u8 sold = G.sold_shops, bk[NTYPES], on = G.case_on; Item sh[NCASE]; memcpy(bk, G.book, sizeof bk); memcpy(sh, G.shown, sizeof sh); memset(&G, 0, sizeof G);
  if (sold) { memcpy(G.book, bk, sizeof bk); memcpy(G.shown, sh, sizeof sh); G.case_on = on; }      // your collection moves with you
  G.ach = ach; G.sold_shops = sold; G.manual = sold ? man : 0; G.lease_day = 1; G.cash = cash; own_refresh(); G.rep = 30; G.day = 0; G.music = 1; G.hot = G.cold = 255; G.rent = 50;
  for (int i = 0; i < NTYPES; i++) G.trend[i] = rrange(92, 108);
  stock_add(mk(2, 1, 0, 24)); stock_add(mk(6, 2, 0, 40)); stock_add(mk(12, 2, 0, 15)); stock_add(mk(3, 1, IF_BROKEN, 10));
}
void new_day(void) {
  G.day++; G.t_sales = G.t_buys = G.t_repair = G.t_arcade = G.t_upg = G.t_web = 0; G.t_served = G.t_lost = 0; G.ad = 0; G.lot_sold = 0;
  for (int i = 0; i < NTYPES; i++) { G.trend[i] += (100 - G.trend[i]) / 3 + rrange(-7, 7); G.trend[i] = clampi(G.trend[i], 60, 160); }
  G.hot = rnd(NTYPES); do G.cold = rnd(NTYPES); while (G.cold == G.hot);
  G.trend[G.hot] = rrange(135, 160); G.trend[G.cold] = rrange(62, 78);
  if (G.maker) {                          // new models are hyped, old ones slowly go out of fashion
    int n = des_count(); for (int i = 0; i < NDES; i++) if (G.des[i].used) { G.des[i].trend += (90 - G.des[i].trend) / 7 + rrange(-5, 5); G.des[i].trend = clampi(G.des[i].trend, 70, 150); }
    G.hot = G.cold = 255; if (n) { int r = rnd(n); for (int i = 0; i < NDES; i++) if (G.des[i].used && r-- == 0) { G.hot = NTYPES + i; G.des[i].trend = clampi(G.des[i].trend + 18, 70, 160); break; } }
  }
  G.event = G.day == 1 ? EV_NONE : G.loc == L_HARBOR && rnd(100) < 14 ? EV_RAIN : (int)rnd(100) < 50 ? EV_NONE : 1 + rnd(NEVENT - 1);
  if (!G.maker) for (int i = 0; i < NLOTS; i++) { G.lots[i] = random_item(G.rep / 20); Item *l = &G.lots[i]; l->paid = item_value(l) * (l->flags & IF_BROKEN ? rrange(60, 85) : rrange(66, 86)) / 100; }
  add_rep(G.upg[U_LOUNGE]); if (G.day >= G.goal_until) goals_roll(); if (G.staff && G.staff_days < 250) G.staff_days++;
}

// ---------------------------------------------------------------- battery save (SRAM is an 8-bit bus)
#define MAGIC 0x33314945u
#define MAGIC_012 0x32314945u            // v0.1.1 and v0.1.2: no regulars, goals, collection or staff
#define SLOT_SIZE 2048                   // the first slot sits where older versions kept their only save
_Static_assert(sizeof(Save) <= 1024 && offsetof(Save, bond) == 456, "save layout");
#define MAGIC_BETA 0x31314945u           // v0.1.0: the same save without the endgame fields
#define MAGIC_ALPHA 0x31304945u
static u32 checksum(const Save *s) { const u8 *p = (const u8 *)s; u32 h = 2166136261u; for (u32 i = 0; i < offsetof(Save, sum); i++) h = (h ^ p[i]) * 16777619u; return h; }
static EWRAM Save tmp;
static void sram_read(Save *s, int n) { u8 *p = (u8 *)s; for (u32 i = 0; i < sizeof *s; i++) p[i] = SRAM[n * SLOT_SIZE + i]; }
static int import_alpha(void) {         // saves from v0.0.1 keep working
  typedef struct { u8 type, look, days, active; u16 fee; } J0;
  typedef struct { u32 magic, rng; char owner[NAME_MAX + 1], shop[NAME_MAX + 1]; u8 look, loc, music; s32 cash, earned; s16 day, rep; u8 upg[6], nstock, ad, strikes, rank;
    Item stock[18]; J0 jobs[4]; Item lots[4]; u8 lot_sold, event, hot, cold; s16 trend[12]; u16 coins, n[4], seen; s32 t[5]; u8 served, lost; u32 sum; } S0;
  static EWRAM S0 o; u8 *p = (u8 *)&o; u32 h = 2166136261u; for (u32 i = 0; i < sizeof o; i++) p[i] = SRAM[i];
  for (u32 i = 0; i < offsetof(S0, sum); i++) h = (h ^ p[i]) * 16777619u;
  if (o.magic != MAGIC_ALPHA || h != o.sum) return 0;
  _Static_assert(offsetof(Save, ach) == 324, "older saves would not line up");
  memset(&tmp, 0, sizeof tmp); tmp.rng = o.rng; memcpy(tmp.owner, o.owner, sizeof o.owner); memcpy(tmp.shop, o.shop, sizeof o.shop);
  tmp.look = o.look; tmp.loc = o.loc; tmp.music = o.music; tmp.cash = o.cash; tmp.earned = o.earned; tmp.day = o.day; tmp.rep = o.rep; memcpy(tmp.upg, o.upg, 6);
  tmp.nstock = o.nstock; tmp.ad = o.ad; tmp.strikes = o.strikes; tmp.rank = o.rank; memcpy(tmp.stock, o.stock, sizeof o.stock); memcpy(tmp.lots, o.lots, sizeof o.lots);
  for (int i = 0; i < 18; i++) tmp.stock[i].fault = i % NFAULT;
  for (int i = 0; i < 4; i++) { J0 *j = &o.jobs[i]; tmp.jobs[i] = (Job){j->type, j->look, j->days, j->active, i, j->fee}; tmp.lots[i].fault = i + 2; }
  tmp.lot_sold = o.lot_sold; tmp.event = o.event; tmp.hot = o.hot; tmp.cold = o.cold; for (int i = 0; i < NTYPES; i++) tmp.trend[i] = i < 12 ? o.trend[i] : 100;
  tmp.coins = o.coins; tmp.n_sold = o.n[0]; tmp.n_bought = o.n[1]; tmp.n_traded = o.n[2]; tmp.n_fixed = o.n[3]; tmp.seen = o.seen; tmp.rent = loc_info[o.loc].rent;
  tmp.t_sales = o.t[0]; tmp.t_buys = o.t[1]; tmp.t_repair = o.t[2]; tmp.t_arcade = o.t[3]; tmp.t_upg = o.t[4]; tmp.t_served = o.served; tmp.t_lost = o.lost; tmp.lease_day = 1; return 1;
}
static int import_old(u32 magic, int end) {      // same layout, fewer fields: check it, clear what is new
  u32 h = 2166136261u, s = 0; for (int i = 0; i < end; i++) h = (h ^ SRAM[i]) * 16777619u; for (int i = 0; i < 4; i++) s |= (u32)SRAM[end + i] << i * 8;
  if (tmp.magic != magic || h != s) return 0;
  memset((u8 *)&tmp + end, 0, sizeof tmp - end); if (magic == MAGIC_BETA) tmp.lease_day = 1; return 1;
}
#define TROPHY_AT 1024
void keep_trophies(void) { u32 v[2] = {0x50525445, G.ach}; for (int i = 0; i < 8; i++) SRAM[TROPHY_AT + i] = ((u8 *)v)[i]; }
u32 save_trophies(void) { u32 v[2]; for (int i = 0; i < 8; i++) ((u8 *)v)[i] = SRAM[TROPHY_AT + i]; return v[0] == 0x50525445 ? v[1] : 0; }
static int slot_read(int n) {
  sram_read(&tmp, n); if (tmp.magic == MAGIC && tmp.sum == checksum(&tmp)) return 1;
  if (n || !(import_old(MAGIC_012, 456) || import_old(MAGIC_BETA, 324) || import_alpha())) return 0;
  for (int i = 0; i < NTYPES; i++) tmp.book[i] = tmp.seen >> i & 1;       // the collection starts with what you have handled so far
  return 1;
}
const Save *slot_peek(int n) { return slot_read(n) ? &tmp : NULL; }
void slot_erase(int n) { for (int i = 0; i < 1000; i++) SRAM[n * SLOT_SIZE + i] = 0; }
int save_exists(void) { for (int i = 0; i < NSLOT; i++) if (slot_read(i)) return i + 1; return 0; }
int load_game(void) { if (!slot_read(slot)) return 0; G = tmp; G.ach |= save_trophies(); own_refresh(); for (int i = 0; i < G.nstock; i++) book_add(&G.stock[i]); return 1; }
void save_game(void) { G.magic = MAGIC; G.rng = rnd_state(); G.sum = checksum(&G); const u8 *p = (const u8 *)&G; for (u32 i = 0; i < sizeof G; i++) SRAM[slot * SLOT_SIZE + i] = p[i]; }
