// What makes the shop feel lived in: regulars who remember you, their stories, weekly goals, your collection, your employee.
#include "game.h"
#include <string.h>
// ---------------------------------------------------------------- friendship
static const s8 need_pts[4] = {2, 5, 9, 14};
int bond_level(int look) {               // -1 cold, 0 stranger, 1..4 hearts
  int b = look >= 4 && look < NLOOKS ? G.bond[look - 4] : 0, l = 0; if (b <= -4) return -1; while (l < 4 && b >= need_pts[l]) l++; return l;
}
void add_bond(int look, int d) { if (look >= 4 && look < NLOOKS) G.bond[look - 4] = clampi(G.bond[look - 4] + d, -10, 20); }
void remember(int look, int kind, int type) { if (look < 4 || look >= NLOOKS) return; int i = look - 4; G.mem_kind[i] = kind + 1; G.mem_type[i] = type; if (G.met[i] < 255) G.met[i]++; }
static int mem_ok(int i) { int t = G.mem_type[i]; return G.mem_kind[i] && t < NTYPES + NDES && (t < NTYPES || G.des[t - NTYPES].used); }
const char *memory_line(char *b, int look, int greet) {      // what they say when they come back, or how the notebook puts it
  static const char *const hi[4][2] = {
    {"Hi again! I'm still hooked on that %s you sold me.", "That %s from your shop? I play it every night."}, {"Hello again! Did my old %s find a new home?", "You were fair about my %s, so I'm back."},
    {"Hey! That %s swap was the best trade ever.", "Still no regrets about our %s swap!"}, {"You again! The %s you fixed still runs perfectly.", "My %s works like new, thanks to you."}};
  static const char *const note[4] = {"Bought a %s from you.", "Sold you a %s.", "Swapped a %s with you.", "You fixed their %s."};
  int i = look - 4, l = bond_level(look); if (!mem_ok(i)) return NULL;
  if (!greet) return fmt(b, note[G.mem_kind[i] - 1], dev(G.mem_type[i])->name);
  if (l < 0) return "Back again. Let's hope you're fairer this time."; if (!l) return NULL;
  if (l == 4 && rnd(3) == 0) return "My favorite shop in the whole town! How are you?";
  return fmt(b, hi[G.mem_kind[i] - 1][rnd(2)], dev(G.mem_type[i])->name);
}
// ---------------------------------------------------------------- six stories in three chapters
const Tale tales[NTALE] = {
  {6, {{0, 0, 2, 0, 0, "My grandkid visits on Sunday. I'd love to play a %s together, like old times.", "We played till the batteries died! Best Sunday in years."},
       {1, 0, 1, 0, 6, "Sunday went a bit too well. The %s took a dive off the sofa. Can you save it?", "Good as new! The kid calls you the toy doctor."},
       {0, 8, 3, 0, 0, "Birthday next week! The kid talks about nothing but a %s. It has to look great.", "You should have seen that face! Please, take this. You've earned it."}}},
  {7, {{1, 12, 1, 0, 7, "I got this %s from someone very dear. It hasn't beeped in years.", "It beeped! I'd forgotten that sound. Thank you, dear."},
       {0, 17, 1, 0, 0, "We met at an arcade, you know. A %s would bring it all back.", "Those glowing lines... I'm seventeen again."},
       {0, 18, 3, 0, 0, "I'm starting a game night for the neighbors. We need a %s in great shape.", "Twelve people came! You're our guest of honor. This is from all of us."}}},
  {5, {{0, 3, 0, 0, 0, "My band samples old game noises. Got a %s? Any shape, as long as it screams.", "It screams! The drummer cried. Perfect."},
       {1, 16, 1, 0, 5, "Our %s blew up on stage and the big show is on Friday. Help?", "It lives! You're on the guest list, forever."},
       {0, 20, 2, 0, 0, "We got signed! They want more of that sound. I need a %s, in good shape.", "The record's out! Track three is called Cash Register. Here's your share."}}},
  {10, {{0, 10, 2, 0, 0, "I'm building a museum in my garage. Exhibit one: a %s, in good shape.", "Exhibit one is in its case. I may have cried a little."},
       {0, 11, 2, 0, 0, "Next room: failures we love. I need a %s, in good shape.", "It gave me a headache at once. Authentic!"},
       {0, 6, 1, 1, 0, "The centerpiece has to be gold. A golden %s. Dream big, right?", "The museum opens tonight, and your name is on the wall. Here!"}}},
  {4, {{0, 6, 2, 0, 0, "My little brother broke his arm. A %s would keep him busy.", "Not one complaint since. That's a record!"},
       {1, 6, 1, 0, 1, "So, he spilled orange juice on the %s. Please don't laugh.", "It still smells of orange, but it works!"},
       {0, 21, 2, 0, 0, "The cast comes off on Monday! We all pooled our money for a %s.", "He beats me already. Thanks for everything. Really."}}},
  {17, {{0, 5, 3, 0, 0, "I'm drawing a comic about a shop like this. I need a %s in great shape to sketch.", "Eleven pages today! You're in panel four."},
       {0, 12, 3, 0, 0, "Chapter two has a tiny hero. Could you find a %s in great shape?", "The tiny hero is a hit. My editor wants plushies."},
       {1, 22, 2, 0, 3, "My deadline is Friday, and my only friend, the %s, won't start!", "It's printed! Page one says: for the best shop in town."}}},
};
int tale_of(int look) { for (int i = 0; i < NTALE; i++) if (tales[i].look == look) return i; return -1; }
const Chapter *chapter(int r) { return &tales[r].c[G.story[r].step < 3 ? G.story[r].step : 2]; }
static int own_console(void) { int h = 0, c = 0; for (int i = 0; i < NDES; i++) if (G.des[i].used) { if (is_console(NTYPES + i)) c = 1; else h = 1; } return c && !h ? 1 : c ? 2 : 0; }   // 1 only consoles, 2 both
static int want_console(int t) { int o = own_console(); return o == 1 || (o == 2 && is_console(t)); }
const char *favor_name(int r) { const Chapter *c = chapter(r); return G.maker && !c->fix ? want_console(c->type) ? "console" : "handheld" : dev(c->type)->name; }
Item favor_item(int r) {                 // the machine to picture while they talk
  const Chapter *c = chapter(r); Item it = {c->type, c->cond, (c->fix ? IF_BROKEN : 0) | (c->gold ? IF_GOLD : 0), c->fault, 0};
  if (G.maker && !c->fix) for (int i = 0; i < NDES; i++) if (G.des[i].used && is_console(NTYPES + i) == want_console(c->type)) { it.type = NTYPES + i; it.flags = 0; break; }
  return it;
}
int favor_match(int r) {                 // something in stock that would make them happy, or -1
  const Chapter *c = chapter(r); if (G.story[r].state != 1) return -1;
  for (int i = 0; i < G.nstock; i++) {
    const Item *s = &G.stock[i]; if (s->flags & IF_BROKEN || s->cond < c->cond) continue;
    if (G.maker ? s->type >= NTYPES && is_console(s->type) == want_console(c->type) && (!c->gold || s->cond == 4) : s->type == c->type && (!c->gold || s->flags & IF_GOLD)) return i;
  }
  return -1;
}
int favor_price(const Item *i) { return item_value(i) * 140 / 100; }
int story_due(int r) {                   // 0 no, 1 yes, 2 yes and you have what they want
  static const u8 start[NTALE] = {2, 3, 5, 7, 9, 11}; const Story *s = &G.story[r]; if (s->step >= 3 || s->state == 2) return 0;
  if (s->state == 1 && favor_match(r) >= 0) return 2;
  return G.day >= s->next && G.day >= start[r];
}
int story_finish(int r) {                // a favor done: returns the thank-you gift that ends the last chapter
  Story *s = &G.story[r]; s->state = 0; s->step++; s->next = G.day + 2; add_bond(tales[r].look, 4); add_rep(4); if (s->step < 3) return 0;
  int g = 250 + 100 * G.rank; G.cash += g; G.earned += g; G.t_sales += g; add_rep(6); return g;
}
void story_failed(int r) { G.story[r].state = 0; G.story[r].next = G.day + 2; add_bond(tales[r].look, -3); }
int stories_done(void) { int n = 0; for (int i = 0; i < NTALE; i++) n += G.story[i].step >= 3; return n; }
// ---------------------------------------------------------------- weekly goals
static const struct { const char *text; u16 base; } goal_info[NGOAL] = {{"Sell %d machines", 8}, {"Sell %d consoles", 2}, {"Make %d trades", 3}, {"Finish %d repairs", 4}, {"Do %d perfect repairs", 2}, {"Serve %d customers", 20}, {"Take in $%d from sales", 400}, {"Win %d haggles", 5}};
char goal_note[48];
const char *goal_text(char *b, const Goal *g) { return fmt(b, goal_info[g->kind].text, g->need); }
int goal_reward(void) { return 40 + 40 * G.rank + 10 * (G.goal_weeks < 6 ? G.goal_weeks : 6); }
void goals_roll(void) {
  int lv = G.goal_weeks < 6 ? G.goal_weeks : 6, con = 1; if (G.maker) con = own_console();
  for (int i = 0; i < 3; i++) {
    int k, bad; do { k = rnd(NGOAL); bad = k == G_CONSOLE && !con; for (int j = 0; j < i; j++) bad |= G.goal[j].kind == k; } while (bad);
    int n = goal_info[k].base * (4 + lv) / 4; if (k == G_EARN) n = n * (1 + G.rank) / 50 * 50; if (k == G_CONSOLE && G.loc == L_MALL) n *= 2; G.goal[i] = (Goal){k, 0, n, 0};
  }
  G.goal_until = G.day + 7; G.goal_weeks++;
}
void goal_add(int k, int n) {
  if (!G.goal_until) return;
  for (int i = 0; i < 3; i++) {
    Goal *g = &G.goal[i]; if (g->kind != k || g->done) continue;
    g->have = clampi(g->have + n, 0, g->need); if (g->have < g->need) continue;
    int all = 1, r = goal_reward(); g->done = 1; for (int j = 0; j < 3; j++) all &= G.goal[j].done; if (all) r *= 3;
    G.goals_done++; G.cash += r; G.earned += r; G.t_sales += r; add_rep(all ? 5 : 2); fmt(goal_note, all ? "All goals done! Bonus +$%d" : "Weekly goal done! +$%d", r);
  }
}
// ---------------------------------------------------------------- collection and display case
void book_add(const Item *i) {           // low bits: best condition + 1 (1 = only ever seen broken or rough), bit 3: owned in gold
  if (i->type >= NTYPES) return;
  u8 *b = &G.book[i->type]; int c = i->flags & IF_BROKEN ? 1 : i->cond + 1; if ((*b & 7) < c) *b = (*b & 8) | c; if (i->flags & IF_GOLD) *b |= 8;
}
int book_count(void) { int n = 0; for (int i = 0; i < NTYPES; i++) n += G.book[i] != 0; return n; }
int case_bonus(void) { int n = 0; for (int i = 0; i < NCASE; i++) if (G.case_on >> i & 1) n += 1 + (G.shown[i].cond == 4) + !!(G.shown[i].flags & IF_GOLD); return n; }
// ---------------------------------------------------------------- staff
const StaffInfo staff_info[4] = {{"Smooth talker", "Great at the counter", 1, 0, 40, 8}, {"Born fixer", "Great at the workbench", 0, 1, 40, 8}, {"Hard worker", "Does it all, asks for less", 0, 0, 28, 8}, {"Quick learner", "Learns twice as fast", 0, 0, 36, 4}};
int staff_level(void) { return G.staff ? clampi(1 + G.staff_days / staff_info[G.staff - 1].pace, 1, 3) : 0; }
int staff_skill(int task) { return G.staff ? clampi(staff_level() + (task == TASK_BENCH ? staff_info[G.staff - 1].bench : staff_info[G.staff - 1].counter), 1, 4) : 0; }
int wage_today(void) { return G.staff ? staff_info[G.staff - 1].wage + 12 * (staff_level() - 1) : 0; }
// ---------------------------------------------------------------- repairs, paid
int job_finish(Job *j, int s) {          // s = quality; returns what they pay
  int pay = s >= 45 ? j->fee * (80 + s * 35 / 100) / 100 : j->fee / 2; G.cash += pay; G.earned += pay; G.t_repair += pay; add_rep(s >= 92 ? 3 : s >= 45 ? 1 : -3);
  j->active = 0; G.n_fixed++; remember(j->look, V_REPAIR, j->type); add_bond(j->look, s >= 92 ? 2 : s >= 45 ? 1 : -3); if (s >= 45) goal_add(G_FIX, 1); if (s >= 92) goal_add(G_PERFECT, 1); return pay;
}
void stock_fixed(Item *q, int s) { q->fault = rnd(NFAULT); if (s < 45) return; q->flags &= ~IF_BROKEN; q->cond = clampi(q->cond + (s >= 96) + (s >= 70), 0, 4); G.n_fixed++; goal_add(G_FIX, 1); if (s >= 92) goal_add(G_PERFECT, 1); book_add(q); }
