"""Characters (walk sprites + portraits) and handheld consoles, all drawn from parameters."""
from pix import *

# name, skin(mid,dark), hair(dark,mid,light), style, shirt(dark,mid,light), top, extras, eye, pants
SK = {'a': ('S4','S3','S2'), 'b': ('S3','S2','S1'), 'c': ('S2','S1','S0'), 'd': ('S1','S0','D0')}
CH = [
 # ---- playable owners
 dict(n='MAX',    sk='a', hair=('B0','B1','B3'), st='spiky', sh=('M1','M3','M4'), top='hoodie', ex=[], eye='B2', pants='B0'),
 dict(n='NOVA',   sk='b', hair=('M0','M2','M4'), st='long',  sh=('B1','B3','B5'), top='jacket', ex=[], eye='M2', pants='K2'),
 dict(n='REMY',   sk='c', hair=('K0','K2','P2'), st='afro',  sh=('O1','O3','O4'), top='tee', ex=[], eye='D1', pants='B1'),
 dict(n='SAGE',   sk='a', hair=('G0','G1','G2'), st='bob',   sh=('P1','P3','P5'), top='hoodie', ex=['glasses'], eye='G1', pants='W0'),
 # ---- customers
 dict(n='RIO',    sk='b', hair=('D0','D1','D2'), st='cap',   sh=('T0','T2','T3'), top='tee', ex=[], eye='D1', pants='B1', hat=('R0','R1','R2')),
 dict(n='VEX',    sk='a', hair=('M1','M3','M4'), st='mohawk',sh=('K0','K2','P1'), top='jacket', ex=[], eye='R1', pants='K2'),
 dict(n='HAROLD', sk='a', hair=('W2','W3','W4'), st='bald',  sh=('D1','D3','S3'), top='tie', ex=['glasses','beard'], eye='B1', pants='D1'),
 dict(n='ODETTE', sk='b', hair=('W1','W3','W4'), st='bun',   sh=('M0','M2','M4'), top='pearls', ex=['glasses'], eye='P1', pants='M0'),
 dict(n='KENJI',  sk='a', hair=('K0','K2','P1'), st='short', sh=('B0','B2','B3'), top='tie', ex=[], eye='K1', pants='K2'),
 dict(n='LUX',    sk='c', hair=('P2','P4','P5'), st='long',  sh=('M1','M4','M5'), top='tee', ex=['phones'], eye='P3', pants='P1'),
 dict(n='BYTE',   sk='d', hair=('O1','O3','O4'), st='afro',  sh=('G0','G2','G3'), top='hoodie', ex=['glasses'], eye='O2', pants='K2'),
 dict(n='FINN',   sk='a', hair=('O1','O2','O3'), st='beanie',sh=('W1','W3','W4'), top='tee', ex=['freckles'], eye='G1', pants='D1', hat=('T0','T1','T2')),
]

