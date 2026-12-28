"""Shop interior (with every upgrade tier) and full-screen scenes."""
from pix import *
from art_chars import device, DEV
import random

RW, RH = 320, 208

def mini(s, x, y, i, r):
    """tiny shelf handheld 6x8 / 9x6"""
    d = DEV[i % 12]; b = d[4]; sc = d[6][1]
    if d[3] in ('brick','slim','color','fold','duo'):
        s.rect(x, y-8, 6, 8, 'K1'); s.rect(x, y-8, 5, 8, b[1]); s.rect(x+1, y-7, 3, 3, sc); s.px(x+1, y-3, 'K1'); s.px(x+3, y-2, d[5]); s.px(x, y-8, b[2])
    else:
        s.rect(x, y-6, 10, 6, 'K1'); s.rect(x, y-6, 9, 5, b[1]); s.rect(x+3, y-5, 3, 3, sc); s.px(x+1, y-4, 'K1'); s.px(x+7, y-4, d[5]); s.rect(x, y-6, 9, 1, b[2])

def boxart(s, x, y, w, h, r):
    a = r.choice(['M','B','T','O','P','G']); n = {'M':(1,3,4),'B':(1,2,4),'T':(0,1,2),'O':(1,2,4),'P':(1,3,5),'G':(0,1,2)}[a]
    s.rect(x, y-h, w, h, f'{a}{n[0]}'); s.rect(x, y-h, w-1, h-1, f'{a}{n[1]}'); s.rect(x+1, y-h+1, w-3, max(1, h//2-1), f'{a}{n[2]}'); s.px(x+2, y-2, 'W5')

def base_room():
    s = Pix(RW, RH, 'P0'); r = random.Random(4)
    # back wall
    s.rect(0, 0, RW, 56, 'P1')
    for x in range(0, RW, 16):
        s.rect(x, 0, 1, 56, 'P0'); s.rect(x+1, 0, 1, 56, 'P2')
    s.grad(0, 0, RW, 14, ['K1','P0']); s.rect(0, 14, RW, 1, 'P2')
    s.rect(0, 43, RW, 13, 'K2'); s.rect(0, 42, RW, 1, 'P3')
    for x in range(4, RW, 16): s.frame(x, 45, 12, 8, 'P0')
    s.rect(0, 54, RW, 2, 'N0'); s.rect(0, 53, RW, 1, 'M1')
    # checker floor
    for ty in range(0, 10):
        for tx in range(RW//16):
            x, y = tx*16, 56+ty*16; d = (tx+ty) & 1
            s.rect(x, y, 16, 16, 'F2' if d else 'F0')
            s.rect(x, y, 16, 1, 'F3' if d else 'F1'); s.rect(x, y, 1, 16, 'F3' if d else 'F1')
            if d: s.line(x+4, y+9, x+9, y+4, 'F3'); s.line(x+8, y+10, x+10, y+8, 'F3')
            else: s.px(x+12, y+3, 'F1'); s.px(x+3, y+12, 'F1')
    # wall contact shadow
    for x in range(RW):
        s.px(x, 56, 'K2'); s.px(x, 57, 'K2')
        if x & 1: s.px(x, 58, 'K2')
        else: s.px(x, 59, 'K2')
    # window (transparent = skyline layer shows through)
    s.rbox(110, 18, 108, 34, 'K1', 'K0', 1); s.rect(111, 19, 106, 1, 'P4')
    s.rect(114, 22, 100, 24, -1)
    for x in (146, 180): s.rect(x, 22, 3, 24, 'K1'); s.rect(x, 22, 1, 24, 'P2')
    s.rect(108, 47, 112, 4, 'P3'); s.rect(108, 47, 112, 1, 'P5'); s.rect(108, 51, 112, 1, 'K1')
    # side walls & front wall
    for x in (0, RW-6): s.rect(x, 0, 6, RH, 'K1'); s.rect(x+(5 if x == 0 else 0), 0, 1, RH, 'P1')
    s.rect(0, RH-8, RW, 8, 'K1'); s.rect(0, RH-8, RW, 1, 'P2')
    s.rect(140, RH-8, 40, 8, 'F0'); s.rect(138, RH-8, 2, 8, 'N1'); s.rect(180, RH-8, 2, 8, 'N1'); s.rect(140, RH-3, 40, 3, 'M0')
    # welcome mat
    s.rbox(142, 184, 36, 13, 'M1', 'K1', 1); s.frame(144, 186, 32, 9, 'M3'); s.text(147, 187, "HELLO", 'M5')
    return s

# Each group: rect (x,y,w,h) , overhead rows (pixels from top that cover actors), draw fn(level)
def g_shelf(s, L, r):
    x, y, w, h = 8, 8, 96, 64
    s.rect(x, 70, w, 2, 'K2')
    if L == 0:
        s.box(x+4, 20, w-12, 50, 'D1', 'K1', 'D2', 'D0')
        for q in (33, 49, 65): s.rect(x+6, q, w-16, 3, 'D3'); s.rect(x+6, q+2, w-16, 1, 'D2')
        for q in (21, 36, 52): s.rect(x+6, q, w-16, 11 if q != 21 else 12, 'K1')
        for a, q in ((14,33),(30,33),(62,33),(18,49),(50,49),(26,65),(70,65)): mini(s, x+a, q, r.randrange(12), r)
        s.box(x+40, 56, 18, 9, 'O1', 'K1', 'O2'); s.rect(x+46, 56, 5, 9, 'O3')
        s.rect(x+20, 24, 14, 1, 'W1')
    else:
        tr = ('P2','P4') if L == 1 else (('B2','B4') if L == 2 else ('M2','N1'))
        s.box(x, 9, w, 61, 'K1', 'K0', tr[0]); s.rect(x+1, 10, w-2, 9, 'K1'); s.rect(x+1, 10, w-2, 1, tr[1]); s.rect(x+1, 18, w-2, 1, tr[0])
        s.text(x+(20 if L < 3 else 15), 11, "HANDHELDS" if L < 3 else "RARE*RETRO", 'N2' if L > 1 else 'W4')
        for k, q in enumerate((34, 51, 68)):
            s.rect(x+3, q-15 if k else 20, w-6, 14, 'P0' if L == 1 else ('B0' if L == 2 else 'M0'))
            if L >= 2:
                for a in range(x+3, x+w-3): 
                    if a & 1: s.px(a, (q-15 if k else 20)+1, 'N1' if L == 2 else 'N0')
                s.rect(x+3, q-15 if k else 20, w-6, 1, 'N1' if L == 2 else 'N0')
            s.rect(x+2, q-1, w-4, 2, tr[1]); s.rect(x+2, q+1, w-4, 1, 'K0')
            a = x+5
            while a < x+w-12:
                if r.random() < (.3 if L > 1 else .5): boxart(s, a, q-1, 8, 11, r); a += 9
                else: i = r.randrange(12); mini(s, a, q-1, i, r); a += 12 if DEV[i][3] not in ('brick','slim','color','fold','duo') else 8
        for a in (0, w//2-1, w-3): s.rect(x+a, 18, 3, 52, 'K0'); s.rect(x+a, 18, 1, 52, tr[0])
        if L == 3:
            for a in range(x+2, x+w-2, 6): s.rect(a, 8, 3, 2, ['N0','N1','N2','N3'][(a//6) % 4])

def g_bench(s, L, r):
    x = 224
    # pegboard
    s.box(x+4, 12, 80, 30, 'D2' if L < 2 else 'W0', 'K1', 'D3' if L < 2 else 'W1')
    for a in range(x+8, x+82, 4):
        for b in range(16, 40, 4): s.px(a, b, 'D1' if L < 2 else 'K2')
    tools = [(10,'R1'),(20,'O3'),(30,'B3')] + [(42,'T2'),(52,'M3')]*(L > 0) + [(62,'N2'),(72,'G2')]*(L > 1)
    for a, q in tools:
        s.rect(x+a, 18, 2, 9, 'W4'); s.rect(x+a-1, 26, 4, 9, q); s.px(x+a, 27, 'W5')
    # desk
    s.rect(x+2, 70, 84, 2, 'K2')
    top, fr, hi = [('D3','D1','S3'), ('P4','P1','P5'), ('W3','W0','W5'), ('T2','T0','T3')][L]
    s.rect(x+2, 44, 84, 13, 'K0'); s.rect(x+3, 45, 82, 10, top); s.rect(x+3, 45, 82, 1, hi); s.rect(x+3, 55, 82, 2, fr)
    s.rect(x+3, 57, 82, 12, 'K1'); s.rect(x+4, 57, 24, 12, fr); s.rect(x+60, 57, 24, 12, fr); s.rect(x+62, 60, 20, 3, 'K1'); s.rect(x+62, 65, 20, 3, 'K1'); s.rect(x+70, 61, 4, 1, 'W4'); s.rect(x+70, 66, 4, 1, 'W4')
    # stool
    s.ell(x+44, 63, 9, 4, 'K0'); s.ell(x+44, 62, 8, 3, 'M2'); s.rect(x+39, 60, 6, 1, 'M4')
    # lamp
    s.line(x+12, 46, x+9, 36, 'W2', 2); s.line(x+9, 36, x+18, 31, 'W2', 2); s.poly([(x+16,29),(x+24,33),(x+20,38),(x+14,34)], 'R1' if L < 2 else 'B3'); s.rect(x+17, 37, 5, 1, 'N2')
    s.ell(x+22, 49, 10, 3, 'O5' if L else 'O3')
    # pcb & parts
    s.box(x+34, 44, 18, 8, 'G1', 'K1', 'G2'); [s.rect(x+36+a*4, 46+(a & 1)*2, 2, 2, 'O4' if a & 1 else 'K1') for a in range(4)]
    s.rect(x+58, 47, 5, 3, 'O3'); s.rect(x+66, 49, 3, 2, 'B4')
    if L >= 1: s.box(x+70, 38, 13, 12, 'W1', 'K0', 'W3'); s.rect(x+72, 40, 6, 4, 'N3'); s.rect(x+72, 46, 2, 2, 'R1'); s.rect(x+76, 46, 2, 2, 'O4')
    if L >= 2: s.box(x+54, 30, 15, 17, 'K2', 'K0', 'W1'); s.rect(x+56, 32, 11, 8, 'B0'); s.line(x+56, 37, x+59, 34, 'N1'); s.line(x+59, 34, x+62, 38, 'N1'); s.line(x+62, 38, x+66, 35, 'N1'); s.rect(x+57, 43, 2, 2, 'O4'); s.rect(x+62, 43, 2, 2, 'M3')
    if L >= 3:
        s.line(x+48, 44, x+48, 22, 'W4', 2); s.line(x+36, 22, x+48, 22, 'W4', 2); s.box(x+32, 22, 7, 8, 'W5', 'K0'); s.rect(x+34, 30, 3, 3, 'N1'); s.rect(x+4, 43, 80, 1, 'N1')

def g_counter(s, L, r):
    x, y, w = 104, 88, 112
    top, hi, fr, fd, tm = [('D3','S3','D2','D1','D3'), ('P5','P6','P3','P2','M3'), ('B5','W5','B2','B1','N1'), ('M5','W5','K2','K1','N0')][L]
    s.rect(x+1, 96, w-2, 34, 'K0'); s.rect(x+2, 97, w-4, 13, top); s.rect(x+2, 97, w-4, 1, hi)
    s.rect(x+2, 108, w-4, 2, 'K1' if L else 'D1'); s.rect(x+2, 110, w-4, 18, fr); s.rect(x+2, 126, w-4, 2, 'K1')
    if L == 0:
        for a in range(x+2, x+w-4, 12): s.rect(a, 110, 1, 16, fd); s.line(a+3, 114, a+8, 114, fd); s.line(a+5, 121, a+9, 121, fd)
        s.rect(x+33, 112, 29, 12, 'O5'); s.frame(x+33, 112, 29, 12, 'D0'); s.text(x+36, 114, "OPEN", 'R1')
    else:
        for a in range(x+4, x+w-8, 21):
            s.box(a, 112, 20, 13, fd, 'K1', tm)
            if L == 1: s.rect(a+5, 115, 10, 7, 'P4'); s.rect(a+7, 117, 2, 2, 'K1'); s.rect(a+11, 117, 2, 2, 'M4')
            else:
                s.rect(a+1, 113, 18, 11, 'B0' if L == 2 else 'M0'); i = r.randrange(12); mini(s, a+3, 123, i, r)
                if DEV[i][3] in ('brick','slim','color','fold','duo'): mini(s, a+11, 123, r.choice([0,2,8]), r)
                s.line(a+14, 114, a+17, 114, 'W5')
        s.rect(x+2, 109, w-4, 1, tm)
    # cash register: drawer, sloped keypad, receipt printer, display on a pole
    X = x+72; bm, bl, bd, dk = [('W2','W3','W1','W1'), ('W3','W4','W2','W1'), ('W4','W5','W2','W1'), ('W0','W2','K2','M2')][L]
    s.rect(X-1, 107, 36, 2, 'K1' if L else 'D1')                                  # shadow on the counter
    s.box(X, 98, 34, 10, bd, 'K0', bm); s.rect(X+2, 100, 30, 6, bm); s.rect(X+2, 100, 30, 1, bl); s.rect(X+2, 105, 30, 1, bd)
    s.rect(X+12, 102, 10, 2, 'K0'); s.rect(X+12, 103, 10, 1, dk); s.rect(X+27, 102, 2, 2, 'O4'); s.px(X+28, 103, 'K0')    # drawer pull and lock
    s.poly([(X+3, 88), (X+30, 88), (X+32, 98), (X+1, 98)], 'K0'); s.poly([(X+4, 89), (X+29, 89), (X+31, 97), (X+2, 97)], bm); s.rect(X+4, 89, 26, 1, bl); s.rect(X+2, 97, 30, 1, bd)
    for j in range(3):
        for i in range(4): s.rect(X+5-j//2+i*4, 91+j*2, 3, 1, ('K1' if L < 3 else 'W5') if (i+j) % 4 else 'W0')
        s.rect(X+22, 91+j*2, 3, 1, ('B3','O4','O4')[j]); s.rect(X+26+j//2, 91+j*2, 3, 1, ('R1','R1','G2')[j])
    s.rect(X+5, 87, 9, 2, 'K0'); s.rect(X+6, 81, 7, 7, 'W5'); s.rect(X+6, 81, 1, 7, 'W4'); [s.rect(X+8, q, w_, 1, 'W2') for q, w_ in ((82, 4), (84, 3), (86, 4))]; s.px(X+7, 81, 'W3'); s.px(X+10, 81, 'W3')
    s.rect(X+23, 87, 3, 2, 'K0'); s.box(X+16, 80, 17, 8, 'K2', 'K0', bd); s.rect(X+18, 82, 13, 4, 'G0'); [s.rect(X+q, 83, 2, 2, 'N3') for q in (19, 22, 25, 28)]
    # bits on the counter
    s.box(x+10, 97, 16, 8, 'K2', 'K0', 'P3'); mini(s, x+13, 104, 6, r)
    if L >= 1: s.rect(x+52, 100, 8, 5, 'W5'); s.rect(x+52, 100, 8, 1, 'W3'); s.rect(x+54, 102, 5, 1, 'B3')
    if L >= 2: s.rect(x+36, 94, 6, 10, 'K0'); s.rect(x+37, 95, 4, 8, 'O4'); s.rect(x+37, 99, 4, 4, 'M3')

def cab(s, x, y, k):
    """arcade cabinet, 26w x 54h, bottom at y"""
    sd, md, hi, mq, name, scr = [('B0','B2','B4','N1','ZAP','B0'), ('M0','M2','M4','N0','KO!','M0'), ('O0','O2','O4','N2','GT','P0')][k]
    t = y-54
    s.rect(x, t+2, 26, 52, 'K0'); s.rect(x+1, t+3, 24, 50, md); s.rect(x+1, t+3, 2, 50, hi); s.rect(x+23, t+3, 2, 50, sd)
    s.rect(x+3, t+3, 20, 9, 'K1'); s.rect(x+3, t+3, 20, 8, mq); s.text(x+[5,6,8][k], t+4, name, 'K0')
    s.rect(x+3, t+12, 20, 18, 'K0'); s.rect(x+5, t+13, 16, 15, scr)
    if k == 0:
        for a in range(3):
            for b in range(2): s.rect(x+6+a*5, t+15+b*4, 3, 2, 'N3' if b else 'N0')
        s.rect(x+12, t+25, 3, 2, 'N1'); s.px(x+13, t+22, 'W5')
    elif k == 1:
        s.rect(x+5, t+25, 16, 3, 'P3'); s.rect(x+8, t+19, 3, 6, 'N1'); s.rect(x+14, t+18, 3, 7, 'N2'); s.rect(x+11, t+20, 3, 1, 'W5'); s.rect(x+6, t+14, 6, 1, 'R1'); s.rect(x+14, t+14, 6, 1, 'G2')
    else:
        s.rect(x+5, t+13, 16, 6, 'M3'); s.poly([(x+12,t+19),(x+14,t+19),(x+20,t+27),(x+6,t+27)], 'W1'); s.rect(x+13, t+21, 1, 2, 'W5'); s.rect(x+11, t+24, 5, 3, 'N5'); s.ell(x+13, t+16, 3, 2, 'N2')
    s.poly([(x+1,t+30),(x+24,t+30),(x+25,t+37),(x+0,t+37)], 'K2'); s.rect(x+1, t+30, 24, 1, hi)
    s.rect(x+6, t+30, 1, 4, 'W4'); s.rect(x+5, t+28, 3, 3, 'R1'); s.rect(x+13, t+33, 2, 2, 'O4'); s.rect(x+17, t+32, 2, 2, 'B4'); s.rect(x+21, t+33, 2, 2, 'M4')
    s.rect(x+0, t+37, 26, 1, 'K0'); s.rect(x+7, t+41, 12, 9, 'K1'); s.rect(x+9, t+43, 3, 4, 'R1'); s.rect(x+14, t+43, 3, 4, 'R1'); s.px(x+10, t+44, 'O5'); s.px(x+15, t+44, 'O5')

def g_arcade(s, L, r):
    x, y = 232, 104
    if L == 0:
        s.rect(x+14, 158, 56, 2, 'K2')
        for a, b, w, h in ((14,140,24,19),(40,136,28,23),(20,122,20,18)):
            s.box(x+a, b, w, h, 'D3', 'K0', 'S3', 'D2'); s.rect(x+a+w//2-2, b+1, 4, h-2, 'S3'); s.rect(x+a+3, b+h-6, 5, 2, 'D1')
        s.rect(x+44, 145, 14, 7, 'W4'); s.text(x+45, 145, "???", 'R1', sp=0)
        return
    s.rect(x+1, 158, 78, 2, 'K2')
    for k in range(min(L, 3)): cab(s, x+1+k*26, 158, k)
    if L < 3:
        px = x+1+L*26+6; s.ell(px+7, 156, 8, 3, 'K0'); s.ell(px+7, 155, 7, 3, 'M2'); s.rect(px+6, 148, 3, 6, 'W2'); s.ell(px+7, 147, 7, 3, 'K0'); s.ell(px+7, 146, 6, 2.5, 'M3'); s.rect(px+3, 145, 5, 1, 'M5')

def plant(s, x, y, big=0):
    s.rect(x+3, y-9, 12, 9, 'K0'); s.rect(x+4, y-9, 10, 8, 'M2'); s.rect(x+4, y-9, 10, 2, 'M4'); s.rect(x+12, y-7, 2, 6, 'M1')
    for (a, b, q) in ((0,-20,'T1'),(17,-19,'T1'),(4,-25-big,'T2'),(13,-26-big,'T1'),(8,-28-big,'T2'),(-1,-14,'T1'),(18,-13,'T2')):
        s.line(x+9, y-9, x+a, y+b, 'T0', 2); s.ell(x+a, y+b+2, 3, 4, 'K1'); s.ell(x+a, y+b+2, 2.2, 3.2, q); s.px(x+a, y+b, 'T3')

def g_lounge(s, L, r):
    x = 8
    if L == 0:
        s.rect(x+6, 166, 40, 2, 'K2'); s.box(x+8, 146, 26, 20, 'D3', 'K0', 'S3', 'D2'); s.rect(x+19, 147, 4, 18, 'S3'); s.box(x+12, 132, 18, 15, 'D2', 'K0', 'D3')
        s.line(x+52, 118, x+56, 160, 'D3', 2); s.poly([(x+52,158),(x+61,158),(x+64,167),(x+50,167)], 'W3'); s.line(x+53,160,x+52,166,'W1'); s.line(x+58,160,x+59,166,'W1')
        return
    # sofa
    sx = x+38 if L >= 3 else x+18
    s.rect(sx, 166, 42, 2, 'K2'); s.rbox(sx, 138, 42, 28, 'M2', 'K0', 2, 'M4', 'M1'); s.rect(sx+5, 141, 15, 10, 'M3'); s.rect(sx+22, 141, 15, 10, 'M3'); s.rect(sx+5, 141, 15, 1, 'M5'); s.rect(sx+22, 141, 15, 1, 'M5')
    s.rect(sx+4, 152, 34, 8, 'M4'); s.rect(sx+4, 152, 34, 1, 'M5'); s.rect(sx+20, 152, 1, 8, 'M1'); s.rect(sx+3, 160, 36, 1, 'K1'); s.rbox(sx, 148, 6, 18, 'M3', 'K0', 1, 'M5'); s.rbox(sx+36, 148, 6, 18, 'M3', 'K0', 1, 'M5')
    if L >= 2: # bear
        b = sx+14; s.ell(b+2, 141, 2.5, 2.5, 'D2'); s.ell(b+11, 141, 2.5, 2.5, 'D2'); s.ell(b+6.5, 151, 6, 6, 'K0'); s.ell(b+6.5, 151, 5, 5, 'S3'); s.ell(b+6.5, 144, 6, 5, 'K0'); s.ell(b+6.5, 144, 5, 4, 'S3'); s.px(b+5, 143, 'K0'); s.px(b+8, 143, 'K0'); s.rect(b+6, 145, 2, 1, 'D1'); s.rect(b+5, 149, 4, 3, 'S4')
    if L < 3: plant(s, x, 166)
    if L == 2: s.box(x+62, 112, 17, 26, 'K1', 'K0', 'M3'); s.rect(x+64, 115, 13, 13, 'M3'); s.ell(x+70, 122, 4, 4, 'N2'); s.rect(x+65, 130, 11, 2, 'N1'); s.rect(x+65, 134, 7, 1, 'W4')
    if L >= 3: # claw machine
        s.rect(x, 166, 36, 2, 'K2'); t = 108
        s.rect(x, t, 36, 58, 'K0'); s.rect(x+1, t+1, 34, 56, 'M3'); s.rect(x+1, t+1, 34, 1, 'M5')
        s.rect(x+3, t+2, 30, 9, 'M1'); s.text(x+7, t+3, "CLAW", 'N2')
        s.rect(x+3, t+12, 30, 26, 'B0'); s.rect(x+3, t+12, 30, 1, 'N1'); s.line(x+18, t+13, x+18, t+19, 'W3'); s.poly([(x+15,t+20),(x+21,t+20),(x+23,t+25),(x+18,t+22),(x+13,t+25)], 'W4')
        for a, b, q in ((6,34,'M4'),(12,35,'B4'),(18,34,'O4'),(24,35,'T3'),(29,34,'P5'),(9,30,'O3'),(21,30,'M5'),(27,30,'B5')): s.ell(x+a, t+b, 3.4, 3.4, 'K1'); s.ell(x+a, t+b, 2.6, 2.6, q); s.px(x+a-1, t+b, 'K0'); s.px(x+a+1, t+b, 'K0')
        s.line(x+5, t+15, x+9, t+13, 'W5'); s.line(x+5, t+19, x+12, t+13, 'B5')
        s.rect(x+2, t+39, 32, 5, 'P5'); s.rect(x+8, t+37, 1, 4, 'W5'); s.rect(x+7, t+36, 3, 2, 'R1'); s.rect(x+15, t+41, 3, 2, 'N2'); s.rect(x+4, t+47, 12, 8, 'K1'); s.text(x+20, t+47, "?", 'W5'); s.rect(x+28, t+48, 3, 5, 'O4')

def g_rug(s, L, r):
    if L == 0: return
    a, b, d = [('P2','P4','M4'), ('B1','B3','N1'), ('M1','M3','N2')][L-1]
    s.rbox(114, 146, 92, 34, a, 'K1', 3); s.rbox(117, 149, 86, 28, a, d, 2); s.rbox(121, 153, 78, 20, a, b, 2)
    cx = 160; s.rect(cx-9, 160, 6, 6, d) if 0 else None
    # d-pad + buttons motif
    s.rect(132, 161, 15, 5, d); s.rect(137, 156, 5, 15, d); s.ell(176, 165, 4, 4, d); s.ell(187, 160, 4, 4, d); s.rect(152, 162, 7, 3, b); s.rect(162, 162, 7, 3, b)

def g_sign(s, L, r):
    x, w = 104, 120
    if L == 0:
        s.box(x+6, 1, w-12, 16, 'D1', 'K0', 'D3', 'D0'); s.rect(x+8, 5, w-16, 1, 'D0'); s.rect(x+8, 12, w-16, 1, 'D0'); [s.rect(q, y, 2, 2, 'W3') for q in (x+8, x+w-10) for y in (3, 13)]
    else:
        n = ['N0','N1','N0'][L-1]; e = ['M1','B1','M1'][L-1]
        s.rbox(x+2, 0, w-4, 18, 'K0', e, 2); s.rbox(x+4, 1, w-8, 16, 'K1', n, 2)
        if L >= 2: s.rbox(x+6, 3, w-12, 12, 'K1', e, 2)
        if L == 3:
            for i, q in enumerate(range(x+6, x+w-7, 6)): s.rect(q, 0, 3, 2, ['N2','N1','N3'][i % 3]); s.rect(q, 16, 3, 2, ['N1','N3','N2'][i % 3])

def g_desk(s, L, r):
    # office PC (static), rect 112,40..72
    x = 114
    s.rect(x, 70, 38, 2, 'K2'); s.rect(x, 53, 38, 5, 'K0'); s.rect(x+1, 54, 36, 3, 'P5'); s.rect(x+1, 54, 36, 1, 'P6'); s.rect(x+1, 58, 36, 11, 'K1'); s.rect(x+1, 58, 10, 11, 'P3'); s.rect(x+27, 58, 10, 11, 'P3'); s.rect(x+29, 61, 6, 1, 'K1'); s.rect(x+29, 65, 6, 1, 'K1')
    s.box(x+9, 38, 20, 15, 'W4', 'K0', 'W5', 'W2'); s.rect(x+11, 40, 15, 10, 'K0'); s.rect(x+12, 41, 13, 8, 'B0'); s.rect(x+13, 42, 7, 1, 'N3'); s.rect(x+13, 44, 10, 1, 'N1'); s.rect(x+13, 46, 5, 1, 'N3'); s.rect(x+25, 51, 2, 1, 'G2')
    s.rect(x+13, 53, 12, 1, 'W2'); s.rect(x+10, 55, 14, 1, 'W5'); s.rect(x+27, 55, 2, 1, 'W5'); s.ell(x+19, 64, 6, 4, 'K0'); s.ell(x+19, 63, 5, 3, 'B2')

def g_tv(s, L, r):
    # demo station under the window: consoles on show
    x, y = 156, 70
    if L == 0: s.box(x+30, 56, 18, 14, 'D3', 'K0', 'S3', 'D2'); s.rect(x+37, 57, 4, 12, 'S3'); return
    s.rect(x, y, 64, 2, 'K2'); n = [None, 1, 2, 2][L]
    s.box(x, 58, 64, 12, 'P1' if L < 3 else 'K2', 'K0', 'P4' if L < 3 else 'N1', 'P0'); s.rect(x+4, 62, 26, 5, 'K1'); s.rect(x+34, 62, 26, 5, 'K1')
    for a in range(n):
        t = x+4+a*30+(14 if L == 1 else 0); s.box(t, 40, 26, 19, ('W1','W1')[a], 'K0', 'W3', 'W0'); s.rect(t+2, 42, 19, 14, 'K0'); s.rect(t+3, 43, 17, 12, ('B1','M1')[a])
        if a == 0: s.rect(t+3, 52, 17, 3, 'G2'); s.rect(t+7, 48, 3, 4, 'N0'); s.rect(t+14, 46, 4, 2, 'N2')
        else: s.rect(t+3, 51, 17, 4, 'P2'); s.poly([(t+11,46),(t+15,52),(t+7,52)], 'N1'); s.px(t+5, 45, 'W5'); s.px(t+17, 47, 'W5')
        s.rect(t+22, 44, 2, 2, 'R1'); s.rect(t+22, 48, 2, 2, 'W4')
    s.rect(x+7, 63, 18, 3, ('W3','W3','N0')[L-1]); s.rect(x+38, 63, 18, 3, ('K2','R1','N1')[L-1]); s.rect(x+9, 63, 4, 1, 'W5')
    if L == 3: s.rect(x, 57, 64, 1, 'N1'); s.rect(x+29, 34, 6, 24, 'K1'); [s.rect(x+30, 35+q*4, 4, 2, ('N0','N2','N3')[q % 3]) for q in range(5)]

def g_juke(s, L, r):
    x, b = 10, 199
    if L == 0: return
    s.rect(x, b, 28, 1, 'K2')
    if L == 1:
        s.box(x+4, b-14, 20, 14, 'D2', 'K0', 'D3', 'D1'); s.box(x+1, b-25, 26, 12, 'R1', 'K0', 'R2', 'R0'); s.ell(x+7, b-19, 4, 4, 'K1'); s.ell(x+20, b-19, 4, 4, 'K1'); s.px(x+7, b-19, 'W4'); s.px(x+20, b-19, 'W4'); s.rect(x+11, b-22, 6, 3, 'O4'); s.line(x+22, b-26, x+26, b-30, 'W4')
        return
    e = ('N2','N0')[L-2]; s.ell(x+14, b-19, 13.5, 13, 'K0'); s.rect(x, b-19, 28, 19, 'K0'); s.ell(x+14, b-19, 12.2, 11.6, e); s.rect(x+2, b-19, 24, 17, e); s.ell(x+14, b-19, 10, 9.4, ('O2','P2')[L-2]); s.rect(x+4, b-19, 20, 17, ('O2','P2')[L-2])
    s.ell(x+14, b-20, 7, 6.4, 'K1'); s.ell(x+14, b-20, 5, 4.6, 'W0'); s.ell(x+14, b-20, 2, 2, 'R1'); s.rect(x+6, b-12, 16, 3, 'W5'); [s.rect(x+6+q*3, b-11, 2, 1, 'K2') for q in range(5)]
    [s.rect(x+6+q*4, b-8, 3, 6, ('O4','R1','O4','R1','O4')[q] if L == 2 else ('N1','N0','N2','N3','N1')[q]) for q in range(4)]
    if L == 3: s.rect(x+1, b-18, 1, 16, 'N1'); s.rect(x+26, b-18, 1, 16, 'N1')

def g_case(s, L, r):
    """glass display case, 5 places of 18 px, floor line y 200"""
    x, y, w = 208, 172, 96
    s.rect(x, y+1, w, 27, 'K0'); s.rect(x+1, y+2, w-2, 2, 'P6'); s.rect(x+1, y+4, w-2, 1, 'P3'); s.rect(x+2, y+5, w-4, 17, 'K2'); s.rect(x+2, y+5, w-4, 1, 'N2')
    for i in range(5):
        a = x+3+i*18; s.rect(a, y+6, 17, 15, 'P0'); s.rect(a, y+19, 17, 2, 'P3'); s.rect(a, y+19, 17, 1, 'P4'); s.line(a+13, y+7, a+15, y+7, 'P3'); s.px(a+15, y+8, 'P3')
        if i: s.rect(a-1, y+5, 1, 17, 'P3')
    s.rect(x+1, y+22, w-2, 5, 'P2'); s.rect(x+1, y+22, w-2, 1, 'N0'); s.rect(x+42, y+24, 12, 2, 'O4')

GROUPS = [  # name, fn, rect, overhead-rows, levels
 ('shelf',   g_shelf,   (8, 8, 96, 64), 0, 4),
 ('bench',   g_bench,   (224, 8, 88, 64), 0, 4),
 ('counter', g_counter, (104, 80, 112, 56), 24, 4),
 ('sign',    g_sign,    (104, 0, 120, 24), 0, 4),
 ('arcade',  g_arcade,  (232, 104, 80, 56), 32, 4),
 ('lounge',  g_lounge,  (8, 104, 80, 64), 32, 4),
 ('rug',     g_rug,     (112, 144, 96, 40), 0, 4),
 ('desk',    g_desk,    (112, 32, 40, 40), 0, 1),
 ('tv',      g_tv,      (152, 32, 72, 40), 0, 4),
 ('juke',    g_juke,    (8, 168, 32, 32), 0, 4),
 ('case',    g_case,    (208, 168, 96, 32), 0, 1),
]

def room(levels=None):
    s = base_room()
    for i, (n, f, rc, hi, nl) in enumerate(GROUPS):
        f(s, (levels or [0]*len(GROUPS))[i] if nl > 1 else 0, random.Random(7+i))
    return s

# ------------------------------------------------------------------ skylines (256x64 loops)
def bld(s, x, w, h, base, body, edge, win, r, dens=.45, H=None):
    s.rect(x, base-h, w, h+4, body); s.rect(x, base-h, w, 1, edge); s.rect(x, base-h, 1, h, edge)
    for yy in range(base-h+3, base-1, 4):
        for xx in range(x+2, x+w-2, 4):
            if r.random() < dens: s.rect(xx, yy, 2, 2, r.choice(win))

def skyline(loc):
    s = Pix(256, 64); r = random.Random(loc+3)
    if loc == 0:
        x = 0
        while x < 250: w = r.randrange(12, 26); w = min(w, 256-x); bld(s, x, w, r.randrange(26, 54), 64, 'P0', 'P1', ['P3','M2'], r, .3); x += w
        x = 0
        while x < 250: w = r.randrange(16, 30); w = min(w, 256-x); bld(s, x, w, r.randrange(16, 38), 64, 'K1', 'P2', ['N0','N1','O4','N2'], r, .5); x += w+r.randrange(0, 6)
        for x, q in ((30,'N0'),(98,'N1'),(170,'N2'),(222,'N0')): s.rect(x, 30, 5, 18, 'K0'); [s.rect(x+1, 31+i*4, 3, 2, q) for i in range(4)]
    elif loc == 1:
        s.rect(0, 40, 256, 24, 'B1')
        for y in range(41, 64, 2):
            for i in range(9): s.rect(r.randrange(256), y, r.randrange(4, 14), 1, r.choice(['B2','B3','B4']))
        s.rect(0, 40, 256, 1, 'B4')
        cx, cy = 70, 28
        import math
        for a in range(0, 360, 3): s.px(cx+20*math.cos(math.radians(a)), cy+20*math.sin(math.radians(a)), 'N0' if a % 30 < 15 else 'M2')
        for a in range(0, 360, 45): s.line(cx, cy, cx+19*math.cos(math.radians(a)), cy+19*math.sin(math.radians(a)), 'M1'); s.rect(cx+20*math.cos(math.radians(a))-1, cy+20*math.sin(math.radians(a)), 4, 4, ['N1','N2'][a//45 % 2])
        s.line(cx, cy, cx-10, 50, 'P3', 2); s.line(cx, cy, cx+10, 50, 'P3', 2)
        s.rect(30, 48, 120, 4, 'D1'); s.rect(30, 48, 120, 1, 'D3'); [s.rect(x, 52, 2, 12, 'D0') for x in range(34, 150, 12)]
        for x in (100, 120): s.rect(x, 38, 14, 10, 'K2'); s.poly([(x-2,38),(x+7,31),(x+16,38)], 'R1'); s.rect(x+4, 42, 5, 4, 'O4')
        for x in (185, 225): s.poly([(x,42),(x+18,42),(x+14,47),(x+3,47)], 'W4'); s.poly([(x+8,24),(x+8,40),(x+17,40)], 'W5'); s.poly([(x+6,28),(x+6,40),(x-1,40)], 'M4')
    elif loc == 3:                             # mall concourse: glass roof, shop fronts, escalators
        s.rect(0, 26, 256, 38, 'P1'); s.rect(0, 26, 256, 2, 'W4'); s.rect(0, 28, 256, 1, 'P0')
        for x in range(0, 256, 32): s.line(x, 0, x+16, 25, 'W2'); s.line(x+32, 0, x+16, 25, 'W2'); s.rect(x, 26, 3, 38, 'W3'); s.rect(x+3, 26, 1, 38, 'P0')
        for i, x in enumerate(range(4, 256, 32)):
            q = ('N0','N1','N2','N3')[i % 4]; s.rect(x+1, 31, 26, 7, 'K1'); s.text(x+3, 31, ('TOYS','SHOE','TAPE','CAFE')[i % 4], q); s.rect(x+1, 39, 26, 25, ('M4','B4','O4','T3')[i % 4]); s.rect(x+13, 42, 7, 22, 'P1')
            for a in (4, 8, 22): s.rect(x+a, 46+a % 5, 3, 5, ('P2','M2','B2')[a % 3])
    elif loc == 4:                             # snowy peaks and pines
        import math
        for i in range(256):
            h = 34+13*abs(math.sin(i*math.pi*2/128))+5*abs(math.sin(i*math.pi*2/42.67+1)); s.rect(i, 64-h, 1, h, 'P2'); s.rect(i, 64-h, 1, 5+(i*7) % 4, 'W5'); s.rect(i, 69-h, 1, 2, 'B5')
        for i in range(256): h = 15+4*math.sin(i*math.pi*2/128+2); s.rect(i, 64-h, 1, h, 'W4'); s.px(i, 64-h, 'W5')
        for x in list(range(2, 250, 19)): s.rect(x+4, 52, 2, 8, 'D0'); s.poly([(x-1,55),(x+5,33+x % 7),(x+11,55)], 'T0'); s.poly([(x+2,44),(x+5,33+x % 7),(x+8,44)], 'W5'); s.line(x, 54, x+10, 54, 'W4')
        for x in (30, 150): s.rect(x, 46, 20, 14, 'D1'); s.poly([(x-3,46),(x+10,36),(x+23,46)], 'W5'); s.rect(x+4, 50, 4, 5, 'O4'); s.rect(x+12, 50, 4, 5, 'O4')
    else:
        for i in range(256):
            import math
            h = 24+8*math.sin(i*math.pi*2/128)+4*math.sin(i*math.pi*2/64+1); s.rect(i, 64-h, 1, h, 'P1'); s.px(i, 64-h, 'P2')
        for i in range(256):
            h = 14+5*math.sin(i*math.pi*2/256+2)+3*math.sin(i*math.pi*2/85.33); s.rect(i, 64-h, 1, h, 'G0'); s.px(i, 64-h, 'G1')
        for x in (14, 78, 140, 206):
            s.rect(x, 44, 22, 16, 'D1'); s.rect(x, 44, 1, 16, 'D2'); s.poly([(x-3,44),(x+11,33),(x+25,44)], 'R0'); s.line(x-3,44,x+11,33,'R1'); s.rect(x+3, 48, 5, 5, 'O4'); s.rect(x+13, 48, 5, 5, 'O4'); s.rect(x+16, 34, 3, 6, 'D0')
        for x in (4, 48, 60, 112, 126, 180, 192, 240): s.rect(x+4, 54, 2, 8, 'D0'); s.poly([(x,56),(x+5,38),(x+10,56)], 'T0'); s.poly([(x+2,50),(x+5,36),(x+8,50)], 'T1')
    return s

# ------------------------------------------------------------------ postcards 240x160
def shopfront(s, x, y, aw, r, name=False):
    """our store: 96w x 58h, bottom at y"""
    t = y-58
    s.rect(x, t, 96, 58, 'K0'); s.rect(x+1, t+1, 94, 56, 'P1'); s.rect(x+1, t+1, 94, 13, 'K1'); s.frame(x+3, t+2, 90, 11, aw[1])
    s.text(x+13, t+4, "FOR LEASE" if not name else "HANDHELDS", 'N2' if not name else 'N1', sp=2)
    s.rect(x+4, t+24, 60, 28, 'K0'); s.grad(x+5, t+25, 58, 26, ['M1','O2','O4'] if not name else ['P2','M3','M5']); s.rect(x+33, t+25, 2, 26, 'K0')
    for a in range(5): boxart(s, x+8+a*5, t+51, 5, 8+(a*3) % 5, r)
    for a in (40, 49, 56): s.rect(x+a, t+43, 5, 8, ('B3','M3','T2')[a % 3]); s.rect(x+a+1, t+44, 3, 3, 'K1')
    s.line(x+8, t+34, x+16, t+26, 'W5'); s.line(x+40, t+36, x+50, t+26, 'W5')
    s.rect(x+69, t+24, 21, 33, 'K0'); s.rect(x+71, t+26, 17, 31, 'P3'); s.rect(x+73, t+28, 13, 17, 'O3'); s.rect(x+73, t+28, 13, 1, 'O5'); s.rect(x+75, t+34, 9, 5, 'W5'); s.rect(x+84, t+48, 2, 3, 'O4')
    for a in range(0, 96, 8):
        s.rect(x+a, t+14, 8, 8, aw[0] if a//8 % 2 else 'W4'); s.rect(x+a+1, t+22, 6, 2, aw[0] if a//8 % 2 else 'W3')
    s.rect(x, t+14, 96, 1, 'W5'); s.rect(x+4, t+52, 60, 5, 'P0')

def postcard(loc):
    s = Pix(240, 160); r = random.Random(11+loc); import math
    if loc == 0:
        s.grad(0, 0, 240, 100, ['K0','K2','P1','P3','M2','M4'])
        for i in range(50): s.px(r.randrange(240), r.randrange(50), r.choice(['P4','W5','B4']))
        s.ell(172, 26, 16, 16, 'M5'); s.ell(170, 24, 13, 13, 'W5'); s.ell(176,30,4,3,'M5'); s.ell(166,20,3,2,'M5')
        for x, w, h in ((0,26,70),(26,18,88),(44,28,60),(150,22,72),(172,20,56),(190,28,84),(216,24,66),(72,30,92),(104,24,74),(126,26,64)): bld(s, x, w, h, 112, 'P1', 'P3', ['M3','P4','B3'], r, .35)
        for x, w, h in ((0,34,60),(36,30,44),(174,30,50),(206,34,62)): bld(s, x, w, h, 120, 'K1', 'P2', ['N1','N2','N0'], r, .5)
        for x, y, w, h, q, t in ((4,66,26,11,'N0','BAR'),(40,82,24,11,'N1','24H'),(208,64,29,11,'N2','KARA'),(178,78,24,11,'N0','GO!')): s.rect(x, y, w, h, 'K0'); s.frame(x, y, w, h, q); s.text(x+3, y+2, t, q)
        shopfront(s, 72, 124, ('M3','N0'), r)
        s.rect(0, 124, 240, 36, 'K2'); s.rect(0, 124, 240, 2, 'P4'); s.rect(0, 126, 240, 3, 'P1')
        for x in range(240):               # wet-street reflections
            for y in range(130, 160):
                q = s.a[max(60, 124-(y-129)*2), x]
                if q >= 0 and (y*3+x//5) % 4 == 0 or ((y & 1) and r.random() < .22): s.a[y, x] = q
    elif loc == 1:
        s.grad(0, 0, 240, 84, ['P1','P3','M3','O2','O3','O4'])
        s.ell(60, 72, 24, 24, 'O5'); [s.rect(34, y, 54, 1+(y-66)//7, 'O2') for y in range(68, 84, 5)]
        for x, y, w in ((110,16,50),(120,13,26),(10,24,36),(170,34,46),(180,31,20)): s.rect(x, y, w, 3, 'M4'); s.rect(x+4, y+3, w-10, 1, 'M2')
        s.grad(0, 84, 240, 44, ['O2','M2','P3','B2','B1'])
        for i in range(120): y = r.randrange(86, 126); s.rect(r.randrange(240), y, r.randrange(3, 12), 1, r.choice(['M4','B4','P5']))
        for y in range(85, 124, 2): w = 6+(y-85)//3+r.randrange(6); s.rect(60-w, y, w*2, 1, 'O4' if y % 4 else 'O5')
        cx, cy = 30, 66
        for a in range(0, 360, 2): s.rect(cx+34*math.cos(math.radians(a)), cy+34*math.sin(math.radians(a)), 2, 2, 'K2' if a % 20 < 10 else 'N0')
        for a in range(0, 360, 30): s.line(cx, cy, cx+33*math.cos(math.radians(a)), cy+33*math.sin(math.radians(a)), 'P2'); X = cx+34*math.cos(math.radians(a)); Y = cy+34*math.sin(math.radians(a)); s.rect(X-3, Y, 7, 6, 'K0'); s.rect(X-2, Y+1, 5, 4, ['N1','N2','N0'][a//30 % 3])
        s.line(cx, cy, cx-16, 124, 'K1', 3); s.line(cx, cy, cx+16, 124, 'K1', 3)
        shopfront(s, 122, 124, ('T2','N1'), r)
        for x in (112, 226): s.line(x, 124, x+3, 74, 'D1', 3); [s.poly([(x+4,74),(x+4+a,74+b),(x+4+a*.6,70+b*.3)], 'T1' if a < 0 else 'T0') for a, b in ((-18,8),(18,8),(-13,-8),(13,-8),(0,-13),(-19,0),(19,0))]
        for y in range(124, 160): s.rect(0, y, 240, 1, 'D2')
        for y in range(124, 160, 6): s.rect(0, y, 240, 1, 'D3'); s.rect(0, y+5, 240, 1, 'D0'); [s.rect(x+(y*7) % 40, y, 1, 6, 'D1') for x in range(-40, 240, 40)]
        for x in range(4, 112, 14): s.rect(x, 110, 3, 16, 'D0'); s.rect(x, 110, 1, 16, 'D3')
        s.rect(0, 113, 116, 2, 'D3'); s.rect(0, 119, 116, 1, 'D1')
        for x, y in ((90,40),(104,46),(150,24)): s.line(x-4, y-2, x, y, 'K2'); s.line(x, y, x+4, y-2, 'K2')
    elif loc == 3:
        s.grad(0, 0, 240, 44, ['B1','B3','B5']); s.rect(0, 40, 240, 84, 'P2')
        for x in range(-40, 260, 40): s.line(x, 42, x+40, 14, 'W4', 2); s.line(x+80, 42, x+40, 14, 'W3', 2)
        s.rect(0, 12, 240, 3, 'W4'); s.rect(0, 38, 240, 4, 'W5'); s.rect(0, 42, 240, 2, 'P4')
        for x, y, w in ((24,20,14),(150,24,18),(206,18,12)): s.rect(x, y, w, 2, 'W5'); s.rect(x+3, y-2, w-7, 2, 'W5')
        for i, x in enumerate((2, 36, 172, 206)):                                 # upper floor shops
            q = ('N0','N2','N1','N3')[i]; s.rect(x, 48, 32, 26, 'K1'); s.rect(x+2, 58, 28, 16, ('M4','O4','B4','T2')[i]); s.text(x+4, 49, ('TOYS','TAPE','CAFE','SHOE')[i], q); s.rect(x+12, 62, 7, 12, 'P1'); s.rect(x+4, 64, 5, 4, 'P2'); s.rect(x+22, 63, 5, 5, 'M2')
        s.rect(0, 74, 240, 5, 'W4'); s.rect(0, 74, 240, 1, 'W5'); s.rect(0, 78, 240, 1, 'P0'); [s.rect(x, 66, 1, 8, 'B5') for x in range(0, 240, 6)]; s.rect(0, 65, 240, 1, 'W5')
        for i, x in enumerate((-20, -20, 172, 206)):
            s.rect(x, 82, 30, 42, 'K1'); s.rect(x+2, 92, 26, 32, ('B4','M4','O3','B3')[i]); s.text(x+3, 83, ('GAP!','HATS','FOOD','ZEN')[i], ('N1','N0','N2','N3')[i]); s.rect(x+10, 102, 10, 22, 'P1'); s.rect(x+4, 106, 4, 9, 'P2'); s.rect(x+22, 104, 4, 11, 'M2')
        s.line(20, 128, 66, 78, 'K0', 7); s.line(20, 126, 66, 76, 'W3', 4); s.line(20, 122, 66, 72, 'K1', 2); [s.rect(22+q*4, 125-q*4, 3, 1, 'W5') for q in range(11)]
        shopfront(s, 72, 124, ('M3','N1'), r); s.grad(0, 124, 240, 36, ['W4','P5','P4'])
        for x in range(-60, 240, 30): s.line(x, 160, x+50, 124, 'P3')
        s.rect(0, 124, 240, 1, 'W5'); s.rect(0, 136, 240, 1, 'P3')
        for x in (2, 164): s.rect(x, 116, 9, 9, 'O1'); s.rect(x, 116, 9, 2, 'O3'); [s.ell(x+a, b, 4, 5, q) for a, b, q in ((1,111,'G1'),(7,110,'G0'),(4,106,'G2'))]
    elif loc == 4:
        s.grad(0, 0, 240, 100, ['K0','K2','B0','B1','P3','P5'])
        for i in range(80): s.px(r.randrange(240), r.randrange(60), r.choice(['W5','B5','P5']))
        for x in range(240):                                                       # aurora
            y = 26+9*math.sin(x/28)+4*math.sin(x/11)
            for k in range(26):
                if ((x+k) & 1) == 0 or k < 7: (BAYER[int(y+k) & 3, x & 3] > k/28) and s.px(x, y+k, 'G2' if k < 9 else ('T2' if k < 17 else 'P4'))
        for i in range(240): h = 62+17*abs(math.sin(i/31+.6))+6*abs(math.sin(i/9)); s.rect(i, 124-h, 1, h, 'P1'); s.rect(i, 124-h, 1, 9+(i*5) % 6, 'W5'); s.rect(i, 133-h+(i*5) % 6, 1, 2, 'B5')
        for i in range(240): h = 30+7*math.sin(i/30+1); s.rect(i, 124-h, 1, h, 'W4'); s.px(i, 124-h, 'W5')
        for x in (0, 18, 40, 172, 192, 214):
            y = 70+x % 11; s.rect(x+9, 114, 4, 11, 'D0')
            for k in range(4): w = 5+k*3; s.poly([(x+11-w,y+12+k*11),(x+11,y+k*10-2),(x+11+w,y+12+k*11)], 'T0' if k & 1 else 'T1'); s.line(x+12-w, y+12+k*11, x+10+w, y+12+k*11, 'W5'); s.line(x+11, y+k*10-1, x+7, y+5+k*10, 'W5')
        shopfront(s, 72, 124, ('B3','N1'), r); s.poly([(68,68),(74,58),(162,58),(172,68)], 'W5'); s.rect(68, 66, 104, 2, 'B5'); [s.poly([(x,82),(x+2,82),(x+1,86+x % 4)], 'W5') for x in range(73, 168, 7)]; s.rect(72, 80, 96, 2, 'W5'); s.rect(75, 68, 90, 11, 'K1'); s.frame(75, 68, 90, 11, 'N1'); s.text(85, 70, 'FOR LEASE', 'N2', sp=2)
        s.rect(0, 124, 240, 36, 'W5'); s.rect(0, 124, 240, 1, 'B5')
        for i in range(70): x = r.randrange(240); s.rect(x, r.randrange(127, 160), r.randrange(4, 16), 1, r.choice(['B5','W4','P6']))
        for x in range(152, 170, 6): s.rect(x, 128+(x % 4)*3, 3, 5, 'B4')
        s.rect(148, 112, 12, 12, 'W5') if 0 else None; s.ell(60, 117, 7, 7, 'W5'); s.ell(60, 107, 5, 5, 'W4'); s.rect(58, 106, 1, 1, 'K0'); s.rect(61, 106, 1, 1, 'K0'); s.rect(60, 108, 3, 1, 'O2'); s.rect(55, 111, 10, 2, 'R1'); s.rect(56, 99, 8, 4, 'K1'); s.rect(54, 103, 12, 1, 'K1')
    else:
        s.grad(0, 0, 240, 100, ['K1','B0','P1','P3','M2','O2','O3'])
        for i in range(70): s.px(r.randrange(240), r.randrange(56), r.choice(['W5','P5','B5']))
        s.ell(48, 28, 11, 11, 'O5'); s.ell(53, 25, 10, 10, 'B0')
        for i in range(240):
            h = 52+12*math.sin(i/34)+5*math.sin(i/13); s.rect(i, 124-h, 1, h, 'P1'); s.px(i, 124-h, 'P3')
        for i in range(240):
            h = 34+9*math.sin(i/27+2)+3*math.sin(i/9); s.rect(i, 124-h, 1, h, 'G0'); s.px(i, 124-h, 'G1')
        for x, y in ((8,92),(44,86),(196,88),(160,80),(218,98)):
            s.rect(x, y, 22, 18, 'D1'); s.poly([(x-3,y),(x+11,y-11),(x+25,y)], 'R0'); s.line(x-3, y, x+11, y-11, 'R1'); s.rect(x+4, y+5, 5, 5, 'O4'); s.rect(x+13, y+5, 5, 5, 'O4'); s.px(x+6, y+7, 'D1'); s.px(x+15, y+7, 'D1')
        for x in range(240): 
            y = 75+int(3*math.sin(x/60)); s.px(x, y, 'K0')
            if x % 12 == 5: s.rect(x, y+1, 2, 2, ['N2','N0','N1'][x//12 % 3])
        shopfront(s, 72, 124, ('O2','N5'), r)
        for x in (58, 170, 2, 222):
            s.rect(x+6, 108, 5, 17, 'D0')
            for a, b, q, rr in ((8,98,'O0',14),(6,95,'O1',12),(3,91,'O2',7),(12,99,'O2',5)): s.ell(x+a, b, rr, rr, q)
            for i in range(14): s.px(x+8+r.randrange(-11, 12), 96+r.randrange(-11, 12), 'O3')
        s.rect(0, 124, 240, 36, 'W0'); s.rect(0, 124, 240, 7, 'W2'); s.rect(0, 124, 240, 1, 'W4'); s.rect(0, 131, 240, 1, 'K1')
        for x in range(0, 240, 20): s.rect(x, 125, 1, 6, 'W1')
        for x in range(6, 240, 36): s.rect(x, 145, 20, 2, 'O4')
        for i in range(40): s.rect(r.randrange(240), r.randrange(126, 160), 2, 1, r.choice(['O2','O3','O1']))
    return s

def contract():
    """the landlord's desk: a lease to sign. Paper area 46..194 x 8..150"""
    s = Pix(240, 160); r = random.Random(5)
    s.rect(0, 0, 240, 160, 'D1')
    for y in range(0, 160, 20): s.rect(0, y, 240, 1, 'D2'); s.rect(0, y+19, 240, 1, 'D0'); [s.rect(r.randrange(240), y+r.randrange(3, 18), r.randrange(10, 40), 1, 'D2') for _ in range(7)]
    s.ell(120, 60, 118, 70, 'D2'); s.rect(38, 14, 164, 146, 'D0'); s.rect(42, 5, 160, 155, 'R0'); s.rect(42, 5, 160, 1, 'R2')            # blotter
    s.poly([(52,12),(200,16),(198,160),(50,160)], 'W2'); s.rect(46, 8, 148, 152, 'W5'); s.rect(46, 8, 148, 1, 'W4'); s.rect(193, 8, 1, 152, 'W3')
    s.rect(108, 3, 24, 9, 'K0'); s.rect(109, 4, 22, 7, 'W2'); s.rect(109, 4, 22, 2, 'W4'); s.rect(115, 1, 10, 4, 'W1')
    s.ell(19, 28, 14, 14, 'K0'); s.ell(19, 28, 12.5, 12.5, 'W4'); s.ell(19, 27, 9, 9, 'D0'); s.ell(17, 25, 4, 2, 'D2'); s.rect(31, 24, 6, 9, 'W4'); s.rect(32, 26, 3, 5, 'D1')      # coffee
    s.box(208, 20, 24, 14, 'K2', 'K0', 'W1'); s.rect(211, 23, 18, 8, 'R1'); s.rect(211, 23, 18, 2, 'R2')                                                               # ink pad
    s.rect(212, 60, 3, 22, 'O4'); s.ell(213, 57, 7, 7, 'K0'); s.ell(213, 57, 5.6, 5.6, 'O4'); s.ell(213, 57, 2.5, 2.5, 'D1'); s.rect(215, 74, 5, 3, 'O3'); s.rect(215, 79, 4, 2, 'O3'); s.rect(212, 60, 1, 22, 'O5')   # keys
    for i, (x, y) in enumerate(((6, 78), (10, 96))): s.rect(x, y, 26, 14, 'K0'); s.rect(x+1, y+1, 24, 12, ('G1','G0')[i]); s.frame(x+3, y+3, 20, 8, 'G2'); s.text(x+11, y+3, "$", 'G3')
    return s

def matview():
    """repair mat for taking things apart: device centred at (120,66), four part trays"""
    s = Pix(240, 160)
    s.rect(0, 0, 240, 160, 'T0')
    for x in range(0, 240, 8): s.rect(x, 0, 1, 160, 'G0')
    for y in range(0, 160, 8): s.rect(0, y, 240, 1, 'G0')
    for x in range(0, 240, 40): s.rect(x, 0, 1, 160, 'T1')
    for y in range(0, 160, 40): s.rect(0, y, 240, 1, 'T1')
    s.frame(2, 17, 236, 102, 'T1')
    for x in (4, 188):
        for y in (20, 69): s.rbox(x, y, 48, 47, 'K2', 'K0', 3, 'W1', 'K1'); s.rbox(x+3, y+3, 42, 41, 'P0', 'K1', 2)
    return s

def benchview():
    """repair close-up: tool mat with an open handheld PCB. PCB area 40..200 x 24..108"""
    s = Pix(240, 160); r = random.Random(9)
    s.rect(0, 0, 240, 160, 'K2')
    for x in range(0, 240, 12): s.rect(x, 0, 1, 160, 'P0')
    for y in range(0, 160, 12): s.rect(0, y, 240, 1, 'P0')
    s.frame(3, 19, 234, 100, 'P2')
    s.rbox(33, 21, 174, 92, 'W1', 'K0', 4, 'W3', 'W0'); s.rbox(38, 25, 164, 84, 'G0', 'K0', 2, 'G1')
    for i in range(34):
        x, y = 42+r.randrange(38)*4, 28+r.randrange(18)*4; q = r.choice(['G1','G1','T1'])
        a, b = r.randrange(2, 9)*4, r.randrange(1, 5)*4
        x2 = min(198, x+a); s.line(x, y, x2, y, q); s.line(x2, y, x2, min(105, y+b), q); s.rect(x-1, y-1, 2, 2, 'O3'); s.rect(x2-1, min(105, y+b)-1, 2, 2, 'O3')
    s.box(50, 33, 34, 26, 'K1', 'K0', 'W1'); s.text(55, 38, "EI-98", 'W2'); s.text(55, 48, "CPU", 'W1')
    for a in range(52, 82, 4): s.rect(a, 30, 2, 3, 'W4'); s.rect(a, 59, 2, 3, 'W4')
    s.box(160, 32, 32, 16, 'K1', 'K0', 'W1'); [s.rect(a, 29, 2, 3, 'W4') for a in range(162, 190, 4)]; [s.rect(a, 48, 2, 3, 'W4') for a in range(162, 190, 4)]; s.text(166, 36, "RAM", 'W2')
    for x, y, q in ((48,94,'B3'),(58,94,'B3'),(186,92,'O3'),(176,96,'O3')): s.ell(x, y, 4, 4, 'K0'); s.ell(x, y-1, 3.3, 3.3, q); s.px(x-1, y-3, 'W5')
    for x, y in ((42,29),(198,29),(42,105),(198,105)): s.ell(x, y, 3, 3, 'K0'); s.ell(x, y, 2, 2, 'W4'); s.px(x, y, 'K1')
    # tools on mat
    for x, q in ((9,'R1'),(18,'O3')): s.rect(x, 30, 3, 40, 'W4'); s.rect(x-1, 66, 5, 34, 'K0'); s.rect(x, 67, 3, 32, q); s.rect(x, 67, 1, 32, 'W5')
    s.line(218, 30, 224, 98, 'W4', 2); s.line(228, 30, 224, 98, 'W3', 2)
    return s

def counterview():
    """haggle backdrop: soft shop interior behind the customer"""
    s = Pix(240, 160); r = random.Random(21)
    s.grad(0, 0, 240, 112, ['K1','P0','P1','P2','M1'])
    for x0 in (4, 170):                       # shelves
        s.rect(x0, 26, 66, 86, 'K1'); s.rect(x0, 26, 66, 1, 'P3'); s.rect(x0, 26, 1, 86, 'P3')
        for y in (48, 70, 92):
            a = x0+3
            while a < x0+56: 
                w = r.randrange(6, 11); h = r.randrange(9, 16); q = r.choice(['P2','M1','B1','P3','M2','B2','T0']); s.rect(a, y-h, w, h, q); s.rect(a+1, y-h+1, w-2, 2, {'P2':'P3','M1':'M2','B1':'B2','P3':'P4','M2':'M3','B2':'B3','T0':'T1'}[q]); a += w+1
            s.rect(x0+1, y, 64, 2, 'P3'); s.rect(x0+1, y+2, 64, 1, 'K0')
    s.rbox(78, 24, 84, 60, 'K1', 'P3', 2); s.grad(81, 27, 78, 54, ['K0','K2','P1','M1','M2'])
    x = 81
    while x < 154: w = r.randrange(8, 14); bld(s, x, min(w, 159-x), r.randrange(14, 38), 81, 'K1', 'P1', ['N1','N2','N0'], r, .45); x += w
    s.rect(78, 84, 84, 3, 'P4'); s.rect(119, 27, 2, 54, 'K1')
    for x in range(0, 240, 20):
        y = 20+int(4*np.sin(x/18)); s.line(x, y, x+20, 20+int(4*np.sin((x+20)/18)), 'K0'); s.rect(x+9, y+1, 3, 4, ['N0','N1','N2'][x//20 % 3])
    # counter top + front
    s.rect(0, 100, 240, 60, 'K0'); s.grad(0, 101, 240, 15, ['P5','P4','P3']); s.rect(0, 101, 240, 1, 'W5'); s.rect(0, 116, 240, 2, 'N0'); s.rect(0, 118, 240, 42, 'K2')
    for i in range(40): x = r.randrange(240); s.rect(x, 103+r.randrange(12), r.randrange(3, 9), 1, 'P5')
    return s

# ------------------------------------------------------------------ title layers
def title_far():
    s = Pix(256, 160); r = random.Random(2)
    x = 0
    while x < 256: w = min(r.randrange(14, 26), 256-x); h = r.randrange(34, 74); bld(s, x, w, h, 140, 'P1', 'P2', ['P3','M2','P4'], r, .35); (r.random() < .4) and s.rect(x+w//2, 140-h-8, 1, 8, 'P2'); x += w
    s.rect(0, 140, 256, 20, 'P1'); return s

def title_near():
    s = Pix(256, 160); r = random.Random(8); x = 0
    while x < 256:
        w = min(r.randrange(22, 36), 256-x); h = r.randrange(26, 52); bld(s, x, w, h, 150, 'K1', 'P2', ['N1','N2','N0','O4','P2'], r, .5)
        if r.random() < .6 and w > 20: s.rect(x+4, 150-h-9, 12, 9, 'K1'); s.rect(x+4, 150-h-9, 12, 1, 'P2'); s.rect(x+6, 150-h, 1, 3, 'P2')
        x += w
    for x, y, t, q in ((8,112,'ARCADE','N0'),(92,106,'RAMEN','N2'),(180,110,'VIDEO','N1')): w = 6*len(t)+5; s.rect(x, y, w, 12, 'K0'); s.frame(x, y, w, 12, q); s.text(x+3, y+3, t, q)
    s.rect(0, 150, 256, 10, 'K1'); return s

def title_front():
    s = Pix(256, 160); r = random.Random(3)
    s.rect(0, 146, 256, 14, 'K0'); s.rect(0, 146, 256, 1, 'P4'); s.rect(0, 148, 256, 1, 'P1')
    shopfront(s, 72, 146, ('M3','N0'), r, True)
    for x in (30, 200):
        s.rect(x, 92, 2, 54, 'K0'); s.rect(x-1, 90, 14 if x < 100 else 4, 2, 'K0'); q = x+9 if x < 100 else x-9; s.rect(q-8 if x > 100 else x, 90, 10, 2, 'K0'); s.rect(q-2, 92, 6, 3, 'N2')
    for x in (174, 186): s.ell(x, 137, 6, 5, 'T0'); s.ell(x-1, 136, 5, 4, 'T1'); s.rect(x-4, 140, 8, 6, 'M1')
    for i in range(40): x = r.randrange(250); s.rect(x, r.randrange(150, 160), r.randrange(4, 12), 1, r.choice(['M2','B2','P3','M3']))
    return s

def logo():
    """ELECTRONICS INC. chunky neon lettering, 240x56 cut into 64x32 sprites"""
    s = Pix(256, 64)
    def word(t, cx, y, cols, rounds):
        a = []
        for ch in t: g = glyph(ch).astype(np.uint8); g = g[:, :]; a += [g, np.zeros((8, 1), np.uint8)]
        b = np.concatenate(a[:-1], 1); b = np.pad(b, 1)
        big = scale2x(b) if rounds == 2 else np.kron(b, np.ones((3, 3), np.uint8))
        if rounds == 3:
            q = big.copy(); H, W = q.shape   # soften convex corners
            for yy in range(1, H-1):
                for xx in range(1, W-1):
                    if q[yy, xx]:
                        up, dn, lf, rt = q[yy-1, xx], q[yy+1, xx], q[yy, xx-1], q[yy, xx+1]
                        if up+dn+lf+rt == 2 and not (up and dn) and not (lf and rt): big[yy, xx] = 0
        h, w = big.shape; x0 = cx-w//2; t2 = Pix(256, 64); n = len(cols)
        for yy in range(h):
            for xx in range(w):
                if big[yy, xx]: t2.px(x0+xx, y+yy, cols[min(n-1, max(0, (yy-3)*n//(h-8)))])
        return t2
    w1 = word("ELECTRONICS", 124, 2, ['W5','M5','M5','M4','M4','M3','M3','M2'], 3)
    sh = w1.copy(); sh.a[sh.a >= 0] = c('K0'); 
    e = w1.copy().outline('K0', True); e.outline('N1'); e.outline('B1', True)
    for d in (3, 2): t = e.copy(); t.a[t.a >= 0] = c('K1'); s.blit(t, d-1, d)
    s.blit(e, 0, 0)
    w2 = word("INC.", 124, 33, ['W5','O5','O4','O4','O3','O2'], 2); e2 = w2.copy().outline('K0', True); e2.outline('N0')
    t = e2.copy(); t.a[t.a >= 0] = c('K1'); s.blit(t, 2, 2); s.blit(e2, 0, 0)
    for x in (30, 160): s.rect(x, 42, 58, 1, 'N1'); s.rect(x+6, 45, 46, 1, 'N0')
    return s
