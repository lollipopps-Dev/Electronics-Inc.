"""Tiny pixel-art toolkit: every image is an array of master-palette indices (-1 = transparent)."""
import numpy as np, colorsys

_ramps = {
 'K': "0A0620 160C38 24134F",
 'P': "2E1A66 42248A 5A30AE 7A44D0 9C66E8 C09AF8 E0CCFF",
 'M': "5C1560 8E1F86 C42FA6 F04CC0 FF80D8 FFB8EC",
 'B': "14215E 1E3A92 2E62C8 3E96EC 62CCFA ACF0FF",
 'T': "0C4858 128088 20C0B0 78F0D0",
 'O': "7A2A3E C04A4C F47C4C FFB060 FFE080 FFF6C8",
 'G': "1C5A50 2E9468 62D078 B0F098",
 'R': "8C1C50 E03058 FF7888",
 'S': "6A3848 9A5850 C88468 ECB08C FFD8B8",
 'W': "3C3858 5C5880 8884AC B8B4D4 E4E0F4 FFFFFF",
 'D': "3A2038 5E3448 8C5450 B87C60",
 'F': "2C1C6E 43339A 7C67CC 9A84E4",      # floor tones
 'N': "FF5CCC 5CE8FF FFE86C 7CFFB0 B070FF FF9050",  # animated neon
}
NAMES, RGB = {}, []
for k, v in _ramps.items():
    for i, h in enumerate(v.split()):
        NAMES[f"{k}{i}"] = len(RGB)
        RGB.append(tuple(int(h[j:j+2], 16) for j in (0, 2, 4)))
NCOL = len(RGB)
INV = {v: k for k, v in NAMES.items()}

def c(n):
    return NAMES[n] if isinstance(n, str) else n

def gba(rgb):
    r, g, b = [min(31, int(round(x * 31 / 255))) for x in rgb]
    return r | g << 5 | b << 10

def location_rgb(loc):
    """Per-location recolour of the interior ramps: 0 neon downtown, 1 harbor, 2 maple hill, 3 mall, 4 frostpine."""
    out = []
    for i, (r, g, b) in enumerate(RGB):
        n = INV[i]
        if loc and n[0] in 'PFKM':
            h, s, v = colorsys.rgb_to_hsv(r/255, g/255, b/255)
            if loc == 1:
                if n[0] in 'PFK': h -= .115; s *= .92; v = min(1, v*1.03)
                else: h += .075; s *= .84
            elif loc == 3:
                if n[0] in 'PFK': h -= .235; s *= .72; v = min(1, v*.98)
                else: h += .02
            elif loc == 4:
                if n[0] in 'PFK': h -= .085; s *= .52; v = min(1, v*1.16)
                else: h -= .36; s *= .72
            else:
                if n[0] in 'PFK': h += .125; s *= .8; v *= .84 if n[0] == 'F' else 1
                else: h += .115; s *= .9
            r, g, b = [x*255 for x in colorsys.hsv_to_rgb(h % 1, min(1, s), v)]
        out.append((r, g, b))
    return out

BAYER = np.array([[0,8,2,10],[12,4,14,6],[3,11,1,9],[15,7,13,5]]) / 16.0

FONT5 = bytes.fromhex(
 "0000000000" "00005F0000" "0007000700" "147F147F14" "242A7F2A12" "2313086462" "3649562050" "0000070000"
 "001C224100" "0041221C00" "2A1C7F1C2A" "08083E0808" "0050300000" "0808080808" "0060600000" "2010080402"
 "3E5149453E" "00427F4000" "4261514946" "2141494D33" "1814127F10" "2745454539" "3C4A494930" "0171090503"
 "3649494936" "064949291E" "0036360000" "0056360000" "0008142241" "1414141414" "4122140800" "0201510906"
 "324979413E" "7E1111117E" "7F49494936" "3E41414122" "7F4141221C" "7F49494941" "7F09090901" "3E41415132"
 "7F0808087F" "00417F4100" "2040413F01" "7F08142241" "7F40404040" "7F0204027F" "7F0408107F" "3E4141413E"
 "7F09090906" "3E4151215E" "7F09192946" "4649494931" "01017F0101" "3F4040403F" "1F2040201F" "7F2018207F"
 "6314081463" "0304780403" "6151494543" "007F414100" "0204081020" "0041417F00" "0402010204" "4040404040"
 "0001020400" "2054545478" "7F48444438" "3844444420" "384444487F" "3854545418" "087E090102" "18A4A4A47C"
 "7F08040478" "00447D4000" "4080847D00" "7F10284400" "00417F4000" "7C04180478" "7C08040478" "3844444438"
 "FC24242418" "18242418FC" "7C08040408" "4854545420" "043F444020" "3C4040207C" "1C2040201C" "3C4030403C"
 "4428102844" "1CA0A0A07C" "4464544C44" "0008364100" "00007F0000" "0041360800" "0201020402")