def portrait(p):
    W, H = 64, 96
    s = Pix(W, H); sk, skd, skx = SK[p['sk']]; hd, hm, hl = p['hair']; sd, sm, sl = p['sh']; st = p['st']
    # back hair
    if st == 'long':
        s.poly([(12,34),(52,34),(58,84),(48,90),(16,90),(6,84)], hd); s.line(10,60,9,82,hm,2); s.line(53,60,55,82,hm,2)
    if st == 'bob': s.poly([(10,34),(54,34),(56,62),(48,67),(16,67),(8,62)], hd)
    if st == 'afro': s.ell(32,30,28,25,hd); s.ell(32,28,26,23,hm)
    if st == 'bun': s.ell(32,10,10,9,hd); s.ell(31,9,8,7,hm); s.ell(29,6,3,2,hl)
    # body
    body = [(3,96),(5,80),(12,72),(24,67),(40,67),(52,72),(59,80),(61,96)]
    s.poly(body, sm)
    s.poly([(3,96),(5,80),(12,73),(14,96)], sd); s.poly([(50,96),(51,80),(54,74),(59,80),(61,96)], sd)
    s.line(14,73,24,69,sl); s.line(40,69,50,73,sl)
    s.rect(26,54,12,16,skd); s.rect(28,60,9,12,skd)
    s.poly([(25,67),(39,67),(32,76)], sk)
    top = p['top']
    if top == 'hoodie':
        s.poly([(16,70),(25,63),(27,72),(32,78),(24,80)], sl); s.poly([(48,70),(39,63),(37,72),(32,78),(40,80)], sl)
        s.line(27,79,27,89,'W5'); s.line(37,79,37,89,'W5'); s.line(20,80,30,81,sd); s.line(34,81,44,80,sd)
    elif top == 'jacket':
        s.poly([(24,67),(40,67),(38,96),(26,96)], 'W4'); s.rect(26,84,12,3,'M3'); s.poly([(25,67),(39,67),(32,74)], sk)
        s.poly([(22,66),(26,68),(28,96),(16,96),(14,74)], sm); s.poly([(42,66),(38,68),(36,96),(48,96),(50,74)], sm)
        s.line(26,70,28,95,sl); s.line(38,70,36,95,sl); s.poly([(20,69),(25,66),(24,80)], sl); s.poly([(44,69),(39,66),(40,80)], sl)
        for q in ((12,82),(12,87),(52,84)): s.rect(*q,2,2,'O4')
    elif top == 'tie':
        s.poly([(22,67),(42,67),(37,96),(27,96)], 'W5'); s.poly([(26,66),(32,72),(24,78),(21,68)], 'W4'); s.poly([(38,66),(32,72),(40,78),(43,68)], 'W4')
        s.poly([(30,72),(34,72),(36,92),(32,96),(28,92)], 'R1'); s.line(30,80,35,84,'R0'); s.line(29,88,35,92,'R0')
        s.line(22,68,27,95,sl); s.line(42,68,37,95,sl)
    elif top == 'pearls':
        s.poly([(22,67),(42,67),(32,82)], sk)
        for i in range(9): s.rect(22+i*2.4, 69+int(7*(1-((i-4)/4)**2)), 2, 2, 'W5')
    else:
        s.line(24,68,32,75,sl); s.line(40,68,32,75,sl); s.line(24,69,32,76,sl); s.line(40,69,32,76,sl)
        s.rect(21,84,22,8,sd); s.text(24,84,"1UP",sl)
    # ears + head
    s.ell(13,42,4,5,skd); s.ell(51,42,4,5,skd); s.rect(12,40,2,3,sk); s.rect(50,40,2,3,sk)
    s.ell(32,38,19,21,sk); s.poly([(15,44),(49,44),(42,58),(35,61),(29,61),(22,58)], sk)
    yy, xx = np.mgrid[0:H, 0:W]
    m = (s.a == c(sk)) & (yy > 28) & (yy < 63) & (((xx-35)/18.)**2+((yy-37)/21.)**2 > 1); s.a[m] = c(skd)
    s.rect(17,49,5,3,'S2' if p['sk'] in 'cd' else 'R2'); s.rect(42,49,5,3,'S2' if p['sk'] in 'cd' else 'R2')
    if 'freckles' in p['ex']:
        for q in ((18,47),(21,48),(43,48),(46,47),(20,51),(44,51)): s.px(*q,'S2')
    s.rect(31,48,3,1,skd); s.px(33,47,skd)
    if 'beard' in p['ex']:
        s.poly([(14,46),(20,50),(26,52),(38,52),(44,50),(50,46),(46,60),(36,69),(28,69),(18,60)], hm); s.ell(32,55,6,3,sk); s.poly([(22,51),(32,48),(42,51),(32,54)], hl)
        s.line(24,60,28,67,hd); s.line(40,60,36,67,hd)
    # front hair
    if st == 'spiky':
        s.poly([(11,38),(9,24),(4,22),(12,16),(8,8),(20,10),(24,1),(32,8),(43,2),(45,11),(56,9),(52,19),(59,25),(53,28),(53,38),(48,30),(44,24),(38,31),(34,23),(27,31),(23,24),(17,32)], hm)
        s.line(20,14,27,7,hl,2); s.line(36,10,42,6,hl,2); s.line(14,20,20,15,hl); s.line(12,30,15,37,hd,2); s.line(50,29,52,36,hd,2)
    elif st in ('long','bob'):
        s.poly([(10,44),(9,26),(16,12),(28,7),(42,8),(52,17),(55,30),(54,46),(50,44),(48,30),(42,22),(34,19),(28,26),(18,31),(15,44)], hm)
        s.line(20,16,30,11,hl,2); s.line(17,20,21,16,hl); s.line(44,13,49,20,hl,2); s.line(28,25,35,19,hd); s.line(18,31,27,26,hd)
        if st == 'bob': s.poly([(8,40),(14,40),(16,60),(10,62)], hm); s.poly([(50,40),(56,40),(54,62),(48,60)], hm)
        else: s.poly([(8,42),(14,42),(13,72),(8,80)], hm); s.poly([(50,42),(56,42),(57,80),(51,72)], hm); s.line(11,46,10,66,hl)
    elif st == 'afro':
        s.poly([(10,36),(12,20),(24,10),(40,10),(52,20),(54,36),(49,34),(45,25),(36,21),(26,21),(19,25),(15,34)], hm)
        for q in ((16,14),(24,8),(34,6),(44,11),(12,24),(50,22),(20,19),(32,14),(41,17)): s.ell(*q,2,1.6,hl)
    elif st == 'mohawk':
        s.poly([(14,34),(17,20),(26,15),(38,15),(47,20),(50,34),(46,28),(38,20),(26,20),(18,28)], skd)
        s.poly([(25,24),(20,6),(26,9),(28,0),(33,6),(38,0),(40,9),(45,6),(39,24),(32,28)], hm); s.line(28,8,29,20,hl,2); s.line(37,7,35,20,hl); s.line(25,12,27,22,hd)
        for q in (45,49): s.rect(50,q,2,2,'O4')
    elif st == 'bald':
        s.poly([(11,46),(11,30),(15,26),(17,34),(15,46)], hm); s.poly([(53,46),(53,30),(49,26),(47,34),(49,46)], hm); s.ell(25,24,5,3,'W5' if p['sk']=='a' else 'S4')
    elif st == 'bun':
        s.poly([(11,42),(11,26),(18,15),(32,12),(46,15),(53,26),(53,42),(48,32),(42,24),(32,20),(22,24),(16,32)], hm); s.line(20,18,31,15,hl,2); s.line(36,15,44,18,hl); s.line(32,20,32,14,hd)
    elif st == 'short':
        s.poly([(11,40),(10,22),(18,11),(34,7),(48,12),(54,24),(53,40),(49,30),(46,24),(36,26),(22,20),(16,28),(15,38)], hm); s.line(20,14,34,10,hl,2); s.line(22,20,36,25,hd)
    elif st in ('cap','beanie'):
        a, b, d = p['hat']
        s.poly([(11,44),(11,28),(53,28),(53,44),(49,38),(48,30),(16,30),(15,38)], hm)
        s.poly([(20,30),(26,38),(30,30)], hm); s.poly([(31,30),(37,36),(43,30)], hm)
        s.poly([(10,28),(12,16),(20,8),(32,5),(44,8),(52,16),(54,28)], b); s.line(18,13,28,8,d,2)
        if st == 'cap':
            s.line(32,5,32,27,a); s.ell(32,17,7,6,'W5'); s.text(30,14,"G",a); s.poly([(8,27),(56,27),(60,32),(54,35),(10,35),(4,32)], a); s.line(10,28,54,28,d)
        else:
            for x in range(14,52,5): s.line(x,24,32+(x-32)*.3,7,a)
            s.rect(9,23,46,9,d); [s.rect(x,24,1,7,b) for x in range(11,54,3)]; s.ell(32,4,5,4,'W5')
    if 'phones' in p['ex']:
        for i in range(3): s.a[(np.abs(((xx-32)/(24.-i))**2+((yy-36)/(31.-i))**2-1) < .06) & (yy < 36)] = c('W4' if i else 'B4')
        for x in (5,49): s.rbox(x,34,10,16,'B3','K1',2,'B5','B1')
    # neon rim light
    o = s.a >= 0; r = np.pad(o, 1)
    rim = o & ~(r[1:-1, 2:]) & (yy > 6); s.a[rim] = c('M4')
    s.outline('K0')
    return s

