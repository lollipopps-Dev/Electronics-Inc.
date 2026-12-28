// The shop floor: walk around, serve the queue, watch the light change through the window.
#include "game.h"
#include <string.h>
#define DAY_FRAMES 7200              // 09:00 -> 21:00, ten frames per in-game minute
#define NACT 6                      // you and five customers
#define CREW 6                      // your employee
#define FRONT 154                    // the aisle just behind the queue
enum { A_OFF, A_WALK, A_BROWSE, A_PLAY, A_WAIT };
enum { AREA_DOOR, AREA_SHELF, AREA_ARCADE, AREA_QUEUE };
typedef struct { u8 on, look, dir, anim, state, area, slot, next, np, ip, emote, emote_t, leaving, kind, angry, story; s16 x, y, px[7], py[7]; s16 timer; u32 since; } Actor;   // x,y in 1/16 px
static EWRAM Actor act[NACT + 1];
static EWRAM u32 lo[ROOM_TW * ROOM_TH], hi[ROOM_TW * ROOM_TH]; static EWRAM u16 remap[ROOM_NTILES];
static EWRAM u8 sign_px[1024];
static int clock_t_, spawn_t, camx, camy, toast_t, label_id, shown_cash, hud_key; static const char *toast_s; static char toast_buf[48];
static const char *const zone_txt[] = {"", I_A " Serve customer", I_A " Terminal: order & upgrade", I_A " Browse stock", I_A " Workbench", I_A " Empty coin box", I_A " Close up for today", I_A " Take a breather", "Nobody at the counter yet", I_A " Display case"};
enum { Z_NONE, Z_SERVE, Z_PC, Z_SHELF, Z_BENCH, Z_ARCADE, Z_DOOR, Z_LOUNGE, Z_IDLE, Z_CASE };

static void toast(const char *s) { strcpy(toast_buf, s); toast_s = toast_buf; toast_t = 130; label_id = -1; }

