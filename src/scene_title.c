#include "game.h"
static void star_sky(int n, int maxy) {
  for (int i = 0; i < n; i++) { int x = (i * 83 + 17) % 240, y = (i * 47 + 5) % maxy; int p = (g_frame / 8 + i * 5) % 24; obj(x, y, S8, T_FX + (p < 2 ? FX_SPARK2 : FX_SPARK3), OP_UI, 3, 0); }
}
static void splash(void) {
  cv_clear(); set_fade(32, 0); txtc(120, 70, "lollipopps-dev", C_W); txtc(120, 84, "presents", C_P5); cv_rect(84, 96, 72, 1, C_M);
  fade_in(24); for (int i = 0; i < 70 && !(key_hit & (K_A | K_START)); i++) { sparkle_step(0); if (i == 6) { sfx(SFX_POWER); sparkle_burst(120, 74, 16); } frame(); } fade_out(20); cv_clear();
}
static void logo_draw(void) { for (int i = 0; i < 4; i++) obj(-4 + i * 64, 14, S64, T_LOGO + i * 64, OP_LOGO, 1, 0); rain_draw(26, 0, 0, 240, 156, 1); }
int scene_title(void) {
  static u8 first = 1; static const u16 sky[] = {RGB(2, 1, 8), RGB(5, 2, 13), RGB(11, 4, 19), RGB(21, 5, 21), RGB(30, 11, 21), RGB(31, 21, 17)};
  video_reset(); if (first) splash();
  first = 0; set_fade(32, 0); cv_clear();
  dma3(title_tiles, (void *)SCENE_VRAM, TITLE_NTILES * 32);
  static const u8 sb[3] = {30, 26, 28};
  for (int l = 0; l < 3; l++) for (int i = 0; i < 640; i++) { u16 e = title_map[l * 640 + i]; SBB(sb[l])[i] = e + SCENE_T4; }
  BGCNT(3) = 3 | 1 << 2 | 30 << 8; BGCNT(2) = 2 | 1 << 2 | 26 << 8; BGCNT(1) = 1 | 1 << 2 | 28 << 8;
  for (int i = 0; i < TITLE_NPAL * 16; i++) pal[i] = master_pal[title_pal[i]];
  dma3(spr_logo, (void *)(OBJVRAM + T_LOGO * 32), 8192); obj_pal(OP_LOGO, pal_logo);
  grad_build(hgrad_buf, 104, sky, 6); for (int i = 104; i < 162; i++) hgrad_buf[i] = sky[5];
  r_dispcnt = 0x1F40; r_bgx[1] = 6; hgrad = hgrad_buf;
  music(MUS_TITLE);
  int has = save_exists(), sel = 0, st = 0, t = 0; const char *op[2] = {"CONTINUE", "NEW GAME"}; int dirty = 1, res = -1;
  for (int f = 0; res < 0; f++) {
    if (f <= 32) set_fade(32 - f, 0);
    r_bgx[3] = f / 6; r_bgx[2] = f / 3;
    // palette life: neon colours in the title palettes breathe
    for (int i = 0; i < TITLE_NPAL * 16; i++) { int c = title_pal[i]; if (c >= COL_N0 && c <= COL_N5) { int d = 5 + isin(f * 2 + c * 50) / 51; if ((f + c * 91) % 260 < 5) d = 18; pal[i] = mix(master_pal[c], 0x2000, d); } }
    pal_dirty = 1;
    int drop = f < 60 ? (60 - f) * (60 - f) / 36 : 0, bob = f < 60 ? 0 : isin(f) / 100;
    if (f == 58) { sfx(SFX_POWER); sparkle_burst(60, 40, 8); sparkle_burst(180, 40, 8); }
    sparkle_step(0);
    for (int i = 0; i < 4; i++) obj(-4 + i * 64, 14 - drop + bob, S64, T_LOGO + i * 64, OP_LOGO, 1, 0);
    rain_draw(26, 0, 0, 240, 156, 1); star_sky(14, 60);
    if (f > 70) {
      if (st == 0) {
        if (dirty) { cv_clear(); txtc(120, 150, VERSION "   lollipopps-dev", C_P5); dirty = 0; }
        if (f % 48 == 0 || f == 71) { cv_rect(60, 74, 120, 12, 0); if (f / 48 % 2 == 0 || f == 71) txtc(120, 76, "PRESS START", C_W); }
        if (key_hit & (K_START | K_A)) { sfx(SFX_OK); rnd_seed(g_frame * 2654435761u + 77); st = 1; dirty = 1; sel = has ? 0 : 1; t = 0; }
      } else {
        if (dirty) { cv_rect(60, 70, 120, 40, 0); cv_panel(76, 72, 88, has ? 34 : 20, C_CY); if (has) menu_list(80, 77, op, 2, sel, 80); else menu_list(80, 75, op + 1, 1, 0, 80); dirty = 0; }
        if (has && key_hit & (K_UP | K_DOWN)) { sel ^= 1; sfx(SFX_MOVE); dirty = 1; }
        if (key_hit & K_B) { st = 0; dirty = 1; f |= 1; sfx(SFX_BACK); }
        if (t++ > 2 && key_hit & (K_A | K_START)) {
          sfx(SFX_OK); frame_hook = logo_draw; if (sel == 0) res = 1; else if (!has || ask("Start over? Your old save will be replaced.", "START OVER", "GO BACK")) res = 0; else { cv_clear(); st = 0; dirty = 1; }
          frame_hook = NULL;
        }
      }
    } else if (key_hit & (K_START | K_A)) f = 57;
    frame();
  }
  fade_out(28); cv_clear(); video_reset(); frame(); return res;
}
