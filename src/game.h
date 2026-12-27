#pragma once
#include "engine.h"
#define VERSION "v0.0.1 ALPHA"
#define NAME_MAX 10
#define NTYPES 12
#define NLOOKS 12
#define MAX_STOCK 18
#define MAX_JOBS 4
#define NLOTS 4
enum { IF_BROKEN = 1, IF_GOLD = 2 };
typedef struct { u8 type, cond, flags, pad; u16 paid; } Item;         // cond 0..4
typedef struct { u8 type, look, days, active; u16 fee; } Job;
enum { U_SHELF, U_BENCH, U_COUNTER, U_SIGN, U_ARCADE, U_LOUNGE, NUPG };
typedef struct {
  u32 magic; u32 rng; char owner[NAME_MAX + 1], shop[NAME_MAX + 1]; u8 look, loc, music;
  s32 cash, earned; s16 day, rep; u8 upg[NUPG], nstock, ad, strikes, rank;
  Item stock[MAX_STOCK]; Job jobs[MAX_JOBS]; Item lots[NLOTS]; u8 lot_sold; u8 event; u8 hot, cold;
  s16 trend[NTYPES]; u16 coins;
  u16 n_sold, n_bought, n_traded, n_fixed; u16 seen;
  // today
  s32 t_sales, t_buys, t_repair, t_arcade, t_upg; u8 t_served, t_lost;
  u32 sum;
} Save;
extern Save G;
typedef struct { const char *name, *year; u16 value; const char *blurb; } DevInfo;
extern const DevInfo dev_info[NTYPES];
extern const char *const cond_name[5];
typedef struct { const char *name, *tag; u16 rent; const char *l1, *l2; u16 gap; } LocInfo;
extern const LocInfo loc_info[3];
typedef struct { const char *name; u16 cost[3]; const char *lvl[4], *effect; } UpgInfo;
extern const UpgInfo upg_info[NUPG];
extern const char *const look_name[NLOOKS];
extern const char *const rank_name[5]; extern const u16 rank_need[5];
enum { EV_NONE, EV_FEST, EV_RAIN, EV_COLLECT, NEVENT };
extern const char *const event_text[NEVENT];
int  item_value(const Item *i);           // current market value
const char *item_name(char *b, const Item *i);
int  stock_cap(void); int rent_today(void); int rep_stars(void);
int  stock_add(Item it); void stock_remove(int i); void add_rep(int d);
void new_game(void); void new_day(void); int  job_free(void);
Item random_item(int quality);
int  save_exists(void); void save_game(void); int load_game(void);
// ---- shared drawing
enum { FACE_NEUTRAL, FACE_HAPPY, FACE_ANGRY, FACE_TALK, FACE_BLINK };
void portrait_load(int look); void portrait_draw(int x, int y, int mood, int prio);
void device_load(int slot, const Item *it);                    // slot 0/1 -> OP_DEVA/OP_DEVB
void icon_load(int slot, const Item *it);                      // small icons, OBJ palettes 4..9
void sparkle_burst(int x, int y, int n); void sparkle_step(int prio);
void rain_draw(int n, int x0, int y0, int x1, int y1, int prio);
void draw_heart_row(int x, int y, int n, int max);
int  menu_list(int x, int y, const char *const *opts, int n, int sel, int w); // draw only
int ask(const char *t, const char *a, const char *b);
extern void (*frame_hook)(void); void mframe(void);   // frame() that keeps the scene behind a menu alive
void show_post(int loc); void neon_pic(int f);
// ---- scenes
int  scene_title(void);                   // 0 = new game, 1 = continue
void scene_intro(void);
int  scene_shop(void);                    // 0 = quit to title, 1 = day finished
int  scene_results(void);                 // 0 = bankrupt
void scene_news(void);
typedef struct { u8 kind, look, patience; Item theirs; s8 mine; u8 mood; } Visitor;
enum { V_BUY, V_SELL, V_TRADE, V_REPAIR };
int  scene_haggle(Visitor *v);            // 1 = deal
int  scene_repair(int kind, const Item *it, const char *title); // returns score 0..100
void scene_terminal(void);                // PC: order, upgrades, market, ads
int  scene_stock(int pick);               // stock browser; pick: 0 = view, 1 = choose for repair -> index or -1
int  scene_pause(void);                   // 1 = quit
int  scene_bench_menu(void);              // 1 = something was repaired (time passes)
