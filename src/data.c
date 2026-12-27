#include "game.h"
#include <string.h>
EWRAM Save G;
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
  int v = dev_info[i->type].value * G.trend[i->type] / 100 * cm[i->cond] / 100;
  if (i->flags & IF_BROKEN) v = v * 42 / 100;
  if (i->flags & IF_GOLD) v = v * 22 / 10;
  if (G.event == EV_COLLECT && (i->cond == 4 || i->flags & IF_GOLD)) v = v * 125 / 100;
  return v < 5 ? 5 : v;
}
int fixed_value(const Item *i) { Item f = *i; f.flags &= ~IF_BROKEN; return item_value(&f); }
int parts_cost(int t) { return (4 + dev_info[t].value / 12) * (100 - 15 * G.upg[U_TOOLS]) / 100 * (G.loc == L_FROST ? 3 : 2) / 2; }
int fee_usual(int t) { return (14 + dev_info[t].value * 32 / 100) * (G.loc == L_FROST ? 120 : 100) / 100; }
int sale_net(int p) { return G.loc == L_MALL && p > 0 ? p - (p * 5 + 50) / 100 : p; }
char *money(char *b, int v) { return fmt(b, "%s$%d", v < 0 ? "-" : "+", absi(v)); }
const char *item_name(char *b, const Item *i) { return fmt(b, "%s%s", i->flags & IF_GOLD ? "GOLD " : "", dev_info[i->type].name); }
int stock_cap(void) { static const u8 c[4] = {6, 9, 13, MAX_STOCK}; return c[G.upg[U_SHELF]]; }
int rent_today(void) { return G.rent * (100 + 12 * ((G.day - 1) / 7)) / 100; }
int rep_stars(void) { return clampi(G.rep / 20, 0, 5); }
void add_rep(int d) { G.rep = clampi(G.rep + d, 0, 100); }
int stock_add(Item it) { if (G.nstock >= stock_cap()) return 0; G.seen |= 1u << it.type; G.stock[G.nstock++] = it; return 1; }
void stock_remove(int i) { for (; i < G.nstock - 1; i++) G.stock[i] = G.stock[i + 1]; G.nstock--; }
int job_free(void) { for (int i = 0; i < MAX_JOBS; i++) if (!G.jobs[i].active) return i; return -1; }
static int weight(int i, int q) {
  static const u8 w[NTYPES] = {20, 16, 16, 13, 10, 9, 13, 10, 9, 5, 3, 1, 14, 10, 8, 6, 4, 3, 5, 5, 5, 4, 3, 1};
  int v = w[i] + ((i >= 7 && i < 12) || i > 13 ? q / (i < NHAND ? 1 : 2) : 0); return G.loc == L_MALL && is_console(i) ? v * 3 : v;
}
Item random_item(int q) {          // q shifts rarity and condition upward
  int tot = 0; Item it = {0};
  for (int i = 0; i < NTYPES; i++) tot += weight(i, q);
  int r = rnd(tot); for (int i = 0; i < NTYPES; i++) { r -= weight(i, q); if (r < 0) { it.type = i; break; } }
  int c = rnd(100) + q * 4; it.cond = c < 22 ? 0 : c < 52 ? 1 : c < 80 ? 2 : c < 96 ? 3 : 4;
  if (rnd(100) < (G.event == EV_POWER ? 60 : 34)) { it.flags |= IF_BROKEN; if (it.cond > 2) it.cond = 2; }
  if (rnd(100) < (G.loc == L_HARBOR || G.loc == L_FROST ? 6 : 3)) it.flags |= IF_GOLD;
  it.fault = rnd(NFAULT); return it;
}
static Item mk(int t, int c, int f, int p) { Item i = {t, c, f, rnd(NFAULT), p}; return i; }
void new_game(void) {
  memset(&G, 0, sizeof G); G.cash = 300; G.rep = 30; G.day = 0; G.music = 1; G.hot = G.cold = 255; G.rent = 50;
  for (int i = 0; i < NTYPES; i++) G.trend[i] = rrange(92, 108);
  stock_add(mk(2, 1, 0, 24)); stock_add(mk(6, 2, 0, 40)); stock_add(mk(12, 2, 0, 15)); stock_add(mk(3, 1, IF_BROKEN, 10));
}
void new_day(void) {
  G.day++; G.t_sales = G.t_buys = G.t_repair = G.t_arcade = G.t_upg = G.t_web = 0; G.t_served = G.t_lost = 0; G.ad = 0; G.lot_sold = 0;
  for (int i = 0; i < NTYPES; i++) { G.trend[i] += (100 - G.trend[i]) / 3 + rrange(-7, 7); G.trend[i] = clampi(G.trend[i], 60, 160); }
  G.hot = rnd(NTYPES); do G.cold = rnd(NTYPES); while (G.cold == G.hot);
  G.trend[G.hot] = rrange(135, 160); G.trend[G.cold] = rrange(62, 78);
  G.event = G.day == 1 ? EV_NONE : G.loc == L_HARBOR && rnd(100) < 14 ? EV_RAIN : (int)rnd(100) < 50 ? EV_NONE : 1 + rnd(NEVENT - 1);
  for (int i = 0; i < NLOTS; i++) { G.lots[i] = random_item(G.rep / 20); Item *l = &G.lots[i]; l->paid = item_value(l) * (l->flags & IF_BROKEN ? rrange(60, 85) : rrange(66, 86)) / 100; }
  add_rep(G.upg[U_LOUNGE]);
}