def face(p, mood):
    """32x32 overlay at (16,28) on the portrait: 0 neutral 1 happy 2 angry 3 talk 4 blink"""
    s = Pix(32, 32); sk = SK[p['sk']][0]; e = c(p['eye']); hd = p['hair'][0]
    for i, x in enumerate((3, 21)):
        s.rect(x-1, 9, 10, 10, sk)
        if mood == 1:
            s.line(x, 14, x+3, 11, 'K0', 1); s.line(x+4, 11, x+7, 14, 'K0', 1); s.line(x, 15, x+3, 12, 'K0'); s.line(x+4, 12, x+7, 15, 'K0')
        elif mood == 4:
            s.rect(x, 14, 8, 2, 'K0'); s.px(x if i == 0 else x+7, 13, 'K0')
        else:
            s.rect(x+1, 9, 6, 9, 'W5'); s.rect(x, 10, 8, 7, 'W5'); s.rect(x, 9, 8, 2, 'K0'); s.px(x if i == 0 else x+7, 11, 'K0')
            s.rect(x+2, 11, 4, 7, e); s.rect(x+3, 12, 2, 5, 'K0'); s.rect(x+2, 11, 2, 2, 'W5'); s.px(x+5, 16, 'W4')
        if mood == 2:
            s.rect(x-1, 8, 10, 3, sk); s.line(x-1 if i == 0 else x+8, 6, x+7 if i == 0 else x, 10, hd, 2)
        else: s.line(x, 6 if mood != 1 else 5, x+7, 6 if mood != 1 else 5, hd); 
    if 'glasses' in p['ex']:
        for x in (1, 19): s.frame(x, 7, 12, 13, 'K1'); s.px(x, 7, -1); s.px(x+11, 7, -1); s.px(x, 19, -1); s.px(x+11, 19, -1); s.line(x+8, 9, x+10, 11, 'W5')
        s.rect(13, 12, 6, 1, 'K1')
    my = 25
    if mood == 1: s.rect(11, my, 10, 1, 'K0'); s.rect(12, my+1, 8, 3, 'R0'); s.rect(13, my+4, 6, 1, 'R0'); s.rect(12, my+1, 8, 1, 'W5'); s.rect(14, my+3, 4, 1, 'R2')
    elif mood == 2: s.line(12, my+3, 15, my+1, 'K0'); s.line(16, my+1, 19, my+3, 'K0'); s.rect(14, my+1, 4, 1, 'K0')
    elif mood == 3: s.rect(13, my, 6, 1, 'K0'); s.rect(13, my+1, 6, 3, 'R0'); s.rect(14, my+4, 4, 1, 'K0')
    else: s.rect(13, my+1, 6, 1, 'K0'); s.px(12, my, 'K0'); s.px(19, my, 'K0')
    return s