// ---------------------------------------------------------------- room assembly
static void put_tiles(const u32 *src, u32 *dst, int x, int y, int w, int h) { for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) dst[(y + j) * ROOM_TW + x + i] = src[j * w + i]; }
static void room_build(void) {
  memcpy(lo, room_base, sizeof lo); memset(hi, 0, sizeof hi);
  for (int k = 0; k < ROOM_NPATCH; k++) {
    const u16 *p = room_patches + k * 8; int g = p[0], n = p[4] * p[5];
    static const u8 map_u[11] = {U_SHELF, U_BENCH, U_COUNTER, U_SIGN, U_ARCADE, U_LOUNGE, U_LOUNGE, 255, U_TV, U_JUKE, 255};
    int L = map_u[g] == 255 ? 0 : G.upg[map_u[g]]; if (p[1] != L) continue;
    const u32 *m = room_patchmaps + p[6]; put_tiles(m, lo, p[2], p[3], p[4], p[5]);
    for (int i = 0; i < n; i++) if (m[n + i]) hi[(p[3] + i / p[4]) * ROOM_TW + p[2] + i % p[4]] = m[n + i];
  }
  memset(remap, 0, sizeof remap); int next = SCENE_T4 + 1; static const u32 blank[8] = {0}; dma3(blank, (void *)SCENE_VRAM, 32);
  for (int l = 0; l < 2; l++) {
    int sb = l ? 28 : 26; const u32 *m = l ? hi : lo;
    for (int i = 0; i < 2048; i++) SBB(sb)[i] = SCENE_T4;
    for (int i = 0; i < ROOM_TW * ROOM_TH; i++) {
      u32 e = m[i]; if (!e) continue; int t = e & 0xFFF;
      if (!remap[t]) { dma3(room_tiles + t * 32, (void *)(VRAM + 0x4000 + next * 32), 32); remap[t] = next++; }
      int x = i % ROOM_TW, y = i / ROOM_TW; SBB(sb + (x >> 5))[y * 32 + (x & 31)] = remap[t] | (e >> 12 & 3) << 10 | (e >> 16) << 12;
    }
  }
  static const u8 *const st[NLOC] = {sky0_tiles, sky1_tiles, sky2_tiles, sky3_tiles, sky4_tiles}; static const u16 *const sm[NLOC] = {sky0_map, sky1_map, sky2_map, sky3_map, sky4_map}; static const u16 sn[NLOC] = {SKY0_NTILES, SKY1_NTILES, SKY2_NTILES, SKY3_NTILES, SKY4_NTILES};
  dma3(st[G.loc], (void *)(VRAM + 0x4000 + next * 32), sn[G.loc] * 32);
  for (int i = 0; i < 1024; i++) SBB(30)[i] = i < 256 && sm[G.loc][i] ? sm[G.loc][i] + next : SCENE_T4;
}
// ---------------------------------------------------------------- light and colour
static const u16 sky_stops[4][4] = {{0x7F0C, 0x7F52, 0x6B9C, 0x539F}, {0x7E68, 0x7EEC, 0x7F72, 0x7FB8}, {0x40AA, 0x3CF6, 0x2E1F, 0x337F}, {0x1441, 0x2C64, 0x4CC8, 0x54B2}};
static void light(int force) {
  static const u8 *const sp[NLOC] = {sky0_pal, sky1_pal, sky2_pal, sky3_pal, sky4_pal}; static const u8 np[NLOC] = {SKY0_NPAL, SKY1_NPAL, SKY2_NPAL, SKY3_NPAL, SKY4_NPAL};
  int t = clock_t_ * 96 / DAY_FRAMES;                // 0..96: morning | noon | sunset | night
  if (force || g_frame % 64 == 0) {
    u16 s[4]; int k = clampi(t / 32, 0, 2), f = clampi(t - k * 32, 0, 32); for (int i = 0; i < 4; i++) s[i] = mix(sky_stops[k][i], sky_stops[k + 1][i], f);
    grad_build(hgrad_buf + 36, 28, s, 4); for (int i = 0; i < 36; i++) hgrad_buf[i] = s[0]; for (int i = 64; i < 256; i++) hgrad_buf[i] = s[3];
  }
  if (!force && g_frame % 3) return;
  const u16 *m = master_pal + G.loc * NCOL; int dusk = clampi(t - 50, 0, 40) / 8, day = clampi(48 - t, 0, 48) / 16; u16 col[NCOL], sk[NCOL];
  for (int i = 0; i < NCOL; i++) {
    u16 c = m[i];
    if (i >= COL_N0 && i <= COL_N5) { int d = 3 + isin(g_frame * 2 + i * 45) / 80 + day; if (G.upg[U_SIGN] == 0 && (g_frame + i * 61) % 400 < 9) d = 16; c = mix(c, 0x1C03, clampi(d, 0, 20)); if (dusk) c = mix(c, 0x7FFF, dusk / 2); }
    else c = dusk ? mix(c, 0x2002, dusk) : mix(c, 0x6F7F, day);
    col[i] = c; sk[i] = t < 60 ? mix(m[i], 0x7F10, clampi((60 - t) / 3, 0, 14)) : m[i];
  }
  for (int i = 0; i < ROOM_NPAL * 16; i++) if (i & 15) pal[i] = col[room_pal[i]];
  for (int i = 0; i < np[G.loc] * 16; i++) if (i & 15) pal[11 * 16 + i] = sk[sp[G.loc][i]];
  pal_dirty = 1;
}
static void sign_build(void) {
  memset(sign_px, 0, sizeof sign_px); int sp = 2, w = txtw(G.shop) + (strlen(G.shop) - 1) * sp, x = 64 - w / 2, L = G.upg[U_SIGN]; const u8 *r;
  int col = L == 0 ? C_Y : L == 1 ? C_M5 : L == 2 ? C_CY : C_Y, gl = L == 0 ? C_K : L == 2 ? C_B : C_M;
  for (int pass = 0; pass < 2; pass++) { int cx = x; for (const char *s = G.shop; *s; s++) { int gw = glyph_info(*s, &r);
    for (int j = 0; j < 8; j++) for (int i = 0; i < gw; i++) if (r[j] >> i & 1) for (int o = 0; o < (pass ? 1 : 4); o++) {
      int X = cx + i + (pass ? 0 : o == 0 ? 1 : o == 1 ? -1 : 0), Y = 5 + j + (pass ? 0 : o == 2 ? 1 : o == 3 ? -1 : 0); if ((unsigned)X > 127 || (unsigned)Y > 15) continue;
      int tile = (X >> 5) * 8 + (Y >> 3) * 4 + (X >> 3 & 3); u8 *p = &sign_px[tile * 32 + (Y & 7) * 4 + ((X & 7) >> 1)]; int c = pass ? col : gl; *p = X & 1 ? (*p & 15) | c << 4 : (*p & 240) | c; }
    cx += gw + 1 + sp; } }
  vcopy(sign_px, OBJVRAM + T_SIGN * 32, 1024);
}
static void glow_pal(int b, u16 c) { for (int i = 0; i < 16; i++) pal[256 + b * 16 + i] = mix(0, c, clampi(i * 3, 0, 28)); pal_dirty = 1; }
static void walk_pals(void) { for (int i = 0; i < NACT; i++) { obj_pal(OP_WALK + i, pal_walk + act[i].look * 16); act[i].anim |= 128; } obj_pal(15, pal_walk + (G.staff ? G.staff - 1 : 0) * 16); }
static void case_load(void);
static void shop_load(void) {
  video_reset(); set_fade(32, 0); room_build();
  BGCNT(1) = 1 | 1 << 2 | 28 << 8 | 1 << 14; BGCNT(2) = 2 | 1 << 2 | 26 << 8 | 1 << 14; BGCNT(3) = 3 | 1 << 2 | 30 << 8;
  r_dispcnt = 0x1F40; r_bldcnt = 0x2E00; r_bldalpha = 7 | 16 << 8;
  vcopy(spr_glow, OBJVRAM + T_GLOW * 32, 2048); glow_pal(OP_GLOWP, 0x657E); glow_pal(OP_GLOWC, 0x7F88); glow_pal(OP_GLOWY, 0x3B1F);
  sign_build(); walk_pals(); case_load(); hag_ready = 0; light(1); cv_clear(); hud_key = -1; label_id = -1; music(MUS_SHOP0 + G.loc);
}
// ---------------------------------------------------------------- drawing
static void hud(int force) {
  if (shown_cash != G.cash) { int d = G.cash - shown_cash; shown_cash += d / 8 ? d / 8 : (d > 0 ? 1 : -1); }
  int m = 540 + clock_t_ / 10; m -= m % 5; int key = m * 31 + shown_cash * 1009 + rep_stars() * 7 + (toast_t > 0); if (key == hud_key && !force) return;
  hud_key = key; char b[24]; cv_rect(0, 0, 240, 13, C_BG); cv_rect(0, 13, 240, 1, C_M); cv_rect(0, 14, 240, 1, C_K);
  txt(4, 3, fmt(b, "DAY %d", G.day), C_W); int late = m >= 1200; txt(54, 3, fmt(b, I_CLOCK " %2:%2", m / 60, m % 60), late ? C_O : C_CY);
  txt(112, 3, fmt(b, I_COIN " %s%d", shown_cash < 0 ? "-$" : "$", absi(shown_cash)), shown_cash < 0 ? C_R : C_Y);
  for (int i = 0; i < 5; i++) txt(192 + i * 9, 3, i < rep_stars() ? I_STAR : I_STAR0, i < rep_stars() ? C_Y : C_P3);
}
static void label(int z) {
  if (toast_t > 0 && --toast_t == 0) label_id = -1;
  int id = toast_t > 0 ? 100 : z; if (id == label_id) return;
  label_id = id; cv_rect(0, 144, 240, 16, 0); const char *s = id == 100 ? toast_s : zone_txt[z];
  if (*s) { int w = txtw(s) + 20; cv_panel(120 - w / 2, 145, w, 15, id == 100 ? C_Y : C_CY); txtc(120, 148, s, C_W); }
}
static void draw_actors(void) {
  static const u8 seq[4] = {0, 1, 0, 2}; int ord[NACT + 1], n = 0;
  for (int i = 0; i <= CREW; i++) if (act[i].on) { int j = n++; while (j && act[ord[j - 1]].y < act[i].y) { ord[j] = ord[j - 1]; j--; } ord[j] = i; }
  for (int i = 0; i < n; i++) { Actor *a = &act[ord[i]]; if (a->emote_t) { a->emote_t--; } if (a->emote && (a->emote_t || a->state == A_WAIT)) obj(a->x / 16 - 8 - camx, a->y / 16 - 41 - camy + isin(g_frame * 4 + ord[i] * 40) / 160, S16, T_FX + a->emote - 1, OP_UI, 1, 0); }
  for (int i = 0; i < n; i++) {
    Actor *a = &act[ord[i]]; int k = ord[i], fr = seq[a->anim >> 3 & 3], d = a->dir == 3 ? 2 : a->dir;
    vcopy(spr_walk + a->look * 2304 + (d * 3 + fr) * 256, OBJVRAM + (T_WALK + k * 8) * 32, 256);
    obj(a->x / 16 - 8 - camx, a->y / 16 - 31 - camy, S16x32, T_WALK + k * 8, k == CREW ? 15 : OP_WALK + k, 2, a->dir == 3 ? OF_HFLIP : 0);
  }
}
static const u8 case_pal[NCASE] = {OP_PORT, OP_DEVA, OP_DEVB, 13, 14};
static void case_load(void) { for (int i = 0; i < NCASE; i++) if (G.case_on >> i & 1) { vcopy(spr_dev16 + art_id(G.shown[i].type) * 128, OBJVRAM + (T_ICON + i * 4) * 32, 128); obj_pal(case_pal[i], art_pal(&G.shown[i])); } }
static void case_draw(void) {
  for (int i = 0; i < NCASE; i++) if (G.case_on >> i & 1) { obj(212 + i * 18 - camx, 175 - camy, S16, T_ICON + i * 4, case_pal[i], 2, 0); if ((G.shown[i].cond == 4 || G.shown[i].flags & IF_GOLD) && (g_frame + i * 37) % 150 == 0) sparkle_burst(220 + i * 18 - camx, 180 - camy, 1); }
}
static void draw_world(void) {
  r_bgx[1] = r_bgx[2] = camx; r_bgy[1] = r_bgy[2] = camy; r_bgx[3] = camx / 2 + (G.loc == 1 ? -56 : 40); static const u8 so[NLOC] = {14, 12, 24, 20, 14}; r_bgy[3] = camy - 22 + so[G.loc] ; hgrad = &hgrad_buf[camy + 16];
  light(0); sparkle_step(1);
  int L = G.upg[U_SIGN], fl = L == 0 || (g_frame % 311 > 6 && (g_frame + 40) % 97 > 1);
  if (fl) for (int i = 0; i < 4; i++) obj(100 + i * 32 - camx, 0 - camy + 0, S32x16, T_SIGN + i * 8, OP_UI, 1, 0);
  draw_actors(); case_draw();
  int pul = isin(g_frame * 2) / 24;
  if (L && fl) { obj_affine(1, 300 + pul, 0); for (int i = 0; i < 3; i++) obj(88 + i * 40 - camx, 0 - camy, S64, T_GLOW, L == 2 ? OP_GLOWC : OP_GLOWP, 2, OF_BLEND | OF_AFF | 1 << 8); }
  obj(212 - camx, 18 - camy, S64, T_GLOW, OP_GLOWY, 2, OF_BLEND);
  if (G.upg[U_ARCADE]) for (int i = 0; i < G.upg[U_ARCADE]; i++) obj(214 + i * 26 - camx, 128 - camy + (int)(g_frame / 16 + i) % 3 / 2, S64, T_GLOW, OP_GLOWP + (i + 1) % 3, 2, OF_BLEND);
  if (G.upg[U_LOUNGE] == 3) obj(-6 - camx, 104 - camy, S64, T_GLOW, OP_GLOWP, 2, OF_BLEND);
  if (G.loc == L_FROST) snow_draw(G.event == EV_RAIN ? 20 : 8, 114 - camx, 20 - camy < 2 ? 2 : 20 - camy, 214 - camx, 48 - camy, 3);
  else if (G.event == EV_RAIN && G.loc != L_MALL) rain_draw(12, 114 - camx, 20 - camy < 2 ? 2 : 20 - camy, 214 - camx, 48 - camy, 3);
}
// ---------------------------------------------------------------- customers
static void emote(Actor *a, int fx, int t) { a->emote = fx + 1; a->emote_t = t; }
static void pt(Actor *a, int x, int y) { if (a->np < 7) { a->px[a->np] = x; a->py[a->np++] = y; } }
static void go(Actor *a, int area, int slot) {          // the shortest way round the furniture
  int x = a->x / 16, y = a->y / 16, from = a->area; a->np = a->ip = 0; a->area = area; a->slot = slot; a->state = A_WALK;
  int lane = from == AREA_ARCADE || area == AREA_ARCADE ? 172 : FRONT;                  // straight past the cabinets, or along the counter
  if (from == AREA_SHELF) { pt(a, 96, y); pt(a, 96, lane); } else pt(a, x, lane);
  if (area == AREA_SHELF) { pt(a, 96, lane); pt(a, 96, 84); pt(a, 26 + slot * 26, 84); }
  else if (area == AREA_ARCADE) pt(a, 246 + slot * 26, lane);
  else if (area == AREA_QUEUE) { pt(a, 132 + slot * 26, lane); pt(a, 132 + slot * 26, 141); }
  else { pt(a, 160, lane); pt(a, 160, 214); }
}
static int slot_taken(int area, int s) { for (int i = 1; i < NACT; i++) if (act[i].on && act[i].area == area && act[i].slot == s) return 1; return 0; }
static int sellable(void) { for (int i = 0; i < G.nstock; i++) if (!(G.stock[i].flags & IF_BROKEN)) return 1; return 0; }
static int can_do(int k) { return k == V_BUY ? sellable() : k == V_SELL ? G.nstock < stock_cap() && G.cash >= 20 : k == V_TRADE ? sellable() : job_free() >= 0; }
static int pick_kind(int want) { if (want >= 0 && can_do(want)) return want; static const u8 alt[4] = {V_SELL, V_BUY, V_REPAIR, V_TRADE}; for (int i = 0; i < 4; i++) if (can_do(alt[i])) return alt[i]; return -1; }
static void leave(Actor *a, int happy) { a->leaving = 1; if (happy >= 0) emote(a, happy ? FX_B_HAPPY : FX_B_MAD, 90); else a->emote = 0; go(a, AREA_DOOR, 0); }
static int story_today;
static void spawn(void) {
  static const u8 mixk[NLOC][4] = {{50, 22, 12, 16}, {42, 20, 28, 10}, {36, 24, 12, 28}, {46, 24, 18, 12}, {34, 24, 14, 28}}; int f = 0;
  for (int i = 1; i < NACT; i++) if (!act[i].on) { f = i; break; }
  if (!f) return;
  Actor *a = &act[f]; memset(a, 0, sizeof *a); int ok; int st = -1;
  for (int i = 1; i < NACT; i++) if (act[i].on && act[i].story) st = -2;
  if (st == -1) { for (int k = 0, o = rnd(NTALE); k < NTALE; k++) { int r = (k + o) % NTALE, d = story_due(r); for (int i = 1; i < NACT; i++) if (i != f && act[i].on && act[i].look == tales[r].look) d = 0; if (d == 2 ? rnd(100) < 60 : d && story_today < 2 && rnd(100) < 22) { st = r; story_today += d == 1; break; } } }
  if (st >= 0) { a->look = tales[st].look; a->story = 1; }
  else do { a->look = 4 + rnd(NREG); int o = 4 + rnd(NREG); if (bond_level(o) > bond_level(a->look)) a->look = o; ok = 1;          // friends come more often
    for (int i = 1; i < NACT; i++) if (i != f && act[i].on && act[i].look == a->look) ok = 0; } while (!ok);
  int r = rnd(100); a->kind = 0; while (a->kind < 3 && r >= mixk[G.loc][a->kind]) { r -= mixk[G.loc][a->kind]; a->kind++; }
  if (G.event == EV_SWAP && rnd(100) < 45) a->kind = V_TRADE;
  if (G.event == EV_POWER && rnd(100) < 30) a->kind = V_REPAIR;
  a->on = 1; a->x = 160 * 16; a->y = 210 * 16; a->dir = 1; a->anim = 128; obj_pal(OP_WALK + f, pal_walk + a->look * 16); sfx(SFX_BELL);
  int s = rnd(3); a->area = AREA_DOOR;
  if (G.upg[U_ARCADE] && rnd(100) < 35 && !slot_taken(AREA_ARCADE, s %= G.upg[U_ARCADE])) go(a, AREA_ARCADE, s); else if (!slot_taken(AREA_SHELF, s)) go(a, AREA_SHELF, s); else { for (s = 0; s < 3 && slot_taken(AREA_QUEUE, s); s++); if (s < 3) go(a, AREA_QUEUE, s); else a->on = 0; }
}
static void customer(Actor *a) {
  if (a->state == A_WALK) {
    if (a->ip >= a->np) {
      if (a->leaving) { a->on = 0; return; }
      a->anim = 0;
      if (a->area == AREA_SHELF) { a->state = A_BROWSE; a->dir = 1; a->timer = rrange(80, 200); emote(a, FX_B_DOTS, 60); }
      else if (a->area == AREA_ARCADE) { a->state = A_PLAY; a->dir = 1; a->timer = rrange(200, 420); }
      else if (a->story) { a->state = A_WAIT; a->dir = 1; a->timer = 3600; a->since = g_frame; emote(a, FX_B_HAPPY, 1); }
      else { static const u8 e[4] = {FX_B_BUY, FX_B_SELL, FX_B_TRADE, FX_B_REPAIR}; int k = pick_kind(a->kind); if (k < 0) { leave(a, 0); return; } a->kind = k; a->state = A_WAIT; a->dir = 1; static const s16 lw[NLOC] = {-250, 0, 400, 0, 500}; a->timer = 2300 + G.upg[U_COUNTER] * 100 + G.upg[U_JUKE] * 450 + lw[G.loc] + traits[look_trait[a->look]].wait; a->since = g_frame; emote(a, e[k], 1); }
      return;
    }
    int tx = a->px[a->ip] * 16, ty = a->py[a->ip] * 16, dx = tx - a->x, dy = ty - a->y, sp = 15; a->anim = (a->anim + 1) & 31;
    if (!dx && !dy) { a->ip++; return; }
    if (dx) { a->x += clampi(dx, -sp, sp); a->dir = dx > 0 ? 2 : 3; } else { a->y += clampi(dy, -sp, sp); a->dir = dy > 0 ? 0 : 1; }
  } else if (a->state == A_WAIT) {
    if (--a->timer == 600) { emote(a, FX_B_MAD, 1); a->angry = 1; sfx(SFX_BACK); }
    if (a->timer <= 0) { add_rep(-2); add_bond(a->look, -1); if (a->story) G.story[tale_of(a->look)].next = G.day + 1; G.t_lost++; toast("A customer got tired of waiting."); leave(a, 0); }
  } else {
    if (a->state == A_PLAY && a->timer % 100 == 0) { G.coins += 1 + rnd(2) + G.upg[U_ARCADE]; sfx(SFX_COIN); sparkle_burst(a->x / 16 - camx, a->y / 16 - 28 - camy, 3); }
    if (--a->timer <= 0) { int s; for (s = 0; s < 3 && slot_taken(AREA_QUEUE, s); s++); if (s < 3) go(a, AREA_QUEUE, s); else a->timer = 60; }
  }
}
static int make_visitor(Actor *b, Visitor *vp) {
  int k = pick_kind(b->kind); if (k < 0) return 0;
  *vp = (Visitor){k, b->look, rrange(3, 4) + (G.loc == L_MAPLE || G.loc == L_FROST) - (G.loc == L_NEON && rnd(2)), {0}, -1, b->angry};
  if (k == V_SELL) {                     // people don't bring what you could never pay for
    int n = 0; do vp->theirs = random_item(G.rep / 25 + (G.loc == L_HARBOR) + 2 * (G.loc == L_FROST)); while (item_value(&vp->theirs) * 6 / 10 > G.cash && ++n < 40);
    if (n == 40) { if (sellable()) k = V_BUY; else if (job_free() >= 0) k = V_REPAIR; vp->kind = k; }
  }
  if (k == V_SELL && G.maker && book_count() < NTYPES && rnd(100) < 15) {       // now and then somebody still brings an old machine your collection is missing
    int t = rnd(NTYPES); while (G.book[t]) t = (t + 1) % NTYPES; Item o = {t, 1 + rnd(3), 0, rnd(NFAULT), 0}; if (item_value(&o) * 6 / 10 <= G.cash) vp->theirs = o;
  }
  if (k == V_BUY || k == V_TRADE) { int best = -999; for (int i = 0; i < G.nstock; i++) { Item *it = &G.stock[i]; if (it->flags & IF_BROKEN) continue; int s = rnd(100) + it->cond * 8 + (look_trait[b->look] == TR_COLLECT && (is_console(it->type) || it->flags & IF_GOLD) ? 50 : 0) + (it->type == G.hot ? 60 : 0) - (it->type == G.cold ? 40 : 0); if (s > best) { best = s; vp->mine = i; } } }
  if (k == V_REPAIR || k == V_TRADE) {
    int n = 0; const Item *my = &G.stock[vp->mine >= 0 ? vp->mine : 0];              // nobody proposes a swap you could never pay for
    do vp->theirs = random_item(G.rep / 25 + (G.loc == L_HARBOR) + 2 * (G.loc == L_FROST)); while (k == V_TRADE && ((!G.maker && vp->theirs.type == my->type) || vp->theirs.flags & IF_BROKEN || item_value(&vp->theirs) - item_value(my) > clampi(G.cash, 0, 99999)) && ++n < 60);
    if (n == 60) k = vp->kind = V_BUY;
  }
  if (k == V_REPAIR) { vp->theirs.flags = IF_BROKEN; if (vp->theirs.cond > 3) vp->theirs.cond = 3; }
  return 1;
}
static Actor *next_guest(int crew) { Actor *b = NULL; for (int i = 1; i < NACT; i++) if (act[i].on && act[i].state == A_WAIT && !(crew && act[i].story) && (!b || (s32)(act[i].since - b->since) < 0)) b = &act[i]; return b; }
static int serve(void) {
  Actor *b = next_guest(0); if (!b) return 0;
  if (b->story) { frame_hook = NULL; fade_out(10); scene_story(b->look); shop_load(); leave(b, 1); return 1; }
  Visitor v; if (!make_visitor(b, &v)) { toast("No room! Sell or scrap something."); leave(b, 0); return 0; }
  frame_hook = NULL; fade_out(10); int d = scene_haggle(&v); shop_load(); leave(b, d ? 1 : -1); return 1;
}
// ---------------------------------------------------------------- your employee
static int crew_t;
static void crew_place(void) {
  Actor *c = &act[CREW]; memset(c, 0, sizeof *c); crew_t = 0; if (!G.staff) return;
  int bench = G.staff_task == TASK_BENCH; c->on = 1; c->look = G.staff - 1; c->x = (bench ? 290 : 122) * 16; c->y = (bench ? 82 : 95) * 16; c->dir = bench; c->state = A_BROWSE; c->anim = 128;
}
static void crew_done(const char *what, const char *name, int v) { char b[48]; toast(fmt(b, what, look_name[G.staff - 1], name, v)); emote(&act[CREW], FX_B_HAPPY, 70); crew_t = 0; }
static void crew_step(int z) {
  static const u16 tc[4] = {900, 700, 520, 400}, tb[4] = {2600, 2100, 1600, 1200}; char nm[24];
  if (!G.staff) return;
  int sk = staff_skill(G.staff_task), spare = G.cash - rent_today() - wage_today(); Actor *c = &act[CREW]; if (c->emote_t == 1) c->emote = 0;
  if (G.staff_task == TASK_COUNTER) {
    Actor *b = next_guest(1); if (!b || z == Z_SERVE) { crew_t = 0; return; }        // you are at the counter: they step back
    if (++crew_t == 60) emote(c, FX_B_DOTS, 90); if (crew_t < tc[sk - 1]) return;
    Visitor v; if (!make_visitor(b, &v)) { leave(b, 0); crew_t = 0; return; }
    Item *my = v.mine >= 0 ? &G.stock[v.mine] : NULL; int p, ok = 1, k = v.kind;
    if (k == V_BUY) { p = item_value(my) * (84 + sk * 4 + rnd(8)) / 100; ok = sale_net(p) >= my->paid; item_name(nm, my); }
    else if (k == V_SELL) { p = item_value(&v.theirs) * (78 - sk * 5 - rnd(8)) / 100; if (p < 1) p = 1; ok = p <= spare; item_name(nm, &v.theirs); }
    else if (k == V_TRADE) { int a = item_value(my), d = item_value(&v.theirs); p = a - d + (a + d) / 2 * (4 + sk * 3) / 100; ok = p >= 0 || -p <= spare; item_name(nm, &v.theirs); }
    else { p = fee_usual(v.theirs.type) * (90 + sk * 5) / 100; item_name(nm, &v.theirs); }
    if (!ok) { crew_t = 0; emote(c, FX_B_DOTS, 60); leave(b, -1); return; }
    deal_close(&v, p); add_bond(b->look, 1); add_rep(rnd(2)); leave(b, 1); static const char *const t[4] = {"%s sold a %s: +$%d", "%s bought a %s: $%d", "%s traded for a %s", "%s took in a %s to fix"}; crew_done(t[k], nm, p); if (k == V_BUY) sfx(SFX_CASH);
  } else {
    Job *j = NULL; Item *it = NULL; for (int i = 0; i < MAX_JOBS; i++) if (G.jobs[i].active == 1 && (!j || G.jobs[i].days < j->days)) j = &G.jobs[i];
    if (!j) for (int i = 0; i < G.nstock && !it; i++) if (G.stock[i].flags & IF_BROKEN && parts_cost(G.stock[i].type) <= spare) it = &G.stock[i];
    if (!j && !it) { crew_t = 0; return; }
    c->anim = 128 | (g_frame / 10 % 2 * 8); if (++crew_t % 500 == 60) emote(c, FX_B_DOTS, 90); if (crew_t % 90 == 0) sparkle_burst(284 - camx, 60 - camy, 3); if (crew_t < tb[sk - 1]) return;
    int s = 48 + sk * 9 + rnd(6);                                                   // solid work, but the perfect ones are yours
    if (j) { const char *n = dev(j->type)->name; int pay = job_finish(j, s); crew_done("%s fixed a %s: +$%d", n, pay); }
    else { int pc = parts_cost(it->type); G.cash -= pc; G.t_buys += pc; it->paid += pc; stock_fixed(it, s); crew_done("%s fixed our %s", dev(it->type)->name, 0); }
    sfx(SFX_COIN);
  }
}
// ---------------------------------------------------------------- player
static int solid(int x, int y) {
  if (x < 14 || x > 306 || y < 78 || y > 196) return 1;
  if (x > 98 && x < 222 && y > 98 && y < 132) return 1;
  if (x > 226 && y > 136 && y < 164) return 1;
  if (x < 92 && y > 142 && y < 172) return 1;
  if (x > 200 && y > 174) return 1;
  if (G.upg[U_JUKE] && x < 44 && y > 142) return 1;
  return 0;
}
static int zone(void) {
  Actor *p = &act[0]; int x = p->x / 16, y = p->y / 16, w = 0; for (int i = 1; i < NACT; i++) if (act[i].on && act[i].state == A_WAIT) w = 1;
  if (y > 86 && y < 100 && x > 100 && x < 220) return w ? Z_SERVE : p->dir == 0 ? Z_IDLE : Z_NONE;
  if (y < 88 && p->dir == 0 && w && x > 104 && x < 216) return Z_SERVE;
  if (y < 88) { if (x < 104) return Z_SHELF; if (x > 108 && x < 156) return Z_PC; if (x > 222) return Z_BENCH; }
  if (x > 204 && y > 164 && y < 180 && p->dir == 0) return Z_CASE;
  if (x > 228 && y >= 164 && y < 180 && G.upg[U_ARCADE] && G.coins) return Z_ARCADE;
  if (x < 92 && y >= 170 && y < 184 && G.upg[U_LOUNGE]) return Z_LOUNGE;
  if (x > 138 && x < 182 && y > 188) return Z_DOOR;
  return Z_NONE;
}
static void player(void) {
  Actor *p = &act[0]; int dx = !!(key_held & K_RIGHT) - !!(key_held & K_LEFT), dy = !!(key_held & K_DOWN) - !!(key_held & K_UP), sp = key_held & K_B ? 30 : 20;
  if (dx && dy) sp = sp * 3 / 4;
  if (dx && !solid((p->x + dx * sp) / 16, p->y / 16)) p->x += dx * sp;
  if (dy && !solid(p->x / 16, (p->y + dy * sp) / 16)) p->y += dy * sp;
  if (dx || dy) { p->dir = dy ? (dy > 0 ? 0 : 1) : (dx > 0 ? 2 : 3); int o = p->anim >> 3; p->anim = (p->anim + (key_held & K_B ? 2 : 1)) & 31; if (p->anim >> 3 != o && (p->anim >> 3 & 1)) sfx(SFX_STEP); } else p->anim = 0;
}
static void camera(int snap) {
  int tx = clampi(act[0].x / 16 - 120, 0, 80), ty = clampi(act[0].y / 16 - 107, -14, 48); static int fx, fy;
  if (snap) { fx = tx * 16; fy = ty * 16; } fx += (tx * 16 - fx) / 10; fy += (ty * 16 - fy) / 10; camx = (fx + 8) >> 4; camy = (fy + 8) >> 4;
}
static void bg_still(void) { draw_world(); }
static void bank_coins(void) { if (G.coins) { G.cash += G.coins; G.earned += G.coins; G.t_arcade += G.coins; G.coins = 0; } }
int scene_shop(void) {
  if (maxed() && !G.maker) scene_maxed();
  memset(act, 0, sizeof act); act[0].on = 1; act[0].look = G.look; act[0].x = 160 * 16; act[0].y = 94 * 16; clock_t_ = 0; spawn_t = 100; toast_t = 0; story_today = 0; goal_note[0] = 0; crew_place(); shown_cash = G.cash; camera(1);
  shop_load(); hud(1); draw_world(); fade_in(20); int ending = 0;
  if (G.earned >= DEED_NEED && !(G.tips & 1)) { G.tips |= 1; toast("New in the terminal: the SHOP tab!"); }
  if (G.day == 1) toast("Serve guests from behind the counter!");
  else if (!(G.tips & 2)) { G.tips |= 2; toast("New: press R for your notebook!"); }
  else if (G.day + 7 == G.goal_until) toast("A new week, new goals! Press R.");
  else if (!G.staff && G.earned >= STAFF_NEED && !(G.tips & 4)) { G.tips |= 4; toast("You can hire help now: SHOP tab!"); }
  for (;;) {
    player(); camera(0); for (int i = 1; i < NACT; i++) if (act[i].on) customer(&act[i]);
    int z = zone(); if (!ending) crew_step(z); if (goal_note[0] && toast_t < 40) { toast(goal_note); goal_note[0] = 0; sfx(SFX_WIN); sparkle_burst(120, 140, 14); }
    if (!ending) {
      if (clock_t_ < DAY_FRAMES) clock_t_++;
      if (--spawn_t <= 0 && clock_t_ < DAY_FRAMES - 700) {
        spawn(); int g = loc_info[G.loc].gap * (100 - 12 * G.upg[U_SIGN] - G.rep / 8) / 100; if (G.ad) g = g * (G.ad == 2 ? 62 : 80) / 100; if (G.event == EV_FEST) g = g * 65 / 100; if (G.event == EV_RAIN) g = g * (G.loc == L_MALL ? 80 : 135) / 100; spawn_t = rrange(g * 7 / 10, g * 13 / 10);
      }
      if (clock_t_ == DAY_FRAMES - 1800 && G.cash < rent_today()) { char b[48]; toast(fmt(b, "Rent is $%d tonight! You have $%d.", rent_today(), G.cash > 0 ? G.cash : 0)); }
      if (clock_t_ == DAY_FRAMES - 600) toast("Almost closing time!");
      if (clock_t_ >= DAY_FRAMES) { ending = 1; toast("Closing time! Good work today."); for (int i = 1; i < NACT; i++) if (act[i].on && !act[i].leaving) leave(&act[i], -1); }
    } else if (++ending > 240) break;
    hud(0); label(ending ? 0 : z); draw_world(); frame();
    if (ending) continue;
    if (key_hit & K_A) {
      frame_hook = bg_still;
      if (z == Z_SERVE) { if (serve()) { hud(1); draw_world(); camera(0); fade_in(12); } }
      else if (z == Z_PC || z == Z_SHELF || (z == Z_BENCH)) {
        sfx(SFX_OK); frame_hook = NULL; fade_out(8); cv_clear(); int up = 0; for (int i = 0; i < NUPG; i++) up += G.upg[i];
        int was = G.staff * 2 + G.staff_task; if (z == Z_PC) { int r = scene_terminal(); if (r == 1 && scene_move()) { bank_coins(); return 1; } if (r == 2 && scene_sell()) return 2; if (maxed() && !G.maker) { scene_maxed(); up = 0; for (int i = 0; i < NUPG; i++) up += G.upg[i]; } } else if (z == Z_SHELF) scene_stock(0); else if (scene_bench_menu()) clock_t_ = clampi(clock_t_ + 160, 0, DAY_FRAMES - 1);
        for (int i = 0; i < NUPG; i++) up -= G.upg[i];
        if (was != G.staff * 2 + G.staff_task) crew_place(); shop_load(); hud(1); draw_world(); fade_in(10); if (up) { toast("Upgrade installed. Looking good!"); sfx(SFX_WIN); for (int i = 0; i < 4; i++) sparkle_burst(rrange(30, 210), rrange(30, 130), 6); }
      }
      else if (z == Z_CASE) { sfx(SFX_OK); frame_hook = NULL; fade_out(8); scene_case(); shop_load(); hud(1); draw_world(); fade_in(10); }
      else if (z == Z_ARCADE) { char b[40]; G.cash += G.coins; G.earned += G.coins; G.t_arcade += G.coins; toast(fmt(b, "Coin box: +$%d", G.coins)); G.coins = 0; sfx(SFX_CASH); sparkle_burst(act[0].x / 16 - camx, act[0].y / 16 - 40 - camy, 10); }
      else if (z == Z_LOUNGE) { static const char *const s[3] = {"Comfy. Customers love it.", "The bear is not for sale.", "One more try on the claw..."}; toast(s[G.upg[U_LOUNGE] - 1]); }
      else if (z == Z_DOOR) { sfx(SFX_OK); if (ask("Flip the sign to CLOSED and end the day?", "CLOSE UP", "STAY OPEN")) { ending = 150; toast("Closed for today."); for (int i = 1; i < NACT; i++) if (act[i].on && !act[i].leaving) leave(&act[i], -1); } cv_clear(); hud(1); label_id = -1; }
      frame_hook = NULL;
    }
    if (key_hit & K_SELECT) { sfx(SFX_OK); fade_out(8); cv_clear(); scene_stock(0); shop_load(); hud(1); draw_world(); fade_in(10); }
    if (key_hit & (K_L | K_R)) { nb: sfx(SFX_OK); frame_hook = NULL; fade_out(8); cv_clear(); scene_notebook(); shop_load(); hud(1); draw_world(); fade_in(10); }
    if (key_hit & K_START) {
      sfx(SFX_OK); frame_hook = bg_still; r_bldcnt = 0x2EFE; r_bldy = 8; int q = scene_pause(); r_bldcnt = 0x2E00; r_bldy = 0; frame_hook = NULL; walk_pals(); cv_clear(); hud(1); label_id = -1; if (q == 2) goto nb; if (q) { fade_out(16); return 0; }
    }
  }
  bank_coins();
  fade_out(24); cv_clear(); return 1;
}