# custom icon glyphs, codes 128+
ICONS = [
 # 0 star      1 empty star  2 heart
 ["...#...","..###..","#######",".#####.",".#####.","##...##","......."],
 ["...#...","..#.#..","##...##",".#...#.",".#.#.#.","##...##","......."],
 [".##.##.","#######","#######",".#####.","..###..","...#...","......."],
 # 3 up  4 down  5 left  6 right
 ["...#...","..###..",".#####.","#######","...#...","...#...","......."],
 ["...#...","...#...","#######",".#####.","..###..","...#...","......."],
 ["...#","..##",".###","####",".###","..##","...#"],
 ["#...","##..","###.","####","###.","##..","#..."],
 # 7 A button  8 B button  9 wrench  10 coin  11 clock 12 check 13 cross 14 note 15 box
 [".#####.","###.###","##.#.##","##...##","##.#.##","##.#.##",".#####."],
 [".#####.","##..###","##.#.##","##..###","##.#.##","##..###",".#####."],
 [".##....","##...#.","##..##.",".#####.","..###..",".##....","##....."],
 ["..###..",".#...#.","#..#..#","#..#..#","#..#..#",".#...#.","..###.."],
 [".#####.","#..#..#","#..#..#","#..##.#","#.....#","#.....#",".#####."],
 ["......#",".....##","#...##.","##.##..",".###...","..#....","......."],
 ["#...#","##.##",".###.","..#..",".###.","##.##","#...#"],
 ["..####","..#..#","..#..#","..#..#",".##.##","###.##",".#...."],
 ["#######","#..#..#","#..#..#","#######","#.....#","#.....#","#######"],
]

def glyph(ch):
    """-> 2D bool array, 8 rows, trimmed width"""
    o = ord(ch) if isinstance(ch, str) else ch
    if o >= 128:
        g = ICONS[o-128]
        a = np.zeros((8, len(g[0])), bool)
        for y, r in enumerate(g):
            for x, k in enumerate(r): a[y, x] = k == '#'
        return a
    if o == 32: return np.zeros((8, 3), bool)
    cols = FONT5[(o-32)*5:(o-32)*5+5]
    a = np.array([[(b >> y) & 1 for b in cols] for y in range(8)], bool)
    if not (48 <= o <= 57):
        used = np.where(a.any(0))[0]
        if len(used): a = a[:, used[0]:used[-1]+1]
    return a