def walker(p, d, f):
    """16x32 chibi. d: 0 down 1 up 2 right; f: 0 stand, 1/2 step"""
    s = Pix(16, 32); sk, skd, _ = SK[p['sk']]; hd, hm, hl = p['hair']; sd, sm, sl = p['sh']; st = p['st']; pt = p['pants']
    b = 1 if f else 0; y = 7+b           # head top
    hat = p.get('hat')
    # legs
    if d == 2:
        if f == 0: s.rect(6,25,4,4,pt); s.rect(6,29,5,2,'W4')
        elif f == 1: s.rect(4,25,3,3,pt); s.rect(9,25,3,3,pt); s.rect(3,28,3,2,'W3'); s.rect(9,28,4,2,'W4')
        else: s.rect(6,25,4,3,pt); s.rect(5,28,3,2,'W3'); s.rect(8,28,3,2,'W4')
    else:
        l, r = (29, 29) if f == 0 else ((30, 27) if f == 1 else (27, 30))
        s.rect(4,25,3,l-25,pt); s.rect(9,25,3,r-25,pt); s.rect(4,l-1,3,2,'W4'); s.rect(9,r-1,3,2,'W4')
    # torso + arms
    if d == 2:
        s.rect(5,19+b,6,7,sm); s.rect(5,19+b,2,7,sd); ax = 7 if f == 0 else (4 if f == 1 else 9)
        s.rect(ax,20+b,2,4,sl); s.rect(ax,24+b,2,1,sk)
    else:
        s.rect(4,19+b,8,7,sm); s.rect(4,24+b,8,1,sd); u = 1 if f == 1 else 0; v = 1 if f == 2 else 0
        s.rect(2,19+b+u,2,4,sd); s.rect(12,19+b+v,2,4,sd); s.rect(2,23+b+u,2,2,sk); s.rect(12,23+b+v,2,2,sk)
        if d == 0:
            if p['top'] == 'tie': s.rect(6,19+b,4,4,'W5'); s.rect(7,20+b,2,4,'R1')
            elif p['top'] == 'jacket': s.rect(7,19+b,2,6,'W4')
            else: s.rect(6,19+b,4,1,sl); s.rect(7,21+b,2,2,sl)
        else: s.rect(5,20+b,6,1,sl)
    # head
    if st == 'afro': s.ell(7.5,y+4,7.6,7,hd); s.ell(7.5,y+3.5,6.8,6,hm)
    if st in ('long',): s.rect(2,y+3,12,13 if d != 0 else 12,hd)
    if st == 'bob': s.rect(2,y+3,12,9,hd)
    s.rect(3,y+2,10,9,sk); s.rect(4,y+1,8,11,sk); s.rect(4,y+11,8,1,skd)
    top = hat[1] if hat else (skd if st in ('bald','mohawk') else hm); tl = hat[2] if hat else (sk if st == 'bald' else (skd if st == 'mohawk' else hl))
    s.rect(4,y,8,1,top); s.rect(3,y+1,10,3,top); s.rect(2,y+2,12,3 if st != 'bald' else 1,top); s.rect(5,y+1,4,1,tl)
    ex = p['ex']
    if d == 0:
        s.rect(2,y+5,1,3,hm); s.rect(13,y+5,1,3,hm)
        if not hat and st not in ('bald','mohawk'): s.rect(4,y+5,3,1,hm); s.rect(10,y+5,2,1,hm)
        for x in (5,9): s.rect(x,y+7,2,3,'K0'); s.px(x,y+7,'W5')
        s.px(4,y+10,'R2'); s.px(11,y+10,'R2')
        if 'glasses' in ex: s.rect(4,y+6,8,1,'K1'); s.rect(7,y+7,2,1,'W3')
        if 'beard' in ex: s.rect(4,y+10,8,3,hm); s.rect(6,y+10,4,1,hl)
        if hat and st == 'cap': s.rect(2,y+4,12,2,hat[0])
    elif d == 1:
        if st != 'bald': s.rect(3,y+4,10,7,hm); s.rect(4,y+11,8,1,hd); s.rect(5,y+5,2,3,hl)
        else: s.rect(3,y+7,10,3,hm)
        if st == 'mohawk': s.rect(3,y+4,4,7,skd); s.rect(9,y+4,4,7,skd)
        if hat: s.rect(2,y+1,12,5,hat[1])
        if st == 'long': s.rect(3,y+9,10,8,hm); s.rect(5,y+9,2,6,hl)
    else:
        s.rect(2,y+4,5,6 if st != 'bald' else 4,hm); s.rect(6,y+5,2,2,hm if st not in('bald','mohawk') else sk)
        s.rect(10,y+7,2,3,'K0'); s.px(10,y+7,'W5'); s.px(12,y+10,'R2'); s.rect(6,y+8,2,2,skd)
        if 'glasses' in ex: s.rect(8,y+6,5,1,'K1')
        if 'beard' in ex: s.rect(8,y+10,5,3,hm)
        if hat and st == 'cap': s.rect(8,y+4,8,2,hat[0])
        if st == 'long': s.rect(2,y+9,4,7,hm)
    if st == 'spiky': 
        for x in (3,7,11): s.px(x,y-1,hm); s.px(x+1,y-1,hm)
        s.px(1,y+3,hm); s.px(14,y+3,hm)
    if st == 'mohawk': s.rect(7,y-3,3,6,hm); s.rect(7,y-3,1,5,hl)
    if st == 'bun': s.rect(6,y-3,4,3,hm); s.rect(6,y-3,2,1,hl)
    if hat and st == 'beanie': s.rect(2,y+3,12,2,hat[2]); s.rect(7,y-2,2,2,'W5')
    if 'phones' in ex: s.rect(1,y+5,2,4,'B3'); s.rect(13,y+5,2,4,'B3'); s.rect(3,y-1,10,1,'W4')
    s.outline('K0')
    return s

