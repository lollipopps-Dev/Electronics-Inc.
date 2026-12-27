// Drawing helpers shared by the scenes
#include "game.h"
static u8 cur_look;
void portrait_load(int l) {
  cur_look = l; obj_pal(OP_PORT, pal_portrait + l * 16);
  vcopy(spr_portrait + l * 3072, OBJVRAM + T_PORT * 32, 3072); vcopy(spr_face + l * 2560, OBJVRAM + T_FACE * 32, 2560);
}
void portrait_draw(int x, int y, int mood, int prio) {
  if ((mood == FACE_NEUTRAL || mood == FACE_TALK) && (g_frame + cur_look * 37) % 170 < 7) mood = FACE_BLINK;
  obj(x + 16, y + 28, S32, T_FACE + mood * 16, OP_PORT, prio, 0);
  obj(x, y, S64, T_PORT, OP_PORT, prio, 0); obj(x, y + 64, S64x32, T_PORT + 64, OP_PORT, prio, 0);
}
void device_load(int s, const Item *it) {
  vcopy(spr_dev64 + it->type * 4096 + (it->flags & IF_BROKEN ? 2048 : 0), OBJVRAM + (s ? T_DEVB : T_DEVA) * 32, 2048);
  obj_pal(s ? OP_DEVB : OP_DEVA, (it->flags & IF_GOLD ? pal_devgold : pal_dev) + it->type * 16);
}
void icon_load(int s, const Item *it) {
  vcopy(spr_dev32 + it->type * 1024 + (it->flags & IF_BROKEN ? 512 : 0), OBJVRAM + (T_ICON + s * 16) * 32, 512);
  obj_pal(OP_WALK + s, (it->flags & IF_GOLD ? pal_devgold : pal_dev) + it->type * 16);
}
void snow_draw(int n, int x0, int y0, int x1, int y1, int prio) {
  static s16 fx[24], fy[24];
  for (int i = 0; i < n && i < 24; i++) {
    if (fy[i] < y0 * 16 || fy[i] >= y1 * 16) { fx[i] = rrange(x0, x1); fy[i] = fy[i] ? y0 * 16 : rrange(y0, y1 - 1) * 16; }
    fy[i] += 7 + i % 5 * 2; int x = fx[i] + isin(g_frame + i * 41) / 48; if (x >= x0 && x < x1 - 6) obj(x, fy[i] / 16, S8, T_FX + FX_SNOW, OP_UI, prio, 0);
  }
}
static struct { s16 x, y, vx, vy; u8 t; } sp[24];
void sparkle_burst(int x, int y, int n) {
  for (int i = 0; i < 24 && n; i++) if (!sp[i].t) { sp[i].x = x * 16; sp[i].y = y * 16; sp[i].vx = rrange(-32, 32); sp[i].vy = rrange(-40, 10); sp[i].t = rrange(18, 40); n--; }
}
void sparkle_step(int prio) {
  static const u8 f[4] = {FX_SPARK3, FX_SPARK2, FX_SPARK1, FX_SPARK0};
  for (int i = 0; i < 24; i++) if (sp[i].t) { sp[i].t--; sp[i].x += sp[i].vx; sp[i].y += sp[i].vy; sp[i].vy += 2; obj((sp[i].x >> 4) - 4, (sp[i].y >> 4) - 4, S8, T_FX + f[clampi(sp[i].t / 8, 0, 3)], OP_UI, prio, 0); }
}
void rain_draw(int n, int x0, int y0, int x1, int y1, int prio) {
  static u16 rx[32], ry[32];
  for (int i = 0; i < n && i < 32; i++) {
    if (ry[i] == 0 || ry[i] >= y1 || rx[i] < x0) { rx[i] = rrange(x0 + 4, x1 + (y1 - y0) / 3); ry[i] = ry[i] ? y0 : rrange(y0, y1 - 1); }
    ry[i] += 5; rx[i] -= 2; if (ry[i] >= y1 - 6) { if (rx[i] < x1) obj(rx[i], y1 - 8, S8, T_FX + FX_SPLASH, OP_UI, prio, 0); }
    else if (rx[i] < x1 - 4) obj(rx[i], ry[i], S8, T_FX + FX_RAIN, OP_UI, prio, 0);
  }
}
void draw_heart_row(int x, int y, int n, int mx) { for (int i = 0; i < mx; i++) txt(x + i * 9, y, I_HEART, i < n ? C_R : C_P1); }
int menu_list(int x, int y, const char *const *o, int n, int sel, int w) {
  for (int i = 0; i < n; i++) { if (i == sel) { cv_rect(x, y + i * 12, w, 11, C_M); cv_rect(x, y + i * 12, w, 1, C_M5); } txt(x + 10, y + i * 12 + 2, o[i], i == sel ? C_W : C_G); if (i == sel) txt(x + 3, y + i * 12 + 2, I_RIGHT, C_Y); }
  return n;
}
void (*frame_hook)(void); void mframe(void) { if (frame_hook) frame_hook(); frame(); }
int ask(const char *t, const char *a, const char *b) {
  int sel = 1; const char *o[2] = {a, b}; 
  cv_panel(32, 44, 176, 74, C_CY); txt_wrap(44, 54, 152, t, C_W, 999); 
  for (;;) {
    cv_rect(40, 84, 160, 27, C_BG); menu_list(70, 85, o, 2, sel, 100); mframe();
    if (key_hit & (K_UP | K_DOWN)) { sel ^= 1; sfx(SFX_MOVE); }
    if (key_hit & K_A) { sfx(SFX_OK); return sel == 0; }
    if (key_hit & K_B) { sfx(SFX_BACK); return 0; }
  }
}
