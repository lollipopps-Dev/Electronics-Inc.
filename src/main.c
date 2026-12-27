#include "game.h"
int main(void) {
  engine_init();
  for (;;) {
    int cont = scene_title();
    if (cont && load_game()) { rnd_seed(G.rng ^ g_frame); music_enable(G.music); }
    else { new_game(); scene_intro(); music_enable(G.music); new_day(); save_game(); }
    for (;;) {
      scene_news();
      if (!scene_shop()) break;             // quit to title: progress is kept from the last morning
      if (!scene_results()) break;
      new_day(); save_game();
    }
    fade_out(20);
  }
}