# ------------------------------------------------------------------ handhelds
# name, year, value, layout, body(dark,mid,light), accent, screen(dark,light), rarity
DEV = [
 ('BRICK PAL',   1989,  40, 'brick', ('W2','W3','W4'), 'M2', ('G0','G2')),
 ('POCKET PAL',  1996,  46, 'slim',  ('R0','R1','R2'), 'K1', ('W1','W3')),
 ('COLORBIT',    1998,  58, 'color', ('T0','T2','T3'), 'M3', ('B1','B4')),
 ('GEAR HAND',   1991,  62, 'gear',  ('K1','W0','W1'), 'B3', ('B1','N1')),
 ('BOBCAT',      1990,  74, 'wide',  ('W0','W1','W2'), 'O2', ('P1','O3')),
 ('SWANLING',    1999,  82, 'swan',  ('B1','B3','B4'), 'W5', ('W1','W4')),
 ('ADVENT',      2001,  68, 'adv',   ('P1','P3','P4'), 'W4', ('B0','B4')),
 ('ADVENT FOLD', 2003,  90, 'fold',  ('W1','W3','W5'), 'B2', ('B0','N1')),
 ('DUOSCREEN',   2004,  98, 'duo',   ('B0','B2','B3'), 'W5', ('P1','N0')),
 ('NEO POUCH',   1999, 135, 'pouch', ('P0','P2','P5'), 'O4', ('M0','N2')),
 ('NOMADIX',     1995, 190, 'nomad', ('K0','K2','W1'), 'R1', ('B1','N3')),
 ('VIRTUA RED',  1995, 280, 'virt',  ('R0','R1','R2'), 'K1', ('K0','R1')),
]

