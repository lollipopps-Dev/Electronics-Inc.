"""Logo, box art and background art as PNG images, drawn with the same toolkit as the game.
usage: art_promo.py [OUT_DIR]   (default docs/art)"""
import sys, os, math, random
from PIL import Image, ImageFilter
from pix import *
from art_chars import CH, portrait, face, walker, device
import art_scenes as A

def up(p, n=1):
    for _ in range(n): q = Pix(p.w*2, p.h*2); q.a = scale2x((p.a+1).astype(np.int16))-1; p = q
    return p
def person(name, mood=1):
    p = next(q for q in CH if q['n'] == name); s = portrait(p); f = face(p, mood); s.blit(f, FX, FY); return s
FX, FY = 16, 28
def grow(p, col, n=1):
    q = Pix(p.w+2*n, p.h+2*n); q.blit(p, n, n)
    for _ in range(n): q.outline(col)
    return q
def tint(p, col): q = p.copy(); q.a[q.a >= 0] = c(col); return q
def rgb(p): return np.array(RGB+[(0, 0, 0)], float)[p.a]/255
def screen(a, b): return 1-(1-a)*(1-np.clip(b, 0, 1))
def blur(a, r): return np.stack([np.asarray(Image.fromarray((np.clip(a[..., i], 0, 1)*255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(r)), float)/255 for i in range(3)], -1)
def bloom(a, k=.5, r=(3, 9), mask=None):
    hot = np.clip((a.max(-1, keepdims=True)-.72)*3.5, 0, 1)*a*np.clip((a.max(-1, keepdims=True)-a.min(-1, keepdims=True))*2, 0, 1)
    if mask is not None: hot = hot*mask[..., None]
    for q in r: a = screen(a, blur(hot, q)*k)
    return a
def glow(a, x, y, rx, ry, col, k):
    yy, xx = np.mgrid[0:a.shape[0], 0:a.shape[1]]; d = np.clip(1-np.sqrt(((xx-x)/rx)**2+((yy-y)/ry)**2), 0, 1)**1.6
    return screen(a, d[..., None]*np.array(RGB[c(col)])/255*k)
def save(a, n, k): Image.fromarray((np.clip(a, 0, 1)*255).round().astype(np.uint8)).resize((a.shape[1]*k, a.shape[0]*k), 0).save(os.path.join(OUT, n), optimize=True)

def strokes(ch, w, h, k):
    """chunky letters as chamfered strokes: list of polylines"""
    m = h//2; W = {'I': 0}.get(ch, w)
    return {'E': [[(w, 0), (0, 0), (0, h), (w, h)], [(0, m), (w-k, m)]], 'L': [[(0, 0), (0, h), (w, h)]], 'T': [[(0, 0), (w, 0)], [(w/2, 0), (w/2, h)]], 'I': [[(0, 0), (0, h)]],
            'C': [[(w, k+2), (w, k), (w-k, 0), (k, 0), (0, k), (0, h-k), (k, h), (w-k, h), (w, h-k), (w, h-k-2)]], 'O': [[(k, 0), (w-k, 0), (w, k), (w, h-k), (w-k, h), (k, h), (0, h-k), (0, k), (k, 0)]],
            'R': [[(0, h), (0, 0), (w-k, 0), (w, k), (w, m-k), (w-k, m), (0, m)], [(w-k-2, m), (w, m+k+2), (w, h)]], 'N': [[(0, h), (0, 0)], [(0, 2), (w, h-2)], [(w, 0), (w, h)]],
            'S': [[(w, k), (w-k, 0), (k, 0), (0, k), (0, m-k), (k, m), (w-k, m), (w, m+k), (w, h-k), (w-k, h), (k, h), (0, h-k)]], '.': [[(0, h), (0, h)]]}[ch], W
def word(t, w, h, b, k, gap, cols):
    """text -> Pix with a dithered gradient, a lit top edge and a dark lower edge"""
    m = np.zeros((h+b, len(t)*(w+b+gap)+4), bool); x = 0; at = {}
    for ch in t:
        L, wd = strokes(ch, w, h, k); at.setdefault(ch, x)
        for pl in L:
            for (x0, y0), (x1, y1) in zip(pl, pl[1:]):
                n = int(max(abs(x1-x0), abs(y1-y0), 1))*2
                for i in range(n+1): X, Y = int(round(x+x0+(x1-x0)*i/n)), int(round(y0+(y1-y0)*i/n)); m[Y:Y+b, X:X+b] = True
        for (cy, cx) in {(0, 0), (0, wd+b-1), (h+b-1, 0), (h+b-1, wd+b-1)}: m[cy, x+cx] = False       # soft corners
        x += wd+b+gap
    m = m[:, :x-gap]; s = Pix(m.shape[1], m.shape[0]); s.grad(0, 0, s.w, s.h, cols); s.a[~m] = -1; q = np.pad(m, 2)
    lit = m & ~q[1:-3, 2:-2]; lit2 = m & ~q[:-4, 2:-2]; low = m & ~q[3:-1, 2:-2]; s.a[lit2] = c(cols[0]); s.a[lit] = c('W5'); s.a[low] = c(cols[-1]); return s, at
def neonize(s, line, rim, deep=6):
    q = Pix(s.w+14, s.h+14+deep); q.blit(s, 6, 6)
    for col in ('K0', 'K0', line, line, rim): q.outline(col, True)
    t = Pix(q.w+deep, q.h); d = tint(q, 'K1')
    for i in range(deep, 0, -1): t.blit(d, i, i)
    t.blit(q, 0, 0); return t
def lettering():
    """the ELECTRONICS INC. logo, drawn at full size"""
    a, at = word("ELECTRONICS", 25, 45, 11, 7, 6, ['M5', 'M5', 'M4', 'M3', 'M2']); o = at['O']+18; y = 28
    b, _ = word("INC.", 20, 27, 9, 6, 6, ['O5', 'O4', 'O3', 'O2', 'O1']); A1, B1 = neonize(a, 'N1', 'B1'), neonize(b, 'N0', 'M1', 5)
    s = Pix(A1.w, A1.h+B1.h-6); by = A1.h-6; bx = (A1.w-6-B1.w)//2+3; s.blit(A1, 0, 0); s.blit(B1, bx, by)
    s.rect(6+o-5, 6+y-1, 11, 3, 'O4'); s.rect(6+o-1, 6+y-5, 3, 11, 'O4'); s.px(6+o, 6+y, 'O2')       # a d-pad inside the O
    for x, w in ((14, bx-28), (bx+B1.w+8, bx-28)): s.rect(x, by+18, w, 2, 'N1'); s.rect(x+10, by+24, w-20, 2, 'N0')
    return s

def skyline(s, base, r, layers):
    """rows of buildings, far to near: (height range, width range, body, edge, windows, density)"""
    for h0, h1, w0, w1, body, edge, win, d in layers:
        x = -r.randrange(10)
        while x < s.w:
            w = r.randrange(w0, w1); h = r.randrange(h0, h1); A.bld(s, x, w, h, base, body, edge, win, r, d)
            if r.random() < .35: s.rect(x+w//2, base-h-12, 1, 12, edge); s.rect(x+w//2-2, base-h-8, 5, 1, edge)
            if r.random() < .25 and w > 24: s.rect(x+5, base-h-9, 12, 9, body); s.frame(x+5, base-h-9, 12, 9, edge)
            x += w+r.randrange(0, 4)
def neon(s, x, y, t, q, vert=False):
    if vert:
        h = 11*len(t)+7; s.rect(x-1, y-1, 19, h+2, 'K0'); s.rect(x, y, 17, h, 'K1'); s.frame(x+1, y+1, 15, h-2, q)
        for i, k in enumerate(t): w = glyph(k).shape[1]; s.text(x+9-(w+1)//2, y+5+i*11, k, q)
    else:
        w = sum(glyph(k).shape[1]+2 for k in t)*2+10; s.rect(x-1, y-1, w+2, 26, 'K0'); s.rect(x, y, w, 24, 'K1'); s.frame(x+2, y+2, w-4, 20, q); s.text(x+6, y+5, t, q, scale=2, sp=2)
def stars(s, r, n, h):
    for _ in range(n):
        x, y = r.randrange(s.w), int(r.random()**1.5*h); s.px(x, y, r.choice(['P5', 'W5', 'P4', 'M5']))
        if r.random() < .08: s.rect(x-1, y, 3, 1, 'P5'); s.rect(x, y-1, 1, 3, 'P5'); s.px(x, y, 'W5')

# ------------------------------------------------------------------ background, 640x360
def store(s, x, y):
    """the shop: 330 wide, 176 tall, bottom at y"""
    W, t = 330, y-176; r = random.Random(5)
    s.rect(x, t, W, 176, 'K0'); s.rect(x+2, t+2, W-4, 172, 'P1')
    for b in range(t+6, y-4, 8):                                    # brick
        for a in range(x+2+(b//8 % 2)*8, x+W-4, 16): s.rect(a, b, 14, 1, 'P0'); s.rect(a, b+1, 1, 6, 'P0'); r.random() < .12 and s.rect(a+2, b+2, 11, 4, 'P2')
    s.rect(x-4, t-4, W+8, 8, 'K0'); s.rect(x-3, t-3, W+6, 5, 'P3'); s.rect(x-3, t-3, W+6, 1, 'P5'); s.rect(x+2, t+4, W-4, 1, 'N0')
    # display window: a look into the real shop
    wx, wy, ww, wh = x+12, y-122, 222, 100
    s.rect(wx-4, wy-4, ww+8, wh+8, 'K0'); s.rect(wx-3, wy-3, ww+6, wh+6, 'P4'); s.rect(wx-3, wy-3, ww+6, 1, 'P6'); s.rect(wx-1, wy-1, ww+2, wh+2, 'K0')
    room = A.room([3]*10).crop(40, 24, ww, wh); s.blit(room, wx, wy)
    nova = walker(next(q for q in CH if q['n'] == 'NOVA'), 0, 0); s.blit(nova, wx+110, wy+40); 
    s.blit(A.room([3]*10).crop(104, 100, 112, wh-76), wx+64, wy+76)   # counter again, in front of her
    # things in the window
    s.rect(wx, wy+wh-9, ww, 9, 'K1'); s.rect(wx, wy+wh-9, ww, 1, 'M4')
    for i, d in enumerate((0, 6, 12, 2, 8, 19, 5, 16)): p = device(d, 32); s.blit(p, wx+2+i*27, wy+wh-34 if d not in (6, 5) else wy+wh-31)
    for a in (74, 148): s.rect(wx+a, wy, 2, wh, 'K0')
    for a in (14, 92, 172):                                         # glass shine
        for q in range(0, 30): s.px(wx+a+q, wy+34-q, 'P6') if q % 2 or q < 22 else None
        for q in range(0, 18): s.px(wx+a+8+q, wy+34-q, 'P5')
    # OPEN sign
    s.rect(wx+158, wy+6, 52, 20, 'K0'); s.frame(wx+159, wy+7, 50, 18, 'N1'); s.text(wx+164, wy+10, 'OPEN', 'N0', scale=1, sp=5); s.rect(wx+164, wy+20, 40, 1, 'N2')
    # door
    dx = x+252; s.rect(dx-4, y-126, 66, 126, 'K0'); s.rect(dx-2, y-124, 62, 122, 'P4'); s.rect(dx+1, y-120, 56, 118, 'P2'); s.rect(dx+6, y-114, 46, 70, 'K0'); s.grad(dx+7, y-113, 44, 68, ['O2', 'O3', 'O4', 'O5'])
    s.rect(dx+28, y-113, 2, 68, 'K0'); s.rect(dx+11, y-92, 37, 15, 'K0'); s.rect(dx+12, y-91, 35, 13, 'W5'); s.text(dx+16, y-88, 'HELLO', 'M3', sp=0); s.rect(dx+6, y-36, 46, 28, 'P1'); s.frame(dx+6, y-36, 46, 28, 'P3'); s.rect(dx+50, y-60, 4, 14, 'O4'); s.rect(dx+50, y-60, 4, 2, 'O5')
    # awning
    ay = y-150
    for i, a in enumerate(range(x-8, x+W+8, 18)):
        q = ('M3', 'M4', 'M2') if i % 2 else ('W4', 'W5', 'W3'); s.poly([(a+2, ay), (a+19, ay), (a+17, ay+22), (a, ay+22)], q[0]); s.rect(a+2, ay, 17, 3, q[1]); s.rect(a, ay+20, 18, 5, q[2]); s.ell(a+9, ay+25, 9, 5, q[2])
    s.rect(x-8, ay-1, W+18, 1, 'W5'); s.rect(x-6, ay-3, W+14, 2, 'K0')
    # rooftop letters on a frame
    L = lettering(); 
    lx = x+W//2-L.w//2+3; ly = 5
    for a in (x+22, x+104, x+W-108, x+W-26): s.rect(a, ly+60, 4, t-ly-60, 'K0'); s.rect(a+1, ly+60, 1, t-ly-60, 'P3')
    s.blit(L, lx, ly)

def background():
    s = Pix(640, 360); r = random.Random(12); G = 292
    s.grad(0, 0, 640, G, ['K0', 'K1', 'K2', 'P1', 'P2', 'M1', 'M2', 'M3', 'M4', 'O2', 'O3']); stars(s, r, 190, 130)
    s.ell(46, 100, 32, 32, 'M5'); s.ell(43, 97, 27, 27, 'W5'); [s.ell(42+a, 96+b, q, q*.8, 'M5') for a, b, q in ((-12, -8, 6), (10, 9, 8), (-4, 16, 4), (14, -12, 3))]
    for y, x0, w in ((104, 14, 84), (112, 40, 80), (84, -10, 50), (60, 560, 90), (150, 500, 120)): s.rect(x0, y, w, 2, 'M2' if y > 140 else 'P3'); s.rect(x0+12, y-2, w-34, 2, 'M2' if y > 140 else 'P3')
    skyline(s, G, r, [(90, 170, 22, 44, 'P2', 'M1', ['M2', 'P4'], .3), (60, 140, 26, 48, 'P1', 'P3', ['M3', 'P4', 'B3', 'O3'], .38), (50, 120, 38, 62, 'K1', 'P2', ['N0', 'N1', 'O4', 'N2'], .42)])
    # street neighbours
    for x, w, h in ((-10, 116, 150), (508, 150, 138)):
        s.rect(x, G-h, w, h, 'K0'); s.rect(x+2, G-h+2, w-4, h, 'K1'); s.rect(x, G-h, w, 2, 'P3')
        for yy in range(G-h+12, G-66, 22):
            for xx in range(x+12, x+w-14, 20): on = r.random() < .6; s.rect(xx-1, yy-1, 13, 16, 'K0'); s.rect(xx, yy, 11, 14, r.choice(['O4', 'O3', 'M4', 'B4']) if on else 'P1'); s.rect(xx+5, yy, 1, 14, 'K0'); s.rect(xx-1, yy+15, 13, 1, 'P3')
    s.rect(4, G-52, 86, 52, 'K0'); s.grad(8, G-44, 78, 40, ['O2', 'O4', 'O5']); [s.rect(a, G-44, 2, 40, 'K0') for a in (33, 59)]
    for a in range(0, 94, 12): s.rect(a, G-60, 12, 12, 'R1' if a//12 % 2 else 'W4'); s.rect(a+1, G-48, 10, 2, 'R0' if a//12 % 2 else 'W3')
    for a in (14, 40, 66): s.rect(a, G-14, 14, 3, 'D2'); s.rect(a+5, G-11, 3, 8, 'D1'); s.ell(a+7, G-22, 5, 4, 'W5'); s.rect(a+3, G-26, 9, 3, 'R1')
    neon(s, 4, G-92, 'RAMEN', 'N2'); neon(s, 88, G-172, 'ARCADE', 'N0', True); neon(s, 556, G-100, 'TAPES', 'N1'); neon(s, 604, G-176, 'HOTEL', 'N4', True)
    s.rect(548, G-60, 88, 60, 'K0'); s.grad(552, G-56, 80, 48, ['P2', 'B2', 'B4']); [s.rect(a, G-56, 2, 48, 'K0') for a in (578, 604)]
    for a in range(554, 630, 7): h = 12+r.randrange(14); s.rect(a, G-9-h, 6, h, r.choice(['M3', 'T2', 'O3', 'P4', 'R1'])); s.rect(a+1, G-7-h, 4, 3, 'W4')
    store(s, 150, G)
    # cables with bulbs
    for x0, y0, x1, y1 in ((0, 150, 150, 118), (480, 122, 600, 128)):
        for i in range(x1-x0): f = i/(x1-x0); y = y0+(y1-y0)*f+math.sin(f*math.pi)*22; s.rect(x0+i, y, 1, 1, 'K0'); (i % 16 == 8) and (s.rect(x0+i-1, y+1, 3, 4, ['N0', 'N1', 'N2', 'N3'][i//16 % 4]))
    # pavement
    s.rect(0, G, 640, 16, 'P1'); s.rect(0, G, 640, 1, 'P4'); s.rect(0, G+14, 640, 3, 'K0'); [s.line(a, G+1, a-10, G+13, 'P0') for a in range(20, 660, 34)]
    # out front
    cab = lambda k: (lambda q: (A.cab(q, 1, 55, k), up(q))[1])(Pix(28, 56))
    s.blit(cab(0), 488, G-104); s.blit(cab(1), 104, G-104)
    for x in (398, 474): q = Pix(24, 44); A.plant(q, 3, 43); s.blit(q, x-6, G-37)
    s.box(176, G-20, 58, 24, 'D3', 'K0', 'S3', 'D2'); s.text(186, G-13, 'FIX ME!', 'K0'); [s.blit(device(d, 32, True), 174+i*19, G-44+(i % 2)*3) for i, d in enumerate((1, 9, 4))]; s.rect(177, G-19, 56, 2, 'S3')
    W = lambda n, d, f=0: up(walker(next(q for q in CH if q['n'] == n), d, f))
    for n, d, f, x, y in (('RIO', 1, 0, 270, 10), ('BYTE', 1, 0, 306, 11), ('VEX', 0, 0, 440, 12), ('ODETTE', 0, 0, 62, 12), ('LUX', 0, 1, 548, 12)): p = W(n, d, f); s.ell(x+16, G+y-1, 11, 2, 'K0'); s.blit(p, x, G+y-62)
    # a cat, because every shop has one
    x, y = 250, G+4; s.ell(x, y-5, 6, 5, 'K0'); s.ell(x+6, y-12, 4, 4, 'K0'); s.poly([(x+2, y-14), (x+3, y-19), (x+6, y-15)], 'K0'); s.poly([(x+7, y-15), (x+10, y-19), (x+10, y-13)], 'K0'); s.line(x-6, y-3, x-10, y-12, 'K0', 2); s.px(x+5, y-12, 'N3'); s.px(x+8, y-12, 'N3')
    a = rgb(s); H = 360; R0 = G+17                                    # wet street
    for y in range(R0, H):
        k = y-R0; src = R0-6-int(k*2.6); f = .62*(1-k/(H-R0)*.55); jit = int(round(2.4*math.sin(k*.9)+1.6*math.sin(k*.37+1)))
        row = np.roll(a[max(0, src)], jit, 0); a[y] = row*f*np.array([.85, .8, 1.1])+np.array(RGB[c('K1')])/255*(1-f)
        if k % 5 == 3: a[y] *= .86
    for _ in range(26): x, y, w = r.randrange(620), r.randrange(R0+6, H), r.randrange(8, 34); a[y, x:x+w] = screen(a[y, x:x+w], np.array(RGB[c(r.choice(['M4', 'B4', 'P5']))])/255*.45)
    a = bloom(a, .55, (2, 7, 18)); a = glow(a, 315, 60, 330, 110, 'N0', .16); a = glow(a, 48, 96, 90, 90, 'M5', .25)
    for _ in range(230):                                              # rain
        x, y, L = r.randrange(-10, 650), r.randrange(-10, 350), r.randrange(4, 10); k = r.choice((.16, .24, .34))
        for i in range(L):
            X, Y = x-i//2, y+i
            if 0 <= X < 640 and 0 <= Y < 360: a[Y, X] = screen(a[Y, X], np.array(RGB[c('P6')])/255*k)
    return a

# ------------------------------------------------------------------ box art front, 512x512
def box():
    N = 512; s = Pix(N, N); r = random.Random(4); cx, cy = 256, 300
    s.grad(0, 0, N, 400, ['K0', 'K1', 'K2', 'P1', 'P2', 'M1', 'M2', 'M3', 'O2', 'O3', 'O4'])
    yy, xx = np.mgrid[0:N, 0:N]; ang = (np.arctan2(yy-cy, xx-cx)/math.pi*14) % 2 < 1; d = np.hypot(xx-cx, yy-cy); dit = np.tile(BAYER, (N//4, N//4))   # sun rays
    ray = ang & (yy < 400) & (dit < np.clip((d-60)/520+.12, 0, .55)); lift = {c(a): c(b) for a, b in (('K0', 'K2'), ('K1', 'P0'), ('K2', 'P1'), ('P1', 'P2'), ('P2', 'M1'), ('M1', 'M2'), ('M2', 'M3'), ('M3', 'M4'), ('O2', 'O3'), ('O3', 'O4'), ('O4', 'O5'))}
    b = s.a.copy()
    for k, v in lift.items(): b[ray & (s.a == k)] = v
    s.a = b; stars(s, r, 120, 200)
    skyline(s, 400, r, [(110, 200, 26, 48, 'M1', 'M2', ['M3', 'O2'], .28), (70, 160, 30, 54, 'P1', 'P3', ['M4', 'O4', 'P4', 'N1'], .4)])
    neon(s, 8, 236, 'ARCADE', 'N0', True); neon(s, 486, 232, 'RETRO', 'N1', True)
    def fly(i, x, y, n=1, gold=0):
        p = grow(up(device(i), n), 'W5', 2); q = tint(p, 'K0'); s.blit(q, x+4, y+5); s.blit(p, x, y)
    for i, x, y in ((2, 0, 128), (12, 382, 126)): fly(i, x, y)
    for n, x, y, m in (('VEX', 62, 206, 1), ('BYTE', 324, 208, 1), ('RIO', -8, 244, 1), ('ODETTE', 394, 244, 1)): p = grow(up(person(n, m)), 'K0', 1); s.blit(p, x, y)
    hero = up(person('NOVA', 1), 2); s.blit(grow(hero, 'K0', 2), 126, 112)
    # counter
    t = 402; s.rect(0, t-3, N, N, 'K0'); s.grad(0, t, N, 30, ['M5', 'M4', 'M3']); s.rect(0, t, N, 2, 'W5'); s.rect(0, t+30, N, 3, 'N1'); s.rect(0, t+33, N, 80, 'K1'); s.grad(0, t+34, N, 76, ['P1', 'P0', 'K1'])
    for _ in range(60): x = r.randrange(N); s.rect(x, t+4+r.randrange(24), r.randrange(6, 26), 1, 'M5')
    def stand(i, x, y, n=1):
        p = up(device(i), n); ys, _ = np.where(p.a >= 0); b = ys.max(); s.ell(x+p.w//2, y, p.w*.38, 5, 'M2'); s.blit(grow(p, 'K0', 1), x-1, y-b-1)
    stand(20, 28, 426); stand(3, 356, 426)
    big = up(device(6)); g = grow(big, 'W5', 2); ys, xs = np.where(g.a >= 0); g = g.crop(xs.min(), ys.min(), np.ptp(xs)+1, np.ptp(ys)+1); gx, gy = 256-g.w//2, 432-g.h; s.blit(tint(g, 'K0'), gx+5, gy+6); s.blit(g, gx, gy)
    L = lettering(); s.blit(L, 259-L.w//2, 18)
    for x, y, z in ((120, 150, 6), (486, 140, 5), (372, 172, 4), (24, 262, 5), (324, 366, 6), (190, 412, 4), (128, 366, 4), (100, 232, 4)): s.line(x-z, y, x+z, y, 'W5'); s.line(x, y-z, x, y+z, 'W5'); s.rect(x-1, y-1, 3, 3, 'W5')
    m = np.ones((N, N)); m[20+L.h:, :] = .8
    a = bloom(rgb(s), .42, (2, 8, 20), m); a = glow(a, 256, 70, 300, 90, 'N0', .12)
    s2 = Pix(N, N)                                                      # words stay crisp, on top of the light
    def mid(t_, y, q, k, sp): w = sum(glyph(z).shape[1]*k+sp*k for z in t_)-sp*k; s2.text(256-w//2+k, y+k, t_, 'K0', scale=k, sp=sp); s2.text(256-w//2, y, t_, q, scale=k, sp=sp)
    mid("BUY IT BROKEN. FIX IT UP. HAGGLE HARD.", 456, 'O5', 2, 1); mid("A RETRO HANDHELD SHOP SIM", 482, 'N1', 1, 3)
    b = rgb(s2); a[s2.a >= 0] = b[s2.a >= 0]
    e = np.minimum.reduce([yy, xx, N-1-yy, N-1-xx]); a[e < 5] = np.array(RGB[c('K0')])/255; a[(e >= 5) & (e < 7)] = np.array(RGB[c('N0')])/255
    return a

def logo_png():
    L = lettering(); P = 24; s = Pix(L.w+2*P, L.h+2*P); s.blit(L, P, P); a = rgb(s); on = s.a >= 0      # soft neon halo in the alpha channel
    halo = np.asarray(Image.fromarray((on*255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(6)), float)/255*.55
    top = np.linspace(0, 1, s.h)[:, None, None]; col = np.array(RGB[c('N1')])/255*(1-top)+np.array(RGB[c('N0')])/255*top
    out = np.dstack([np.where(on[..., None], a, np.broadcast_to(col, a.shape)), np.where(on, 1, halo)])
    Image.fromarray((np.clip(out, 0, 1)*255).round().astype(np.uint8), 'RGBA').resize((s.w*4, s.h*4), 0).save(os.path.join(OUT, 'logo.png'), optimize=True)

if __name__ == '__main__':
    OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), '..', 'docs', 'art'); os.makedirs(OUT, exist_ok=True)
    logo_png(); save(box(), 'box-art.png', 4); save(background(), 'background.png', 6)
