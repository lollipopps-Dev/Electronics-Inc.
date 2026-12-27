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
};
const char *const cond_name[5] = {"ROUGH", "WORN", "GOOD", "GREAT", "MINT"};
const LocInfo loc_info[3] = {
  {"NEON DOWNTOWN", "Lights never go out", 60, "Crowds of buyers all day long.", "Impatient, and the rent bites.", 620},
  {"HARBOR BOARDWALK", "Salt air and sunsets", 45, "Tourists pay extra for retro.", "Loves trades. Rare finds wash up.", 720},
  {"MAPLE HILL", "Everybody knows you", 30, "Cheap rent, patient neighbours.", "Lots of repairs, fewer visitors.", 800},
};
const UpgInfo upg_info[NUPG] = {
  {"DISPLAY SHELF", {140, 420, 1100}, {"Wooden shelf", "Steel display", "Glass showcase", "Neon vault"}, "More room for stock"},
  {"WORKBENCH", {120, 380, 950}, {"Old desk", "Tidy bench", "Pro station", "Repair lab"}, "Easier repairs, better fees"},
  {"COUNTER", {130, 400, 1000}, {"Plank counter", "Retro counter", "Glass counter", "Neon counter"}, "Patient guests, better offers"},
  {"SHOP SIGN", {110, 360, 900}, {"Painted plank", "Neon tube", "Double neon", "Marquee"}, "More customers every day"},
  {"ARCADE", {200, 550, 1200}, {"Storage boxes", "One cabinet", "Two cabinets", "Full row"}, "Coins while people wait"},
  {"LOUNGE", {100, 320, 800}, {"Bare floor", "Sofa & rug", "Cozy corner", "Claw machine"}, "Reputation grows daily"},
};
const char *const look_name[NLOOKS] = {"MAX", "NOVA", "REMY", "SAGE", "RIO", "VEX", "GRAMPS", "ODETTE", "KENJI", "LUX", "BYTE", "FINN"};
const char *const rank_name[5] = {"GARAGE SELLER", "LOCAL SHOP", "TOWN FAVORITE", "RETRO LEGEND", "ELECTRONICS INC."};
const u16 rank_need[5] = {0, 800, 3000, 8000, 20000};
const char *const event_text[NEVENT] = {
  "Clear skies over the shop today.",
  "RETRO FEST in town! Expect a crowd.",
  "Heavy rain today. Fewer visitors.",
  "Collectors are about. Mint and gold sell high!",
};

int item_value(const Item *i) {
  static const u8 cm[5] = {45, 70, 100, 125, 155};
  int v = dev_info[i->type].value * G.trend[i->type] / 100 * cm[i->cond] / 100;
  if (i->flags & IF_BROKEN) v = v * 42 / 100;
  if (i->flags & IF_GOLD) v = v * 22 / 10;
  if (G.event == EV_COLLECT && (i->cond == 4 || i->flags & IF_GOLD)) v = v * 125 / 100;
  return v < 5 ? 5 : v;
}
const char *item_name(char *b, const Item *i) { return fmt(b, "%s%s", i->flags & IF_GOLD ? "GOLD " : "", dev_info[i->type].name); }
int stock_cap(void) { static const u8 c[4] = {6, 9, 13, MAX_STOCK}; return c[G.upg[U_SHELF]]; }
int rent_today(void) { return loc_info[G.loc].rent * (100 + 12 * ((G.day - 1) / 7)) / 100; }
int rep_stars(void) { return clampi(G.rep / 20, 0, 5); }
void add_rep(int d) { G.rep = clampi(G.rep + d, 0, 100); }
int stock_add(Item it) { if (G.nstock >= stock_cap()) return 0; G.seen |= 1 << it.type; G.stock[G.nstock++] = it; return 1; }
void stock_remove(int i) { for (; i < G.nstock - 1; i++) G.stock[i] = G.stock[i + 1]; G.nstock--; }
int job_free(void) { for (int i = 0; i < MAX_JOBS; i++) if (!G.jobs[i].active) return i; return -1; }
Item random_item(int q) {          // q shifts rarity and condition upward
  static const u8 w[NTYPES] = {20, 16, 16, 13, 10, 9, 13, 10, 9, 5, 3, 1};
  int tot = 0; Item it = {0};
  for (int i = 0; i < NTYPES; i++) tot += w[i] + (i >= 7 ? q : 0);
  int r = rnd(tot); for (int i = 0; i < NTYPES; i++) { r -= w[i] + (i >= 7 ? q : 0); if (r < 0) { it.type = i; break; } }
  int c = rnd(100) + q * 4; it.cond = c < 22 ? 0 : c < 52 ? 1 : c < 80 ? 2 : c < 96 ? 3 : 4;
  if (rnd(100) < 34) { it.flags |= IF_BROKEN; if (it.cond > 2) it.cond = 2; }
  if (rnd(100) < (G.loc == 1 ? 6 : 3)) it.flags |= IF_GOLD;
  return it;
}
static Item mk(int t, int c, int f, int p) { Item i = {t, c, f, 0, p}; return i; }
void new_game(void) {
  memset(&G, 0, sizeof G); G.cash = 250; G.rep = 30; G.day = 0; G.music = 1; G.hot = G.cold = 255;
  for (int i = 0; i < NTYPES; i++) G.trend[i] = rrange(92, 108);
  stock_add(mk(0, 2, 0, 0)); stock_add(mk(2, 1, 0, 0)); stock_add(mk(6, 2, 0, 0)); stock_add(mk(3, 1, IF_BROKEN, 0));
}
void new_day(void) {
  G.day++; G.t_sales = G.t_buys = G.t_repair = G.t_arcade = G.t_upg = 0; G.t_served = G.t_lost = 0; G.ad = 0; G.lot_sold = 0;
  for (int i = 0; i < NTYPES; i++) { G.trend[i] += (100 - G.trend[i]) / 3 + rrange(-7, 7); G.trend[i] = clampi(G.trend[i], 60, 160); }
  G.hot = rnd(NTYPES); do G.cold = rnd(NTYPES); while (G.cold == G.hot);
  G.trend[G.hot] = rrange(135, 160); G.trend[G.cold] = rrange(62, 78);
  G.event = G.day == 1 ? EV_NONE : (int)rnd(100) < 55 ? EV_NONE : 1 + rnd(NEVENT - 1);
  for (int i = 0; i < NLOTS; i++) { G.lots[i] = random_item(G.rep / 20); Item *l = &G.lots[i]; l->paid = item_value(l) * (l->flags & IF_BROKEN ? rrange(60, 85) : rrange(66, 86)) / 100; }
  add_rep(G.upg[U_LOUNGE]);
}

// ---------------------------------------------------------------- battery save (SRAM is an 8-bit bus)
#define MAGIC 0x31304945u
static u32 checksum(const Save *s) { const u8 *p = (const u8 *)s; u32 h = 2166136261u; for (u32 i = 0; i < offsetof(Save, sum); i++) h = (h ^ p[i]) * 16777619u; return h; }
static EWRAM Save tmp;
static void sram_read(Save *s) { u8 *p = (u8 *)s; for (u32 i = 0; i < sizeof *s; i++) p[i] = SRAM[i]; }
int save_exists(void) { sram_read(&tmp); return tmp.magic == MAGIC && tmp.sum == checksum(&tmp); }
int load_game(void) { if (!save_exists()) return 0; G = tmp; return 1; }
void save_game(void) { G.magic = MAGIC; G.rng = rnd_state(); G.sum = checksum(&G); const u8 *p = (const u8 *)&G; for (u32 i = 0; i < sizeof G; i++) SRAM[i] = p[i]; }