def device(i, size=64, broken=False):
    k = size/64; d = DEV[i]; (bd, bm, bl), ac, (sd, sl) = d[4], d[5], d[6]; lay = d[3]
    s = Pix(size, size); R = lambda v: int(round(v*k))
    def body(x, y, w, h, r=4):
        X, Y, X2, Y2 = R(x), R(y), R(x+w), R(y+h); s.rbox(X, Y, X2-X, Y2-Y, bm, 'K0', max(1, R(r)), bl, bd)
        if size == 64: s.rect(X+3, Y2-4, X2-X-6, 2, bd)
    def screen(x, y, w, h, art=0):
        X, Y, X2, Y2 = R(x), R(y), R(x+w), R(y+h); m = max(1, R(3))
        s.rbox(X-m, Y-m, X2-X+2*m, Y2-Y+2*m, 'K1', 'K0', 1)
        s.rect(X, Y, X2-X, Y2-Y, 'K2' if broken else sd)
        if broken:
            s.line(X+1, Y+1, X+(X2-X)*.5, Y+(Y2-Y)*.55, 'W4'); s.line(X+(X2-X)*.5, Y+(Y2-Y)*.55, X2-2, Y+(Y2-Y)*.3, 'W4'); s.line(X+(X2-X)*.5, Y+(Y2-Y)*.55, X+(X2-X)*.6, Y2-2, 'W4')
            return
        g = Y2-R(4); s.rect(X, g, X2-X, max(1, Y2-g), sl)                # ground
        cx = X+(X2-X)//2; q = max(1, R(2))
        s.rect(cx-3*q, g-q*2, q*2, q*2, sl); s.rect(cx+q, g-q*4, q*3, q*4, sl); s.rect(X+q, Y+q, q*2, q, sl)
        for a in range(0, X2-X, max(3, R(8))): s.px(X+a, Y+(a*7) % max(1, (Y2-Y)//2), 'W5')
        s.line(X2-R(8), Y, X2-1, Y+R(7), 'W5')
    def dpad(x, y, col='K1'):
        q = max(1, R(4)); X, Y = R(x), R(y)
        s.rect(X-q, Y-q//2-q, q, 1, -1) if 0 else None
        s.rect(X-R(6), Y-q//2, R(12), q, col); s.rect(X-q//2, Y-R(6), q, R(12), col); s.rect(X-R(6)+1, Y-q//2, R(12)-2, 1, 'W1')
    def btn(x, y, r=3.4, col=None):
        X, Y = R(x), R(y); rr = max(1.1, r*k); s.ell(X, Y+max(1, R(1)), rr, rr, 'K0'); s.ell(X, Y, rr, rr, col or ac)
        if size == 64: s.px(X-1, Y-2, 'W5')
    def pill(x, y): s.rect(R(x), R(y), max(2, R(6)), max(1, R(2)), 'K1')
    def grill(x, y, n=4):
        for a in range(n): s.line(R(x+a*3.5), R(y+5), R(x+a*3.5+2), R(y), bd)
    if lay in ('brick', 'slim', 'color'):
        w = {'brick': 38, 'slim': 34, 'color': 36}[lay]; x = 32-w/2; body(x, 3, w, 59, 3 if lay != 'color' else 5)
        screen(x+7, 10, w-14, 21); dpad(x+9, 43); btn(x+w-6, 41); btn(x+w-13, 45); pill(26, 54); pill(33, 54); grill(x+w-14, 52, 3)
        if lay == 'color' and size == 64: [s.rect(24+a*3, 34, 2, 2, q) for a, q in enumerate(('R1','P3','G2','O4','B3'))]
        elif size == 64: s.rect(x+7, 35, 14, 1, ac)
    elif lay in ('gear', 'nomad', 'wide'):
        body(1, 15, 62, 34, 6); screen(19, 21, 25, 19); dpad(10, 31); btn(56, 28); btn(50, 34); pill(20, 44); pill(29, 44)
        if lay == 'nomad': btn(56, 36, 2.6, 'O4'); btn(50, 27, 2.6, 'B3'); s.rect(R(22), R(12), R(20), R(4), 'W2')
        if lay == 'wide': btn(56, 38, 2.6); grill(38, 43, 3)
        if lay == 'gear' and size == 64: [s.rect(37+a*2, 45, 1, 2, q) for a, q in enumerate(('R1','G2','B3'))]
    elif lay == 'swan':
        body(4, 14, 56, 36, 8); screen(18, 20, 27, 22)
        for q in ((11,24),(11,31),(8,27.5),(14,27.5),(11,38),(11,44),(8,41),(14,41)): s.rect(R(q[0])-R(1.5), R(q[1])-R(1.5), max(1, R(3)), max(1, R(3)), 'K1')
        btn(54, 36, 3, 'M3'); btn(50, 42, 3, 'M3'); pill(50, 22)
    elif lay == 'adv':
        body(2, 16, 60, 34, 9); s.rect(R(8), R(13), R(12), R(4), 'W3'); s.rect(R(44), R(13), R(12), R(4), 'W3')
        screen(18, 21, 28, 20); dpad(10, 28); btn(56, 26); btn(51, 31); pill(7, 38); pill(7, 42); grill(49, 40, 3)
    elif lay == 'pouch':
        body(3, 14, 58, 36, 4); screen(19, 20, 26, 20); s.ell(R(11), R(28), 6*k, 6*k, 'K0'); s.ell(R(11), R(27), 4*k, 4*k, 'W2'); btn(55, 27); btn(50, 34); pill(26, 45); s.rect(R(6), R(42), R(8), max(1, R(2)), ac)
    elif lay in ('fold', 'duo'):
        body(9, 2, 46, 30, 3); body(9, 32, 46, 30, 3); s.rect(R(13), R(30), R(38), max(1, R(3)), bd)
        screen(19, 8, 26, 18)
        if lay == 'duo': screen(21, 37, 22, 17); dpad(14.5, 45) if size == 64 else None; btn(50, 41, 2.4); btn(50, 48, 2.4)
        else: dpad(19, 45); btn(48, 42); btn(41, 46); pill(26, 55); pill(33, 55); s.rect(R(29), R(37), R(6), max(1, R(2)), 'O4')
    elif lay == 'virt':
        body(6, 8, 52, 30, 8); s.rbox(R(12), R(13), R(18), R(17), 'K1', 'K0', max(1, R(3))); s.rbox(R(34), R(13), R(18), R(17), 'K1', 'K0', max(1, R(3)))
        for x in (15, 37): s.rect(R(x), R(17), R(12), R(9), 'K2' if broken else 'R0'); (not broken) and (s.rect(R(x+2), R(19), R(4), R(2), 'R2'), s.rect(R(x+5), R(23), R(5), max(1, R(1.5)), 'R2'))
        if broken: s.line(R(37), R(14), R(48), R(27), 'W4'); s.line(R(43), R(20), R(39), R(28), 'W4')
        s.line(R(26), R(38), R(16), R(58), 'K0', max(1, R(3))); s.line(R(37), R(38), R(47), R(58), 'K0', max(1, R(3))); s.rbox(R(12), R(56), R(40), R(6), 'W0', 'K0', 1)
    return s
