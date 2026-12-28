#pragma once
#include "engine.h"
#define VERSION "v1.0.0"
#define NAME_MAX 10
#define NTYPES 24
#define NDES 6            // the player's own models are item types NTYPES..NTYPES+NDES-1
#define DEED_NEED 3000    // lifetime earnings that unlock moving and selling the shop
#define MOVE_DAYS 20      // moving costs this many days of the usual rent
#define NHAND 18          // types from here on are home consoles
#define NLOOKS 22          // player looks 0-3, visitors 4-21
#define L_OWNER 22         // portraits of the five landlords follow
#define NLOC 5
#define NFAULT 9
#define MAX_STOCK 18
#define MAX_JOBS 4
#define NLOTS 4
enum { IF_BROKEN = 1, IF_GOLD = 2 };
typedef struct { u8 type, cond, flags, fault; u16 paid; } Item;       // cond 0..4; paid = everything spent on it
typedef struct { u8 type, look, days, active, fault; u16 fee; } Job;
enum { U_SHELF, U_BENCH, U_COUNTER, U_SIGN, U_ARCADE, U_LOUNGE, U_TV, U_JUKE, U_TOOLS, U_WEB, NUPG };
typedef struct { char name[NAME_MAX + 1]; u8 body, shell, btn, scr, qual, extra, used; s16 trend; } Design;
enum { ACH_MAX, ACH_MOVE, ACH_SELL, ACH_BRAND, ACH_FRIENDS, ACH_BOOK, ACH_GOALS, NACH };
#define NREG (NLOOKS - 4)   // everyone who can visit
#define NTALE 6             // regulars with a story
#define NCASE 5             // places in the display case
#define STAFF_NEED 2000     // lifetime earnings before you can hire
#define NSLOT 3
typedef struct { u8 step, state; s16 next; } Story;            // state: 0 nothing asked yet, 1 waiting for a machine, 2 repair on your bench
typedef struct { u8 kind, done; u16 need, have; } Goal;
enum { G_SELL, G_CONSOLE, G_TRADE, G_FIX, G_PERFECT, G_SERVE, G_EARN, G_HAGGLE, NGOAL };
enum { TASK_COUNTER, TASK_BENCH };
typedef struct {
  u32 magic; u32 rng; char owner[NAME_MAX + 1], shop[NAME_MAX + 1]; u8 look, loc, music; u16 manual;   // manual: one bit per repair already explained
  s32 cash, earned; s16 day, rep; u8 upg[NUPG], nstock, ad, strikes, rank;
  Item stock[MAX_STOCK]; Job jobs[MAX_JOBS]; Item lots[NLOTS]; u8 lot_sold; u8 event; u8 hot, cold;
  s16 trend[NTYPES]; u16 coins;
  u16 n_sold, n_bought, n_traded, n_fixed; u16 rent; u32 seen;
  // today
  s32 t_sales, t_buys, t_repair, t_arcade, t_upg, t_web; u8 t_served, t_lost;
  // new in v0.1.1: everything above keeps its place, so older saves still load
  u32 ach; Design des[NDES]; u8 maker, moves, sold_shops, tips; s16 lease_day; u16 own_sold;
  // new in v1.0.0
  s8 bond[NREG]; u8 met[NREG], mem_type[NREG], mem_kind[NREG]; Story story[NTALE]; Goal goal[3]; s16 goal_until; u16 goals_done; u8 goal_weeks, staff, staff_task, staff_days;
  u8 book[NTYPES]; Item shown[NCASE]; u8 case_on;
  u32 sum;
} Save;
extern Save G; extern u8 slot;            // which of the three saves is being played
// ---- regulars, goals, collection, staff (life.c)
typedef struct { u8 fix, type, cond, gold, fault; const char *ask, *thanks; } Chapter; typedef struct { u8 look; Chapter c[3]; } Tale;
extern const Tale tales[NTALE]; int tale_of(int look); const Chapter *chapter(int r); const char *favor_name(int r); Item favor_item(int r); int favor_match(int r); int favor_price(const Item *i);
int story_due(int r); int story_finish(int r); void story_failed(int r); int stories_done(void);
int bond_level(int look); void add_bond(int look, int d); void remember(int look, int kind, int type); const char *memory_line(char *b, int look, int greet);
extern char goal_note[48]; void goals_roll(void); void goal_add(int kind, int n); const char *goal_text(char *b, const Goal *g); int goal_reward(void);
void book_add(const Item *i); int book_count(void); int case_bonus(void);
typedef struct { const char *tag, *about; u8 counter, bench, wage, pace; } StaffInfo; extern const StaffInfo staff_info[4]; int staff_level(void); int staff_skill(int task); int wage_today(void);
int job_finish(Job *j, int s); void stock_fixed(Item *q, int s);
typedef struct { const char *name, *year; u16 value; const char *blurb; } DevInfo;
extern const DevInfo dev_info[NTYPES]; extern DevInfo own_info[NDES]; extern u8 own_pal[NDES][16];
static inline const DevInfo *dev(int t) { return t < NTYPES ? &dev_info[t] : &own_info[t - NTYPES]; }
static inline int art_id(int t) { return t < NTYPES ? t : NTYPES + G.des[t - NTYPES].body; }   // which drawing a type uses
const u8 *art_pal(const Item *i); void own_refresh(void); int trend_of(int t); int des_count(void); int des_in_use(int slot);
extern const char *const extra_name[]; extern const char *const qual_name[3]; enum { NEXTRA = 7 };
int des_value(const Design *d); int build_cost(int type); int build_cap(void); int maxed(void); int shop_price(void); int move_cost(int loc);
extern const char *const cond_name[5];
typedef struct { const char *name; u16 rent, gap; u8 crowd; const char *pro, *con; } LocInfo;
extern const LocInfo loc_info[NLOC];
enum { L_NEON, L_HARBOR, L_MAPLE, L_MALL, L_FROST };
// How people haggle. pct shifts their limit, wait/heart their patience.
typedef struct { const char *tag; s8 pct, heart; s16 wait; } Trait;
enum { TR_EASY, TR_BARGAIN, TR_SPENDER, TR_COLLECT, TR_RUSH, TR_FAIR };
extern const Trait traits[6]; extern const u8 look_trait[NLOOKS];
typedef struct { const char *name, *part_msg; u8 part; } Fault;
enum { P_SHELL, P_BUTTONS, P_SCREEN, P_BOARD };
extern const Fault faults[NFAULT]; const char *fault_name(int type, int f);   // consoles have a drive instead of a screen
typedef struct { const char *name; u16 cost[3]; const char *lvl[4], *effect; } UpgInfo;
extern const UpgInfo upg_info[NUPG];
extern const char *const look_name[NLOOKS];
extern const char *const rank_name[5]; extern const u16 rank_need[5];
enum { EV_NONE, EV_FEST, EV_RAIN, EV_COLLECT, EV_SWAP, EV_POWER, NEVENT };
extern const char *const event_text[NEVENT];
int  item_value(const Item *i);           // current market value
int  fixed_value(const Item *i);          // the same thing in working order
int  parts_cost(int type); int fee_usual(int type); int sale_net(int price);   // what reaches the register (the mall keeps a cut)
static inline int is_console(int t) { return t < NTYPES ? t >= NHAND : G.des[t - NTYPES].body >= KIT_HAND; }
char *money(char *b, int v);              // "+$5" / "-$5"
const char *item_name(char *b, const Item *i);
int  stock_cap(void); int rent_today(void); int rep_stars(void);
int  stock_add(Item it); void stock_remove(int i); void add_rep(int d);
void new_game(int cash); void new_day(void); int  job_free(void);
Item random_item(int quality);
int  save_exists(void); const Save *slot_peek(int n); void slot_erase(int n); void save_game(void); int load_game(void);
// ---- shared drawing
enum { FACE_NEUTRAL, FACE_HAPPY, FACE_ANGRY, FACE_TALK, FACE_BLINK };
void portrait_load(int look); void portrait_draw(int x, int y, int mood, int prio);
void device_load(int slot, const Item *it);                    // slot 0/1 -> OP_DEVA/OP_DEVB
void icon_load(int slot, const Item *it);                      // small icons, OBJ palettes 4..9
void sparkle_burst(int x, int y, int n); void sparkle_step(int prio);
void rain_draw(int n, int x0, int y0, int x1, int y1, int prio);
void snow_draw(int n, int x0, int y0, int x1, int y1, int prio);
void draw_heart_row(int x, int y, int n, int max);
int  menu_list(int x, int y, const char *const *opts, int n, int sel, int w); // draw only
int ask(const char *t, const char *a, const char *b);
extern void (*frame_hook)(void); void mframe(void);   // frame() that keeps the scene behind a menu alive
void show_post(int loc); void storefront_name(int dim); void neon_pic(int f);
// ---- scenes
u32 save_trophies(void); void keep_trophies(void);   // kept apart from the save, so nothing can erase them
int  scene_title(void);                   // 0 = new game, 1 = continue
void scene_intro(void);
int  scene_shop(void);                    // 0 = quit to title, 1 = day finished, 2 = the shop was sold
int  scene_results(void);                 // 0 = bankrupt
void scene_news(void);
typedef struct { u8 kind, look, patience; Item theirs; s8 mine; u8 mood; } Visitor;
enum { V_BUY, V_SELL, V_TRADE, V_REPAIR };
int  scene_haggle(Visitor *v);            // 1 = deal
int  scene_repair(int kind, const Item *it, const char *title); // kind = fault, -1 = guided first repair; returns score 0..100
int  scene_terminal(void);                // 1 = wants to move, 2 = wants to sell the shop
int  scene_studio(int slot, int first);   // 1 = finished;   // design your own machine
void scene_maxed(void);                   // everything upgraded: trophy, then your own brand
int  scene_move(void); int scene_sell(void); void trophy(int id); void trophies_draw(void);
// pieces of the opening that the endgame uses again
void say(const char *who, const char *s, int face, int mood); void name_entry(char *out, const char *title, const char *hint, int avatar);
int  pick_location(int moving); void landlord(int moving); void contract_scene(void); void sold_scene(int moving); int shop_x(void);
// // PC: order, upgrades, market, ads
int  scene_stock(int pick);               // stock browser; pick: 0 = view, 1 = choose for repair -> index or -1
void scene_notebook(void); void scene_case(void); void scene_staff(void); int scene_story(int look);
void deal_close(Visitor *v, int price); extern u8 hag_ready;     // hag_ready: a choice is on screen (for the play-tests)
void menu_open(void); void body(void); void foot(const char *s);
int  scene_pause(void);                   // 1 = quit, 2 = notebook
int  scene_bench_menu(void);              // 1 = something was repaired (time passes)
