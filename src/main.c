#include "game.h"
int main(void) {
  engine_init();
  for (;;) {
    int cont = scene_title();
    int fresh = !cont || !load_game(); if (!cont) G.ach = save_trophies();
    if (!fresh) { rnd_seed(G.rng ^ g_frame); if (!G.goal_until) goals_roll(); music_enable(G.music); }
    else { G.sold_shops = 0; G.goal_until = 0; new_game(300); scene_intro(); music_enable(G.music); new_day(); save_game(); }
    for (;;) {
      scene_news();
      int r = scene_shop(); if (!r) break;  // quit to title: progress is kept from the last morning
      if (r == 2) { scene_intro(); new_day(); save_game(); continue; }       // sold: start over somewhere new
      if (!scene_results()) break;
      new_day(); save_game();
    }
    fade_out(20);
  }
}
