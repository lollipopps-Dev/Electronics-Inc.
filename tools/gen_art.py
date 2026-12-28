#!/usr/bin/env python3
"""Draws every graphic in the game and writes GBA-ready binaries plus assets.s / assets.h.
usage: gen_art.py OUTDIR"""
import sys, os
from pix import *
from art_chars import *
from art_scenes import *

OUT = sys.argv[1]; os.makedirs(OUT, exist_ok=True)
ITEMS = []   # (name, ctype, bytes)
HDR = []
DEBUG = [0] if len(sys.argv) > 2 else []
def emit(name, data, ctype='u8'): ITEMS.append((name, ctype, bytes(data)))
def u16(a): return np.asarray(a, np.uint16).tobytes()

def flips(t): return t, t[:, ::-1], t[::-1], t[::-1, ::-1]

def pack(images, maxpal, bank0=0):
    """joint palette packing + tile dedupe for several Pix; -> tiles bytes, [maps], pals"""
    cells, sets = [], []
    for im in images:
        for ty in range(im.h//8):
            for tx in range(im.w//8):
                t = im.a[ty*8:ty*8+8, tx*8:tx*8+8].copy()
                v, n = np.unique(t[t >= 0], return_counts=True)
                while len(v) > 15:
                    k = v[n.argmin()]; o = [q for q in v if q != k]
                    d = min(o, key=lambda q: sum((a-b)**2 for a, b in zip(RGB[q], RGB[k])))
                    t[t == k] = d; v, n = np.unique(t[t >= 0], return_counts=True)
                cells.append(t); sets.append(frozenset(int(q) for q in v))
    # cluster tiles into <= maxpal palettes of 15 colours (k-means over colour sets)
    lab = np.array([[.55*r+.2*g, .75*g, .6*b] for r, g, b in RGB]); D = ((lab[:, None]-lab[None])**2).sum(-1)
    cnt = {}
    for t, st in zip(cells, sets):
        if st:
            k = st; w = cnt.setdefault(k, np.zeros(NCOL)); v, n = np.unique(t[t >= 0], return_counts=True); w[v] += n
    keys = list(cnt); W = np.array([np.minimum(cnt[k], 400) for k in keys])
    def cost(p): return (W * D[:, sorted(p)].min(1)).sum(1)
    def choose(w):
        if (w > 0).sum() <= 15: return set(np.where(w > 0)[0].tolist())
        p = [int(w.argmax())]; near = D[:, p[0]].copy()
        while len(p) < 15:
            gain = (w[:, None]*np.maximum(0, near[:, None]-D)).sum(0); k = int(gain.argmax()); p.append(k); near = np.minimum(near, D[:, k])
        return set(p)
    best = None
    for seed in range(12):
        rg = np.random.default_rng(seed); pals = []
        for i in rg.permutation(len(keys)):
            c_ = [(len(keys[i]-p), j) for j, p in enumerate(pals) if len(p | keys[i]) <= 15]
            if c_ and (min(c_)[0] <= 5 or len(pals) >= maxpal): j = min(c_)[1]; pals[j] = pals[j] | keys[i]
            elif len(pals) < maxpal: pals.append(set(keys[i]))
        for it in range(14):
            C = np.array([cost(p) for p in pals]); asg = C.argmin(0); tot = C.min(0).sum()
            if best is None or tot < best[0]: best = (tot, [set(p) for p in pals])
            if tot == 0: break
            for j in range(len(pals)):
                m = asg == j
                pals[j] = choose(W[m].sum(0)) if m.any() else set(keys[int(C.min(0).argmax())])
    tot, pals = best; pals = [p for p in pals if p]
    # drop palettes that are not needed
    ch = True
    while ch:
        ch = False
        for i in range(len(pals)):
            for j in range(i+1, len(pals)):
                if len(pals[i] | pals[j]) <= 15: pals[i] |= pals[j]; del pals[j]; ch = True; break
            if ch: break
    C = np.array([cost(p) for p in pals]); asg = {k: int(C[:, i].argmin()) for i, k in enumerate(keys)}; bad = 0
    for i, (t, st) in enumerate(zip(cells, sets)):
        if st and not any(st <= p for p in pals):
            p = sorted(pals[asg[st]]); lut = np.arange(NCOL+1); lut[NCOL] = -1
            for q in st: lut[q] = p[int(D[q, p].argmin())]
            cells[i] = lut[t].astype(np.int16); sets[i] = frozenset(int(lut[q]) for q in st); bad += 1
    if bad: print("  remapped", bad, "of", len(cells), "tiles")
    pl = [sorted(p) for p in pals]
    if DEBUG: 
        o = []; k = 0
        for im in images:
            n = Pix(im.w, im.h)
            for ty in range(im.h//8):
                for tx in range(im.w//8): n.a[ty*8:ty*8+8, tx*8:tx*8+8] = cells[k]; k += 1
            o.append(n)
        DEBUG.append(o)
    seen = {bytes(32): 0}; tiles = [bytes(32)]; ents = []
    def enc(t): 
        f = t.reshape(-1); return bytes(int(f[i]) | int(f[i+1]) << 4 for i in range(0, 64, 2))
    for t, st in zip(cells, sets):
        if not st: ents.append(0); continue
        hit = None
        for pi, p in enumerate(pl):
            if not st <= set(p): continue
            lut = np.zeros(NCOL+1, np.uint8)
            for k, q in enumerate(p): lut[q] = k+1
            e = lut[t]
            if hit is None: first = (pi, e)
            for f, ft in enumerate(flips(e)):
                b = enc(ft)
                if b in seen: hit = (pi, seen[b], f); break
            if hit: break
            hit = None if hit is None else hit
            if pi == first[0]: pass
        if not hit:
            pi, e = first; b = enc(e); seen[b] = len(tiles); tiles.append(b); hit = (pi, seen[b], 0)
        assert hit[1] < 4096
        ents.append((hit[0], hit[1], hit[2]))
    maps, k = [], 0
    for im in images:
        n = (im.h//8)*(im.w//8); maps.append(ents[k:k+n]); k += n
    return tiles, maps, pl

def palbytes(pl):
    o = b''
    for p in pl: o += bytes([0]+list(p)+[0]*(15-len(p)))
    return o

def ent16(e, bank0=0, base=0):
    if e == 0: return 0
    return (e[1]+base) | e[2] << 10 | (e[0]+bank0) << 12
def ent32(e): return 0 if e == 0 else (e[1] | e[2] << 12 | e[0] << 16)

# ---------------------------------------------------------------- palettes
emit('master_pal', b''.join(u16([gba(q) for q in location_rgb(l)]) for l in range(5)), 'u16')
HDR.append(f"#define NCOL {NCOL}")
for n in ('N0','N1','N2','N3','N4','N5','F0','F1','F2','F3','K0','K1','K2','W5'): HDR.append(f"#define COL_{n} {NAMES[n]}")

# ---------------------------------------------------------------- room
base = base_room(); imgs = [base]; info = []
for i, (n, f, (x, y, w, h), hi, nl) in enumerate(GROUPS):
    for L in range(nl):
        full = base.copy(); f(full, L, random.Random(7+i)); imgs.append(full.crop(x, y, w, h))
        solo = Pix(RW, RH); f(solo, L, random.Random(7+i)); top = solo.crop(x, y, w, h); top.a[hi:] = -1; imgs.append(top)
        info.append((i, L, x//8, y//8, w//8, h//8))
tiles, maps, pl = pack(imgs, 11)
emit('room_tiles', b''.join(tiles)); emit('room_pal', palbytes(pl))
HDR.append(f"#define ROOM_NTILES {len(tiles)}\n#define ROOM_NPAL {len(pl)}")
def map32(m): return np.array([ent32(e) for e in m], np.uint32).tobytes()
emit('room_base', map32(maps[0]), 'u32')
blob = b''; tab = []
for k, (g, L, x, y, w, h) in enumerate(info):
    tab += [g, L, x, y, w, h, len(blob)//4, 0]; blob += map32(maps[1+2*k]) + map32(maps[2+2*k])
emit('room_patches', u16(tab), 'u16'); emit('room_patchmaps', blob, 'u32')
HDR.append(f"#define ROOM_NPATCH {len(info)}\n#define ROOM_TW {RW//8}\n#define ROOM_TH {RH//8}")
if DEBUG:
    from PIL import Image
    S = Image.new('RGB', (640, 416))
    for q in range(4):
        r0 = DEBUG[1][0].copy()
        for k, inf in enumerate(info):
            if inf[1] == q or inf[0] == 7: r0.blit(DEBUG[1][1+2*k], inf[2]*8, inf[3]*8)
        S.paste(r0.img(location_rgb([0, 0, 1, 2][q]), (90, 60, 160)), ((q & 1)*320, (q >> 1)*208))
    S.resize((1600, 1040), 0).save(sys.argv[2])
worst = 0
for combo in range(4):
    s = set(e[1] for e in maps[0] if e)
    for k, inf in enumerate(info):
        if inf[1] == combo or inf[0] == 7: s |= set(e[1] for m in maps[1+2*k:3+2*k] for e in m if e)
    worst = max(worst, len(s))
print("room", len(tiles), "tiles", len(pl), "pals; live max ~", worst)

# ---------------------------------------------------------------- skylines / title layers (4bpp)
def layers(name, ims, maxpal, bank, sz):
    t, m, p = pack(ims, maxpal)
    emit(name+'_tiles', b''.join(t)); emit(name+'_pal', palbytes(p)); HDR.append(f"#define {name.upper()}_NTILES {len(t)}\n#define {name.upper()}_NPAL {len(p)}")
    emit(name+'_map', b''.join(u16([ent16(e, bank) for e in q]) for q in m), 'u16'); print(name, len(t), len(p))
for l in range(5): layers(f'sky{l}', [skyline(l)], 3, 11, 0)
layers('title', [title_far(), title_near(), title_front()], 14, 0, 0)

# ---------------------------------------------------------------- 8bpp pictures
def pic(name, im):
    seen, tl, m = {}, [], []
    a = (im.a+1).astype(np.uint8)
    for ty in range(20):
        for tx in range(30):
            t = a[ty*8:ty*8+8, tx*8:tx*8+8]
            for f, ft in enumerate(flips(t)):
                if ft.tobytes() in seen: m.append(seen[ft.tobytes()] | f << 10); break
            else: seen[t.tobytes()] = len(tl); m.append(len(tl)); tl.append(t.tobytes())
    emit(name+'_tiles', b''.join(tl)); emit(name+'_map', u16(m), 'u16'); HDR.append(f"#define {name.upper()}_NTILES {len(tl)}"); print(name, len(tl))
for l in range(5): pic(f'post{l}', postcard(l))
pic('contract', contract()); pic('matv', matview()); pic('benchv', benchview()); pic('counterv', counterview())

# ---------------------------------------------------------------- sprites
def spal(ims, extra=()):
    v = sorted(set(int(q) for im in ims for q in np.unique(im.a[im.a >= 0])) | set(extra))
    while len(v) > 15:                          # merge nearest pair, keeping the more common colour
        cnt = {q: sum(int((im.a == q).sum()) for im in ims) for q in v}
        a, b = min(((p, q) for p in v for q in v if p < q), key=lambda z: sum((s-t)**2 for s, t in zip(RGB[z[0]], RGB[z[1]]))*min(cnt[z[0]], cnt[z[1]])**.5)
        k, d = (a, b) if cnt[a] >= cnt[b] else (b, a)
        for im in ims: im.a[im.a == d] = k
        v.remove(d)
    return v
def s4(im, pal, x=0, y=0, w=None, h=None):
    w = w or im.w; h = h or im.h; lut = np.zeros(NCOL+1, np.uint8)
    for k, q in enumerate(pal): lut[q] = k+1
    a = lut[im.a]; o = b''
    for ty in range(y, y+h, 8):
        for tx in range(x, x+w, 8):
            f = a[ty:ty+8, tx:tx+8].reshape(-1); o += bytes(int(f[i]) | int(f[i+1]) << 4 for i in range(0, 64, 2))
    return o
por = fac = wal = b''; pp = []; wp = []
for p in CH:
    im = portrait(p); fs = [face(p, m) for m in range(5)]; q = spal([im]+fs); pp.append(q)
    por += s4(im, q, 0, 0, 64, 64) + s4(im, q, 0, 64, 64, 32); fac += b''.join(s4(f, q) for f in fs)
    ws = [walker(p, d, f) for d in range(3) for f in range(3)]; q = spal(ws); wp.append(q); wal += b''.join(s4(w, q) for w in ws)
emit('spr_portrait', por); emit('spr_face', fac); emit('spr_walk', wal); emit('pal_portrait', palbytes(pp)); emit('pal_walk', palbytes(wp))
big = ico = b''; dp = []; dg = []
prt = b''; scw = []; crk = []
BPAL = [c(q) for q in ('K0','K1','K2','W1','W4','G0','G1','G2','G3','O4','T1')]
for i in range(len(DEV)):
    pt = parts(i); ims = [device(i), device(i, 64, True), device(i, 32), device(i, 32, True)]+list(pt[:4])+list(pt[5:7]); q = spal(ims); dp.append(q)
    for t, z in zip(pt[:7], (q, q, q, q, BPAL, q, q)): prt += s4(t, z, 0, 0, 64, 64)+s4(t, z, 64, 0, 32, 64)+s4(t, z, 0, 64, 64, 32)+s4(t, z, 64, 64, 32, 32)
    scw += [v for xy in pt[7] for v in xy]; crk += list(pt[8])+[0]
    big += s4(ims[0], q)+s4(ims[1], q); ico += s4(ims[2], q)+s4(ims[3], q)
    g = {c(a): c(b) for a, b in zip(DEV[i][4], ('O2','O4','O5'))}; dg.append([g.get(z, z) for z in q])
def tiny(i):                                             # 16x16, every other pixel of the icon, for the display case
    o = i*1024; px = [ico[o+(y//8*4+x//8)*32+(y%8)*4+(x%8)//2] >> (x%2*4) & 15 for y in range(32) for x in range(32)]; v = [px[y*64+x*2] for y in range(16) for x in range(16)]
    return b''.join(bytes(v[(ty*8+y)*16+tx*8+x] | v[(ty*8+y)*16+tx*8+x+1] << 4 for y in range(8) for x in range(0, 8, 2)) for ty in range(2) for tx in range(2))
PSIZE = len(prt)//len(DEV); roles = [c(q) for q in KIT_ROLE]; kp = b''; kr = b''
for i in range(len(DEV), len(ALL)):                      # design kits: same layout, stand-in colours never merged
    pt = parts(i); ims = [device(i), device(i, 64, True), device(i, 32), device(i, 32, True)]+list(pt[:4])+list(pt[5:7])
    used = lambda: sorted(set(int(q) for im in ims for q in np.unique(im.a[im.a >= 0])))
    while len(used()) > 15:
        v = [q for q in used() if q not in roles]; cnt = {q: sum(int((im.a == q).sum()) for im in ims) for q in v}
        a, b = min(((x, y) for x in v for y in v if x < y), key=lambda z: sum((s-t)**2 for s, t in zip(RGB[z[0]], RGB[z[1]]))*min(cnt[z[0]], cnt[z[1]])**.5); k, d = (a, b) if cnt[a] >= cnt[b] else (b, a)
        for im in ims: im.a[im.a == d] = k
    q = used(); kp += palbytes([q]); kr += bytes([255]+[roles.index(z) if z in roles else 255 for z in q]+[255]*(15-len(q)))
    for t, z in zip(pt[:7], (q, q, q, q, BPAL, q, q)): prt += s4(t, z, 0, 0, 64, 64)+s4(t, z, 64, 0, 32, 64)+s4(t, z, 0, 64, 64, 32)+s4(t, z, 64, 64, 32, 32)
    scw += [v for xy in pt[7] for v in xy]; crk += list(pt[8])+[0]; big += s4(ims[0], q)+s4(ims[1], q); ico += s4(ims[2], q)+s4(ims[3], q)
ix = lambda *n: palbytes([[c(q) for q in n]])[1:1+len(n)]
emit('pal_kit', kp); emit('kit_role', kr); emit('kit_shell', b''.join(ix(*q[1:]) for q in SHELLS)); emit('kit_btn', b''.join(ix(q[1]) for q in BUTTONS)); emit('kit_scr', b''.join(ix(*q[1:]) for q in SCREENS)); emit('kit_pad', ix('K1', 'W1', 'W0', 'W2'))
q_ = lambda L: ', '.join(f'"{z[0]}"' for z in L); HDR.append(f'#define NKIT {len(KITS)}\n#define KIT_HAND {KIT_HAND}\n#define NSHELL {len(SHELLS)}\n#define NBTN {len(BUTTONS)}\n#define NSCR {len(SCREENS)}\n#define KIT_NAMES {q_(KITS)}\n#define SHELL_NAMES {q_(SHELLS)}\n#define BTN_NAMES {q_(BUTTONS)}\n#define SCR_NAMES {q_(SCREENS)}\n#define KIT_VALUES {", ".join(str(z[2]) for z in KITS)}')
emit('spr_parts', prt); emit('dev_screws', bytes(scw)); emit('dev_crack', bytes(crk)); HDR.append(f'#define PARTS_SIZE {PSIZE}'); emit('pal_board', palbytes([BPAL])); HDR.append(f'#define ART_NTYPES {len(DEV)}\n#define ART_NLOOKS {len(CH)}'); emit('spr_dev64', big); emit('spr_dev32', ico); emit('spr_dev16', b''.join(tiny(i) for i in range(len(ALL)))); emit('pal_dev', palbytes(dp)); emit('pal_devgold', palbytes(dg))
lg = logo(); q = spal([lg]); emit('spr_logo', b''.join(s4(lg, q, x, 0, 64, 64) for x in range(0, 256, 64))); emit('pal_logo', palbytes([q]))

# UI palette is shared by the text canvas and by small effect sprites
UI = ['K0','K2','P1','P3','P5','W5','W3','M3','M5','N1','B2','O4','O2','G2','R1']
emit('pal_ui', palbytes([[c(q) for q in UI]]))
uip = [c(q) for q in UI]; FX = b''; off = 0
def fx(name, im):
    global FX, off
    HDR.append(f"#define FX_{name} {off}"); d = s4(im, uip); FX += d; off += len(d)//32
def bubble(icon, col):
    s = Pix(16, 16); s.rbox(0, 0, 16, 13, 'W5', 'K0', 2); s.rect(6, 12, 4, 1, 'W5'); s.px(6, 13, 'K0'); s.px(9, 13, 'K0'); s.rect(7, 13, 2, 1, 'W5'); s.rect(7, 14, 2, 1, 'K0')
    if isinstance(icon, int): g = glyph(icon); s.text(8-(g.shape[1]+1)//2, 3, chr(icon), col)
    elif icon == 'swap': s.rect(4, 4, 7, 1, 'B2'); s.line(9, 2, 11, 4, 'B2'); s.line(9, 6, 11, 4, 'B2'); s.rect(5, 8, 7, 1, 'M3'); s.line(6, 6, 4, 8, 'M3'); s.line(6, 10, 4, 8, 'M3')
    elif icon == 'bag': s.rect(4, 5, 8, 6, 'M3'); s.frame(6, 3, 4, 3, 'K0'); s.rect(4, 5, 8, 1, 'M5'); s.rect(7, 7, 2, 2, 'W5')
    elif icon == 'dots': [s.rect(3+i*4, 6, 2, 2, 'P3') for i in range(3)]
    else: s.text(8-len(icon)*3+(1 if len(icon) == 1 else 0), 3, icon, col)
    return s
for n, i, q in (('BUY','bag',0),('SELL','$','G2'),('TRADE','swap',0),('REPAIR',137,'O2'),('HAPPY',130,'R1'),('MAD','@!','R1'),('DOTS','dots',0),('IDEA','!','M3')): fx('B_'+n, bubble(i, q))
hand = Pix(16, 16)
for y, r in enumerate(("..##............","..#O#...........","..#WO#..........","..#WWO#.........","..#WWWO#........","..#WWWWO#.......","..#WWWWWO#......","..#WWWWWWO#.....","..#WWWWW###.....","..#WW#WW#.......","..#W#.#WW#......","..##..#WW#......",".......##.......")):
    for x, k in enumerate(r):
        if k != '.': hand.px(x, y, {'#':'K0','W':'W5','O':'M5'}[k])
fx('CURSOR', hand)
for i in range(4):                                       # sparkle
    s = Pix(8, 8); q = ('W5','O4','M5','P5')[i]
    n = (3, 2, 1, 0)[i]; s.rect(3-n, 3, 2*n+1, 1, q); s.rect(3, 3-n, 1, 2*n+1, q); s.px(3, 3, 'W5'); fx(f'SPARK{i}', s)
s = Pix(8, 8); s.ell(3.5, 3.5, 4, 4, 'K0'); s.ell(3.5, 3.5, 3, 3, 'O4'); s.rect(3, 2, 1, 4, 'O2'); s.px(2, 2, 'W5'); fx('COIN0', s)
s = Pix(8, 8); s.rect(2, 0, 4, 8, 'K0'); s.rect(3, 1, 2, 6, 'O4'); s.px(3, 1, 'W5'); fx('COIN1', s)
s = Pix(8, 8); s.line(5, 0, 2, 7, 'P5'); s.line(5, 0, 4, 3, 'W3'); fx('RAIN', s)
s = Pix(8, 8); s.rect(1, 6, 1, 1, 'P5'); s.rect(6, 6, 1, 1, 'P5'); s.rect(3, 5, 2, 1, 'W3'); fx('SPLASH', s)
s = Pix(8, 8); s.ell(3.5, 3.5, 3, 3, 'W3'); s.ell(3, 3, 2, 2, 'W5'); fx('PUFF', s)
s = Pix(16, 16); s.a[...] = -1; s.frame(1, 1, 14, 14, 'N1'); s.rect(5, 1, 6, 1, -1); s.rect(5, 14, 6, 1, -1); s.rect(1, 5, 1, 6, -1); s.rect(14, 5, 1, 6, -1); s.frame(0, 0, 16, 16, -1); fx('RETICLE', s)
# soldering iron 32x32 (tip at 1,30)
s = Pix(32, 32); s.line(2, 28, 12, 18, 'W3', 2); s.line(2, 28, 11, 19, 'W5', 1); s.line(11, 16, 15, 20, 'O4', 2); s.line(14, 16, 28, 2, 'M3', 4); s.line(14, 16, 28, 2, 'M5', 1); s.rect(0, 29, 3, 3, 'O2'); s.outline('K0'); fx('IRON', s)
for n, q, h in (('DULL','W3','P5'),('GOOD','G2','W5'),('BAD','R1','K2'),('HOT','O4','W5')):
    s = Pix(16, 16); s.ell(7.5, 7.5, 7, 7, 'K0'); s.ell(7.5, 7.5, 5.6, 5.6, 'O2'); s.ell(7.5, 7.5, 4, 4, q); s.rect(5, 5, 2, 2, h); fx('J_'+n, s)
s = Pix(16, 16); s.rbox(0, 0, 16, 16, 'O4', 'K0', 1, 'W5', 'O2'); s.rect(0, 11, 16, 4, 'G2'); s.rect(0, 15, 16, 1, 'K0'); s.rect(4, 4, 2, 2, 'O2'); s.rect(9, 6, 2, 2, 'O2'); s.rect(11, 3, 1, 1, 'O2'); fx('SPONGE', s)
for k in range(3):
    s = Pix(16, 16); r = random.Random(k)
    for i in range(70-k*22): x, y = r.randrange(16), r.randrange(16); s.rect(x, y, 2, 2, ('K2','O2','P1')[i % 3])
    fx(f'DIRT{k}', s)
for n, pts in (('UP',[(8,3),(13,9),(10,9),(10,13),(6,13),(6,9),(3,9)]),('RIGHT',None),('DOWN',None),('LEFT',None)):
    if pts: up = Pix(16, 16); up.rbox(0, 0, 16, 16, 'P1', 'K0', 2, 'P5'); g = Pix(16, 16); g.poly(pts, 'W5')
    k = {'UP':0,'RIGHT':3,'DOWN':2,'LEFT':1}[n]; t = up.copy(); t2 = Pix(16, 16); t2.a = np.rot90(g.a, k).copy(); t.blit(t2, 0, 0); fx('A_'+n, t)
s = Pix(16, 16); s.rbox(0, 0, 16, 16, 'G2', 'K0', 2, 'W5'); s.text(4, 4, chr(140), 'K0'); fx('A_OK', s)
s = Pix(16, 16); s.a[...] = -1; s.poly([(2,4),(13,4),(8,11)], 'M5'); s.outline('K0'); fx('DOWNPTR', s)
for k in range(2):
    s = Pix(8, 8); s.ell(3.5, 3.5, 3.6, 3.6, 'K0'); s.ell(3.5, 3.5, 2.6, 2.6, 'W3'); s.line(*((2, 2, 5, 5) if k else (3, 1, 3, 6)), 'K0'); s.px(2, 2, 'W5'); fx(f'SCREW{k}', s)
s = Pix(8, 8); s.rect(3, 3, 2, 2, 'W5'); s.px(2, 3, 'P5'); s.px(5, 4, 'P5'); s.px(3, 2, 'P5'); s.px(4, 5, 'P5'); fx('SNOW', s)
s = Pix(16, 16); s.rect(3, 1, 10, 7, 'O4'); s.rect(4, 8, 8, 1, 'O4'); s.rect(5, 9, 6, 1, 'O2'); s.rect(7, 10, 2, 2, 'O4'); s.rect(4, 12, 8, 2, 'O2'); s.rect(4, 12, 8, 1, 'O4'); s.frame(1, 2, 3, 4, 'O4'); s.frame(12, 2, 3, 4, 'O4'); s.rect(4, 2, 1, 5, 'W5'); s.rect(11, 2, 1, 6, 'O2'); s.outline('K0'); fx('TROPHY', s)
s = Pix(32, 32); s.line(2, 29, 13, 18, 'W3', 2); s.line(2, 29, 12, 19, 'W5', 1); s.line(12, 15, 27, 0, 'B2', 5); s.line(12, 15, 27, 0, 'N1', 1); s.rect(11, 16, 4, 4, 'K0'); s.outline('K0'); fx('DRIVER', s)
s = Pix(32, 32); s.line(1, 30, 6, 25, 'W5', 1); s.line(5, 24, 9, 20, 'O4', 2); s.line(8, 18, 24, 2, 'K2', 4); s.line(9, 18, 24, 3, 'P5', 1); s.rect(20, 5, 5, 5, 'O4'); s.outline('K0'); fx('PEN', s)
s = Pix(64, 32); s.rbox(0, 3, 64, 28, 'R1', 'K0', 3, 'M5', 'K2'); s.frame(4, 7, 56, 20, 'W5'); g_ = Pix(64, 32)
g_.text(9, 10, 'SOLD', 'W5', scale=2, sp=1); s.blit(g_.recolor({'W5': 'K0'}), 1, 1); s.blit(g_, 0, 0); s.rect(12, 0, 2, 4, 'O4'); s.rect(50, 0, 2, 4, 'O4'); fx('SOLD', s)
glow = np.mgrid[0:64, 0:64]; d = np.hypot(glow[1]-31.5, glow[0]-31.5)/32
v = np.clip(np.clip(1-d, 0, 1)**1.5*9+BAYER[glow[0] & 3, glow[1] & 3]*.95-.4, 0, 9).astype(np.int16)
class G: pass
g = Pix(64, 64); g.a = np.where(v > 0, v-1, -1).astype(np.int16); emit('spr_glow', s4(g, list(range(9))))
emit('spr_fx', FX); HDR.append(f"#define FX_NTILES {off}"); print('fx tiles', off); assert off <= 192
FX = b''; off = 192                                       # extras for the repair bench only, loaded over the shop signs
for n, q, t in (('PLUGR','R1','+'),('PLUGB','B2','-'),('PLUGY','O4','T')):
    s = Pix(16, 16); s.rbox(0, 2, 12, 12, q, 'K0', 1, 'W5'); [s.rect(12, y, 4, 2, 'W3') for y in (4, 7, 10)]; s.text(4, 4, t, 'W5' if t != 'T' else 'K0'); fx(n, s)
for k in range(2):                                       # software bug
    s = Pix(16, 16)
    for i, y in enumerate((6, 9, 12)): d = (i+k) % 2; s.line(1+d, y+d, 5, y, 'K0'); s.line(14-d, y+d, 10, y, 'K0')
    s.line(5, 1+k, 6, 4, 'K0'); s.line(10, 1+k, 9, 4, 'K0'); s.ell(7.5, 9.5, 4.6, 5.4, 'K0'); s.ell(7.5, 9.5, 3.6, 4.4, 'R1'); s.rect(7, 6, 1, 8, 'K0'); s.ell(7.5, 4.5, 3, 2, 'K0'); s.px(6, 4, 'W5'); s.px(9, 4, 'W5'); s.rect(5, 8, 1, 2, 'M5'); fx(f'BUG{k}', s)
s = Pix(16, 16); s.a[...] = -1; s.ell(7.5, 9, 6, 4, 'G2'); s.ell(5, 7, 2, 2, 'W5'); s.px(1, 3, 'G2'); s.px(13, 2, 'G2'); s.px(15, 7, 'G2'); s.px(3, 14, 'G2'); s.outline('K0'); fx('SPLAT', s)
emit('spr_rfx', FX); HDR.append(f"#define RFX_NTILES {off-192}"); assert off <= 304

# ---------------------------------------------------------------- font: 256 glyphs, width + 8 row bytes
f = b''
for ch in range(32, 144):
    g = glyph(ch); f += bytes([g.shape[1]]) + bytes(sum(int(b) << i for i, b in enumerate(r)) for r in g)
emit('font', f)

with open(f"{OUT}/art.s", 'w') as a, open(f"{OUT}/art.h", 'w') as h:
    a.write('.section .rodata.art,"a",%progbits\n'); h.write("// generated by tools/gen_art.py\n#pragma once\n#include \"hw.h\"\n" + "\n".join(HDR) + "\n")
    for n, t, d in ITEMS:
        open(f"{OUT}/{n}.bin", 'wb').write(d)
        a.write(f'.balign 4\n.global {n}\n{n}:\n.incbin "{OUT}/{n}.bin"\n'); h.write(f"extern const {t} {n}[];\n")
print("art bytes", sum(len(d) for _, _, d in ITEMS))