class Pix:
    def __init__(s, w, h, fill=-1):
        s.w, s.h = w, h
        s.a = np.full((h, w), c(fill) if fill != -1 else -1, np.int16)
    def copy(s):
        n = Pix(s.w, s.h); n.a = s.a.copy(); return n
    def px(s, x, y, col):
        x, y = int(x), int(y)
        if 0 <= x < s.w and 0 <= y < s.h: s.a[y, x] = c(col)
    def rect(s, x, y, w, h, col):
        x, y, w, h = map(int, (x, y, w, h))
        s.a[max(0, y):max(0, y+h), max(0, x):max(0, x+w)] = c(col)
    def frame(s, x, y, w, h, col):
        s.rect(x, y, w, 1, col); s.rect(x, y+h-1, w, 1, col); s.rect(x, y, 1, h, col); s.rect(x+w-1, y, 1, h, col)
    def box(s, x, y, w, h, fill, edge='K1', hi=None, lo=None):
        """outlined, bevelled block"""
        s.rect(x, y, w, h, edge); s.rect(x+1, y+1, w-2, h-2, fill)
        if lo is not None: s.rect(x+1, y+h-2, w-2, 1, lo); s.rect(x+w-2, y+1, 1, h-2, lo)
        if hi is not None: s.rect(x+1, y+1, w-2, 1, hi); s.rect(x+1, y+1, 1, h-2, hi)
    def rbox(s, x, y, w, h, fill, edge='K1', r=1, hi=None, lo=None):
        t = Pix(w, h); t.box(0, 0, w, h, fill, edge, hi, lo)
        for i in range(r):
            for yy, xx in ((i, 0), (i, w-1), (h-1-i, 0), (h-1-i, w-1)):
                n = r-i
                if xx == 0: t.a[yy, :n] = -1; t.a[yy, n] = c(edge) if edge != -1 else -1
                else: t.a[yy, w-n:] = -1; t.a[yy, w-1-n] = c(edge) if edge != -1 else -1
        s.blit(t, x, y)
    def _mask(s, m, col):
        s.a[m] = c(col)
    def ell(s, cx, cy, rx, ry, col):
        yy, xx = np.mgrid[0:s.h, 0:s.w]
        if rx > 3.5: rx -= .3       # avoid single-pixel tips
        if ry > 2.5: ry -= .25
        s._mask(((xx-cx)/rx)**2 + ((yy-cy)/ry)**2 <= 1.0, col)
    def poly(s, pts, col):
        from PIL import Image, ImageDraw
        im = Image.new('1', (s.w, s.h)); ImageDraw.Draw(im).polygon([tuple(p) for p in pts], fill=1, outline=1)
        s._mask(np.array(im), col)
    def line(s, x0, y0, x1, y1, col, wd=1):
        n = int(max(abs(x1-x0), abs(y1-y0), 1))
        for i in range(n+1):
            x = round(x0+(x1-x0)*i/n); y = round(y0+(y1-y0)*i/n)
            s.rect(x, y, wd, wd, col)
    def grad(s, x, y, w, h, cols, dither=True):
        """vertical dithered gradient through colour list"""
        n = len(cols)-1
        for yy in range(max(0, y), min(s.h, y+h)):
            t = (yy-y)/max(1, h-1)*n; i = min(int(t), n-1); f = t-i
            for xx in range(max(0, x), min(s.w, x+w)):
                th = BAYER[yy & 3, xx & 3]*.9+.05 if dither else .5
                s.a[yy, xx] = c(cols[i+1] if f > th else cols[i])
    def blit(s, o, x, y):
        for yy in range(o.h):
            Y = y+yy
            if not 0 <= Y < s.h: continue
            x0 = max(0, -x); x1 = min(o.w, s.w-x)
            if x1 <= x0: continue
            r = o.a[yy, x0:x1]; m = r >= 0
            s.a[Y, x+x0:x+x1][m] = r[m]
    def text(s, x, y, t, col, sh=None, scale=1, sp=1):
        for ch in t:
            g = glyph(ch)
            if scale > 1: g = np.kron(g, np.ones((scale, scale), bool))
            ys, xs = np.where(g)
            if sh is not None:
                for yy, xx in zip(ys, xs): s.px(x+xx+1, y+yy+1, sh)
            for yy, xx in zip(ys, xs): s.px(x+xx, y+yy, col)
            x += g.shape[1]+sp*scale
        return x
    def outline(s, col, diag=False):
        m = s.a >= 0; p = np.pad(m, 1); n = np.zeros_like(p)
        for dy, dx in ((0,1),(0,-1),(1,0),(-1,0)) + (((1,1),(1,-1),(-1,1),(-1,-1)) if diag else ()):
            n |= np.roll(np.roll(p, dy, 0), dx, 1)
        n = n[1:-1, 1:-1] & ~m
        s.a[n] = c(col); return s
    def recolor(s, d):
        a = s.a.copy()
        for k, v in d.items(): a[s.a == c(k)] = c(v)
        n = Pix(s.w, s.h); n.a = a; return n
    def crop(s, x, y, w, h):
        n = Pix(w, h); n.a = s.a[y:y+h, x:x+w].copy(); return n
    def flip(s):
        n = Pix(s.w, s.h); n.a = s.a[:, ::-1].copy(); return n
    def img(s, rgb=RGB, bg=(60, 60, 60)):
        from PIL import Image
        lut = np.array(list(rgb)+[bg], np.uint8)
        return Image.fromarray(lut[s.a], 'RGB')

def scale2x(a):
    """EPX upscale for chunky smooth lettering"""
    h, w = a.shape; p = np.pad(a, 1, constant_values=a.dtype.type(0)); o = np.zeros((h*2, w*2), a.dtype)
    for y in range(h):
        for x in range(w):
            P = p[y+1, x+1]; A = p[y, x+1]; D = p[y+2, x+1]; C = p[y+1, x]; B = p[y+1, x+2]
            o[2*y, 2*x] = A if C == A and C != D and A != B else P
            o[2*y, 2*x+1] = B if A == B and A != C and B != D else P
            o[2*y+1, 2*x] = C if D == C and D != B and C != A else P
            o[2*y+1, 2*x+1] = D if B == D and B != A and D != C else P
    return o