// ---------------------------------------------------------------- battery save (SRAM is an 8-bit bus)
#define MAGIC 0x31314945u
#define MAGIC_ALPHA 0x31304945u
static u32 checksum(const Save *s) { const u8 *p = (const u8 *)s; u32 h = 2166136261u; for (u32 i = 0; i < offsetof(Save, sum); i++) h = (h ^ p[i]) * 16777619u; return h; }
static EWRAM Save tmp;
static void sram_read(Save *s) { u8 *p = (u8 *)s; for (u32 i = 0; i < sizeof *s; i++) p[i] = SRAM[i]; }
static int import_alpha(void) {         // saves from v0.0.1 keep working
  typedef struct { u8 type, look, days, active; u16 fee; } J0;
  typedef struct { u32 magic, rng; char owner[NAME_MAX + 1], shop[NAME_MAX + 1]; u8 look, loc, music; s32 cash, earned; s16 day, rep; u8 upg[6], nstock, ad, strikes, rank;
    Item stock[18]; J0 jobs[4]; Item lots[4]; u8 lot_sold, event, hot, cold; s16 trend[12]; u16 coins, n[4], seen; s32 t[5]; u8 served, lost; u32 sum; } S0;
  static EWRAM S0 o; u8 *p = (u8 *)&o; u32 h = 2166136261u; for (u32 i = 0; i < sizeof o; i++) p[i] = SRAM[i];
  for (u32 i = 0; i < offsetof(S0, sum); i++) h = (h ^ p[i]) * 16777619u;
  if (o.magic != MAGIC_ALPHA || h != o.sum) return 0;
  memset(&tmp, 0, sizeof tmp); tmp.rng = o.rng; memcpy(tmp.owner, o.owner, sizeof o.owner); memcpy(tmp.shop, o.shop, sizeof o.shop);
  tmp.look = o.look; tmp.loc = o.loc; tmp.music = o.music; tmp.cash = o.cash; tmp.earned = o.earned; tmp.day = o.day; tmp.rep = o.rep; memcpy(tmp.upg, o.upg, 6);
  tmp.nstock = o.nstock; tmp.ad = o.ad; tmp.strikes = o.strikes; tmp.rank = o.rank; memcpy(tmp.stock, o.stock, sizeof o.stock); memcpy(tmp.lots, o.lots, sizeof o.lots);
  for (int i = 0; i < 18; i++) tmp.stock[i].fault = i % NFAULT;
  for (int i = 0; i < 4; i++) { J0 *j = &o.jobs[i]; tmp.jobs[i] = (Job){j->type, j->look, j->days, j->active, i, j->fee}; tmp.lots[i].fault = i + 2; }
  tmp.lot_sold = o.lot_sold; tmp.event = o.event; tmp.hot = o.hot; tmp.cold = o.cold; for (int i = 0; i < NTYPES; i++) tmp.trend[i] = i < 12 ? o.trend[i] : 100;
  tmp.coins = o.coins; tmp.n_sold = o.n[0]; tmp.n_bought = o.n[1]; tmp.n_traded = o.n[2]; tmp.n_fixed = o.n[3]; tmp.seen = o.seen; tmp.rent = loc_info[o.loc].rent;
  tmp.t_sales = o.t[0]; tmp.t_buys = o.t[1]; tmp.t_repair = o.t[2]; tmp.t_arcade = o.t[3]; tmp.t_upg = o.t[4]; tmp.t_served = o.served; tmp.t_lost = o.lost; return 1;
}
int save_exists(void) { sram_read(&tmp); return (tmp.magic == MAGIC && tmp.sum == checksum(&tmp)) || import_alpha(); }
int load_game(void) { if (!save_exists()) return 0; G = tmp; return 1; }
void save_game(void) { G.magic = MAGIC; G.rng = rnd_state(); G.sum = checksum(&G); const u8 *p = (const u8 *)&G; for (u32 i = 0; i < sizeof G; i++) SRAM[i] = p[i]; }
