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
 # ---- new in the beta
 dict(n='AMIRA',  sk='b', hair=('T0','T1','T2'), st='hijab', sh=('P1','P3','P4'), top='jacket', ex=[], eye='D1', pants='P0'),
 dict(n='DUKE',   sk='a', hair=('D0','D1','D3'), st='fedora',sh=('O0','O1','O2'), top='stripe', ex=['stache'], eye='D1', pants='B0', hat=('D0','D2','D3')),
 dict(n='ZADIE',  sk='d', hair=('K0','K2','P1'), st='braids',sh=('O1','O3','O5'), top='overall', ex=[], eye='D1', pants='B1'),
 dict(n='PIXIE',  sk='a', hair=('B1','B4','B5'), st='pony',  sh=('M0','M3','M5'), top='hoodie', ex=['shades'], eye='B2', pants='K2'),
 dict(n='SARGE',  sk='c', hair=('K0','K2','W0'), st='buzz',  sh=('G0','G1','G2'), top='jacket', ex=['shades','stache'], eye='D1', pants='G0'),
 dict(n='MEI',    sk='a', hair=('K0','K2','P2'), st='bob',   sh=('R0','R1','R2'), top='pearls', ex=[], eye='R0', pants='K2'),
 dict(n='OTIS',   sk='d', hair=('W1','W3','W5'), st='buzz',  sh=('B0','B2','B4'), top='overall', ex=['beard'], eye='D0', pants='B0'),
 dict(n='IVY',    sk='b', hair=('R0','R1','R2'), st='pony',  sh=('G0','G1','G3'), top='stripe', ex=['freckles','glasses'], eye='G1', pants='D1'),
 dict(n='COSMO',  sk='c', hair=('P2','P4','P6'), st='mohawk',sh=('T0','T2','T3'), top='stripe', ex=['phones'], eye='P3', pants='W0'),
 dict(n='NILS',   sk='a', hair=('O2','O3','O5'), st='long',  sh=('W0','W2','W4'), top='tee', ex=['beard'], eye='B2', pants='K2'),
 # ---- the owners of the five buildings
 dict(n='MR. VOLT',    sk='b', hair=('K0','K2','P2'), st='short', sh=('K0','K2','P3'), top='tie', ex=['shades'], eye='K1', pants='K2'),
 dict(n='CAPT. MARLA', sk='c', hair=('W1','W3','W5'), st='braids',sh=('B0','B1','B3'), top='jacket', ex=[], eye='B2', pants='B0'),
 dict(n='MRS. BIRCH',  sk='a', hair=('W2','W4','W5'), st='bun',   sh=('O0','O1','O3'), top='pearls', ex=['glasses'], eye='G1', pants='D1'),
 dict(n='CHAD PRIME',  sk='a', hair=('O2','O4','O5'), st='short', sh=('M1','M3','M5'), top='tie', ex=[], eye='B3', pants='W5'),
 dict(n='OLD FROST',   sk='a', hair=('W2','W4','W5'), st='beanie',sh=('R0','R1','R2'), top='stripe', ex=['beard'], eye='B3', pants='D1', hat=('B0','B2','B4')),
]

def portrait(p):
    W, H = 64, 96
    s = Pix(W, H); sk, skd, skx = SK[p['sk']]; hd, hm, hl = p['hair']; sd, sm, sl = p['sh']; st = p['st']
    # back hair
    if st == 'long':
        s.poly([(12,34),(52,34),(58,84),(48,90),(16,90),(6,84)], hd); s.line(10,60,9,82,hm,2); s.line(53,60,55,82,hm,2)
    if st == 'bob': s.poly([(10,34),(54,34),(56,62),(48,67),(16,67),(8,62)], hd)
    if st == 'afro': s.ell(32,30,28,25,hd); s.ell(32,28,26,23,hm)
    if st == 'hijab': s.poly([(10,30),(54,30),(58,70),(50,82),(14,82),(6,70)], hd)
    if st == 'pony': s.poly([(48,18),(60,24),(63,48),(58,68),(52,60),(54,36)], hd); s.line(57,28,58,56,hm,3); s.line(60,30,60,46,hl)
    if st == 'braids':
        for x in (7,51):
            for y in range(40,84,7): s.ell(x+3,y,5,5,hd); s.ell(x+3,y-1,3.6,3.4,hm); s.px(x+2,y-3,hl)
            s.rect(x,84,7,4,'O4')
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
    elif top == 'stripe':
        for y in range(76,96,8):
            m = np.zeros_like(s.a, bool); m[y:y+4] = True; s.a[m & (s.a == c(sm))] = c(sl); s.a[m & (s.a == c(sd))] = c(sm)
        s.line(24,68,32,75,sl); s.line(40,68,32,75,sl)
    elif top == 'overall':
        s.rect(20,80,24,16,'B2'); s.rect(20,80,24,1,'B4'); s.line(18,70,22,81,'B2',3); s.line(43,70,40,81,'B2',3); s.rect(21,82,2,2,'O4'); s.rect(41,82,2,2,'O4'); s.rect(28,86,8,6,'B1')
        s.line(24,68,32,75,sl); s.line(40,68,32,75,sl)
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
    if 'stache' in p['ex']: s.poly([(23,54),(28,50),(32,52),(36,50),(41,54),(36,55),(32,54),(28,55)], hd)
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
    elif st == 'hijab':
        s.poly([(10,46),(10,24),(20,10),(32,6),(44,10),(54,24),(54,46),(49,60),(47,30),(40,22),(24,22),(17,30),(15,60)], hm); s.line(20,14,32,9,hl,2); s.line(12,30,13,54,hl)
        s.poly([(15,56),(22,64),(32,68),(42,64),(49,56),(54,74),(44,84),(26,84),(10,74)], hm); s.line(18,66,34,76,hd); s.line(24,64,42,72,hl); s.line(46,66,38,80,hd)
    elif st == 'pony':
        s.poly([(11,42),(10,24),(18,11),(32,6),(46,11),(54,24),(53,40),(48,30),(40,21),(30,28),(20,30),(15,40)], hm); s.line(20,14,33,9,hl,2); s.line(30,27,40,20,hd); s.rect(49,18,6,6,'O4')
    elif st == 'braids':
        s.poly([(11,42),(11,24),(20,12),(32,8),(44,12),(53,24),(53,42),(48,30),(33,18),(31,18),(16,30)], hm); s.line(32,8,32,18,hd); s.line(20,15,29,11,hl,2); s.line(36,11,43,15,hl)
    elif st == 'buzz':
        s.poly([(12,38),(12,24),(20,14),(32,11),(44,14),(52,24),(52,38),(49,28),(42,22),(22,22),(15,28)], hd); s.poly([(16,24),(24,15),(40,15),(48,24),(42,20),(22,20)], hm); s.line(22,17,32,14,hl)
    elif st == 'fedora':
        a, b, d = p['hat']; s.poly([(11,44),(11,28),(53,28),(53,44),(49,36),(48,30),(16,30),(15,36)], hm)
        s.poly([(14,26),(16,8),(28,4),(32,7),(36,4),(48,8),(50,26)], b); s.rect(14,20,37,6,'K1'); s.line(19,10,27,7,d,2); s.poly([(2,26),(62,26),(56,32),(8,32)], b); s.line(4,26,60,26,d); s.line(8,32,56,32,a); s.rect(40,14,3,7,'R1')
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
    if 'shades' in p['ex']:
        for x in (1, 18): s.rect(x, 9, 13, 9, 'K0'); s.rect(x+1, 10, 11, 7, 'K2'); s.line(x+2, 15, x+6, 10, 'P4'); s.px(x, 17, sk); s.px(x+12, 17, sk)
        s.rect(13, 10, 6, 2, 'K0')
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
    if st == 'hijab': s.rect(2,y+3,12,13,hd)
    if st == 'pony': s.rect(12,y+3,3,9,hd) if d == 0 else (s.rect(0,y+4,3,9,hd) if d == 2 else None)
    s.rect(3,y+2,10,9,sk); s.rect(4,y+1,8,11,sk); s.rect(4,y+11,8,1,skd)
    top = hat[1] if hat else (skd if st in ('bald','mohawk') else hm); tl = hat[2] if hat else (sk if st == 'bald' else (skd if st == 'mohawk' else hl))
    s.rect(4,y,8,1,top); s.rect(3,y+1,10,3,top); s.rect(2,y+2,12,3 if st != 'bald' else 1,top); s.rect(5,y+1,4,1,tl)
    ex = p['ex']
    if st == 'buzz': top = hd; tl = hm; s.rect(3,y+1,10,3,hd)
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
    if st == 'hijab':
        if d == 1: s.rect(2,y+2,12,14,hm); s.rect(5,y+3,2,8,hl)
        else: s.rect(3,y+12,10,4,hm); s.rect(2,y+3,2 if d == 0 else 6,12,hm); (d == 0) and s.rect(12,y+3,2,12,hm)
    if st == 'pony' and d == 1: s.rect(6,y+2,4,14,hd); s.rect(7,y+4,2,11,hm); s.rect(6,y+3,4,2,'O4')
    if st == 'braids':
        for x in ((2,12) if d != 2 else (4,)): s.rect(x,y+9,2,8,hm); s.px(x,y+16,'O4'); s.px(x+1,y+12,hd)
    if st == 'fedora': s.rect(3,y-2,10,5,hat[1]); s.rect(1,y+3,14,2,hat[1]); s.rect(3,y+2,10,1,'K1'); s.rect(4,y-1,4,1,hat[2])
    if 'shades' in ex and d != 1: s.rect(4 if d == 0 else 9,y+7,8 if d == 0 else 4,2,'K0'); s.px(5 if d == 0 else 10,y+7,'P4')
    if 'stache' in ex and d != 1: s.rect(6 if d == 0 else 10,y+10,4 if d == 0 else 3,1,hd)
    if p['top'] == 'overall': s.rect(5,22+b,6,4,'B2') if d != 2 else s.rect(6,22+b,5,4,'B2')
    if p['top'] == 'stripe': s.rect(5 if d == 2 else 4,21+b,6 if d == 2 else 8,1,sl); s.rect(5 if d == 2 else 4,23+b,6 if d == 2 else 8,1,sl)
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
 # ---- new in the beta
 ('PIXEL PET',   1997,  28, 'egg',   ('M1','M3','M5'), 'O4', ('G0','G2')),
 ('MICRO PAL',   2005,  78, 'micro', ('R0','R1','W4'), 'W5', ('B0','B4')),
 ('GLIDE ONE',   2005, 112, 'glide', ('K0','K2','W1'), 'W3', ('B1','N1')),
 ('TILT-A-TON',  2001, 124, 'gear',  ('O1','O3','O5'), 'M3', ('P1','M4')),
 ('TURBO DUKE',  1990, 158, 'brick', ('K0','W0','W2'), 'O2', ('B0','N2')),
 ('VECTRA MINI', 1983, 172, 'vector',('W0','W2','W4'), 'R1', ('K0','N3')),
 ('FAMI BOX',    1985, 150, 'cbox',  ('W1','W3','W5'), 'R1', ('K1','R1')),
 ('MEGA FORGE',  1989, 165, 'cround',('K0','K2','W1'), 'R1', ('K1','N1')),
 ('SUPER PRISM', 1991, 180, 'ctop',  ('W2','W4','W5'), 'P3', ('P0','P4')),
 ('PLAY ORBIT',  1995, 205, 'cdisc', ('W0','W2','W3'), 'T2', ('K1','B4')),
 ('DREAM SPIRAL',1999, 255, 'cdisc', ('W3','W4','W5'), 'O2', ('K1','O3')),
 ('LASER KING',  1991, 420, 'clux',  ('K0','K2','O4'), 'O4', ('K1','N0')),
]

# ---- bodies the player can design with. The colours are stand-ins that the game swaps while it runs (see KIT_ROLE)
KIT_ROLE = ['F0', 'F1', 'F2', 'S0', 'S1', 'S2', 'D0', 'D1']           # shell dark/mid/light, buttons, screen dark/light, d-pad, d-pad edge
KITS = [(n, 1998, v, lay, ('F0', 'F1', 'F2'), 'S0', ('S1', 'S2')) for n, v, lay in (
 ('CLASSIC', 44, 'brick'), ('POCKET', 52, 'slim'), ('RAINBOW', 64, 'color'), ('WIDE', 84, 'wide'), ('LANDER', 90, 'adv'), ('FLIP', 110, 'fold'), ('TWIN', 130, 'duo'),
 ('POD', 36, 'egg'), ('MINI', 96, 'micro'), ('GLIDER', 150, 'glide'), ('GOGGLES', 240, 'virt'),
 ('CUBE', 180, 'cbox'), ('SAUCER', 200, 'cround'), ('DOME', 215, 'ctop'), ('DISC', 260, 'cdisc'), ('DELUXE', 400, 'clux'))]
KIT_HAND = 11
SHELLS = [('GREY','W2','W3','W4'), ('WHITE','W3','W4','W5'), ('BLACK','K0','K2','W1'), ('RED','R0','R1','R2'), ('ORANGE','O1','O2','O3'), ('YELLOW','O3','O4','O5'), ('GREEN','G0','G1','G2'),
          ('LIME','G1','G2','G3'), ('TEAL','T0','T2','T3'), ('SKY','B2','B3','B4'), ('BLUE','B0','B2','B3'), ('PURPLE','P1','P3','P4'), ('PINK','M1','M3','M4')]
BUTTONS = [('PINK','M3'), ('RED','R1'), ('ORANGE','O2'), ('YELLOW','O4'), ('GREEN','G2'), ('TEAL','T2'), ('BLUE','B3'), ('PURPLE','P4'), ('WHITE','W5'), ('GREY','W2'), ('BLACK','K1')]
SCREENS = [('LEAF','G0','G2'), ('ICE','B0','B4'), ('NEON','P1','N0'), ('AMBER','O0','O4'), ('RUBY','K0','R1'), ('MONO','W1','W4'), ('AQUA','T0','T3'), ('CANDY','M1','M5')]
ALL = DEV + KITS

def erode(q, t):
    for _ in range(t): p = np.pad(q, 1); q = p[1:-1, 1:-1] & p[:-2, 1:-1] & p[2:, 1:-1] & p[1:-1, :-2] & p[1:-1, 2:]
    return q

def layers(i, size=64, broken=False):
    """-> (shell, screen, buttons) drawn separately so the repair bench can take them apart.
    Coordinates are in 64ths of the sprite. Shell details are clipped to the shell, and
    tests/check_art.py makes sure controls never touch the screen or the edge."""
    k = size/64; d = ALL[i]; (bd, bm, bl), ac, (sd, sl) = d[4], d[5], d[6]; lay = d[3]; big = size >= 64
    s, scr, bt = Pix(size, size), Pix(size, size), Pix(size, size); R = lambda v: int(round(v*k)); one = max(1, R(1))
    def body(x, y, w, h, r=4, cols=None):
        d_, m_, l_ = cols or (bd, bm, bl); X, Y, X2, Y2 = R(x), R(y), R(x+w), R(y+h); r = max(1, R(r)); s.rbox(X, Y, X2-X, Y2-Y, m_, 'K0', r, l_, d_)
        if big:                                                       # moulded plastic: soft top light, shaded right side and base
            q = Pix(size, size); q.rbox(X, Y, X2-X, Y2-Y, 'W5', 'K0', r); m = erode(q.a >= 0, 1); e = erode(m, 1+(size > 64)); yy, xx = np.mgrid[0:size, 0:size]
            s.a[m & ~e & (yy > Y2-r-3)] = c(d_); s.a[m & ~e & (xx > X2-r-3) & (yy > Y+r)] = c(d_); s.a[m & ~erode(m, 1) & (yy < Y+r+2) & (xx < X2-r)] = c(l_); s.a[m & ~erode(m, 1) & (xx < X+2) & (yy < (Y+Y2)//2)] = c(l_)
    def acc(f, inset=1):                                              # details that must stay inside the shell
        t = Pix(size, size); f(t); m = (t.a >= 0) & erode(s.a >= 0, max(1, inset)) & (s.a != c('K0')); s.a[m] = t.a[m]
    def arect(x, y, w, h, col): acc(lambda t: t.rect(R(x), R(y), max(1, R(w)), max(1, R(h)), col))
    def screen(x, y, w, h, m=2):
        X, Y, X2, Y2 = R(x), R(y), R(x+w), R(y+h); m = max(1, R(m)); t = scr
        t.rbox(X-m, Y-m, X2-X+2*m, Y2-Y+2*m, 'K1', 'K0', 1); t.rect(X, Y, X2-X, Y2-Y, 'K2' if broken else sd)
        if broken:
            for a in ((X+1, Y+1, X+(X2-X)*.5, Y+(Y2-Y)*.55), (X+(X2-X)*.5, Y+(Y2-Y)*.55, X2-2, Y+(Y2-Y)*.3), (X+(X2-X)*.5, Y+(Y2-Y)*.55, X+(X2-X)*.6, Y2-2)): t.line(*a, 'W4')
            return
        if big: t.rect(X-m+2, Y-m+1, X2-X+2*m-4, 1, 'W0')
        g = Y2-R(4); t.rect(X, g, X2-X, max(1, Y2-g), sl); cx = X+(X2-X)//2; q = max(1, R(2))
        t.rect(cx-3*q, g-q*2, q*2, q*2, sl); t.rect(cx+q, g-q*4, q*3, q*4, sl); t.rect(X+q, Y+q, q*2, q, sl)
        for a in range(0, X2-X, max(3, R(8))): t.px(X+a, Y+(a*7) % max(1, (Y2-Y)//2), 'W5')
        t.line(X2-R(6), Y, X2-1, Y+R(5), 'W5')
    def slot(x, y, w, h):                                             # cartridge slot with a game sticking out
        X, Y, W, H = R(x), R(y), R(w), max(3, R(h)); scr.rbox(X, Y, W, H, 'K1', 'K0', 1)
        if broken: scr.line(X+2, Y+H//2, X+W-3, Y+H//2, 'W1'); return
        scr.rect(X+one*2, Y+one, W-4*one, H-2*one, sl); scr.rect(X+one*3, Y+one, max(1, W//2), 1, 'W5'); scr.rect(X+W-one*5, Y+one, one, H-2*one, sd)
    def well(X, Y, r): acc(lambda t: t.ell(X, Y, r, r, bd)) if big else None
    dark = sum(RGB[c(bm)]) < 270; PB, PH = ('W0', 'W2') if dark and big else ('K1', 'W1')
    if i >= len(DEV): PB, PH = 'D0', 'D1'
    own = lambda fixed, role=None: (role or ac) if i >= len(DEV) else fixed          # on a design kit, every button and screen takes the player's colour
    def dpad(x, y, h=5.5):
        q = max(1, R(h*.62)); q += (q & 1) ^ 1; H = max(1, R(h)); X, Y = R(x), R(y); well(X, Y, H+one+.5)
        bt.rect(X-H, Y-q//2, 2*H+1, q, PB); bt.rect(X-q//2, Y-H, q, 2*H+1, PB)
        if big: bt.rect(X-H, Y-q//2, H-q//2, 1, PH); bt.rect(X+q//2+1, Y-q//2, H-q//2, 1, PH); bt.rect(X-q//2, Y-H, q, 1, PH); bt.rect(X-H, Y+q//2, 2*H+1, 1, 'K0'); bt.rect(X-q//2, Y+q//2, q, 1, PB); bt.rect(X-q//2, Y+H, q, 1, 'K0'); bt.px(X, Y, 'K0')
    def btn(x, y, r=3, col=None, w=True):
        X, Y = R(x), R(y); rr = max(1.1, r*k); w and well(X, Y, rr+one+.4); bt.ell(X, Y, rr, rr, 'K0'); bt.ell(X, Y-(one if big else 0)*.5, rr-(.7 if big else 0), rr-(.7 if big else 0), col or ac)
        if big and r > 1.5: bt.px(X-max(1, R(r*.35)), Y-max(1, R(r*.5)), 'W5')
    def pill(x, y, w=6): bt.rect(R(x), R(y), max(2, R(w)), max(1, R(2)), PB); big and bt.rect(R(x), R(y), max(2, R(w)), 1, PH)
    def grill(x, y, n=4):
        if big: acc(lambda t: [t.line(R(x+a*3), R(y+4.5), R(x+a*3+2), R(y), bd) for a in range(n)], 3)
    def dots(x, y, nx, ny): big and acc(lambda t: [t.rect(R(x+a*2.4), R(y+b*2.4), one, one, bd) for a in range(nx) for b in range(ny)], 2)
    def led(x, y, col='R1'): bt.rect(R(x), R(y), max(1, R(1.6)), max(1, R(1.6)), col)
    def shoulders(x, y, w, h, x2): [body(q, y, w, h, 3, ('W1', 'W2', 'W4')) for q in (x, x2)]
    if lay in ('brick', 'slim', 'color'):
        w = {'brick': 38, 'slim': 34, 'color': 36}[lay]; x = 32-w/2; body(x, 2, w, 60, {'brick': 2, 'slim': 3, 'color': 6}[lay])
        acc(lambda t: t.rect(R(x), R(5), R(w), 1, bd)); acc(lambda t: t.rbox(R(x+3), R(7), R(w-6), R(27), 'W0' if lay != 'color' else 'K2', 'K1', max(1, R(2)))) if big else None
        sw = 20 if lay != 'slim' else 18; screen(32-sw/2, 10, sw, 18.5, 1.5)
        dpad(x+9.5, 44.2, 5.3 if lay == 'brick' else 5); btn(x+w-6.5, 41.5, 2.9); btn(x+w-13.5, 45, 2.9); pill(24, 54.5, 5.5); pill(32.5, 54.5, 5.5); grill(x+w-12, 53, 3); led(x+(2.6 if lay != 'brick' else 3.4), 17) if big else None
        if lay == 'color' and big: [arect(25+a*3, 35.5, 2, 1.6, q) for a, q in enumerate(('R1','P3','G2','O4','B3'))]
        elif big: arect(x+6, 35.5, 13, 1, ac)
    elif lay in ('gear', 'nomad', 'wide'):
        r = {'gear': 8, 'nomad': 5, 'wide': 7}[lay]; body(1, 15, 62, 34, r); acc(lambda t: t.rbox(R(17), R(18), R(30), R(25.5), 'K2', 'K1', max(1, R(2)))) if big else None
        screen(21.5, 21.5, 21, 17.5, 1.7); dpad(9.5, 31, 5); pill(23.5, 45, 5.5); pill(33.5, 45, 5.5)
        if lay == 'nomad': btn(57.3, 26.5, 2.4); btn(51.5, 29.5, 2.4); btn(57.3, 34.5, 2.4, 'O4'); btn(51.5, 37.5, 2.4, 'B3'); arect(24, 16, 16, 1.2, 'W2')
        elif lay == 'wide': btn(56.8, 27.5, 2.7); btn(51.5, 33, 2.7); btn(56.8, 38.5, 2.2, 'W2'); dots(4.5, 41, 4, 2)
        else: btn(56.8, 27.5, 2.9); btn(51.6, 34, 2.9); dots(50, 40, 4, 2); big and [arect(4.5+a*2, 40.5, 1.4, 2, q) for a, q in enumerate(('R1','G2','B3'))]
    elif lay == 'swan':
        body(3, 14, 58, 36, 9); screen(21, 20, 22, 22)
        for q in ((11.5,21.5),(11.5,28),(8.2,24.7),(14.8,24.7),(11.5,35),(11.5,41.5),(8.2,38.2),(14.8,38.2)): bt.rect(R(q[0])-max(1, R(1.2)), R(q[1])-max(1, R(1.2)), max(2, R(2.6)), max(2, R(2.6)), 'K1'); big and bt.rect(R(q[0])-R(1.2), R(q[1])-R(1.2), R(2.6), 1, 'W1')
        btn(55.5, 35, 2.6, own('M3')); btn(50.2, 40.5, 2.6, 'M3'); pill(50, 21.5, 5); dots(50, 27, 3, 2)
    elif lay == 'adv':
        shoulders(5, 12.5, 15, 9, 44); body(1, 16, 62, 33, 10); acc(lambda t: t.rbox(R(17), R(18.5), R(30), R(25.5), 'K2', 'K1', max(1, R(3)))) if big else None
        screen(21, 21.5, 22, 17.5, 1.7); dpad(9.8, 28.5, 4.9); btn(57, 25.8, 2.8); btn(51.6, 30, 2.8); pill(6.5, 37.2, 5); pill(6.5, 41, 5); grill(51, 38, 3)
    elif lay == 'pouch':
        body(2, 14, 60, 36, 5); screen(21, 20, 22, 19); X, Y = R(11), R(27.5); well(X, Y, 6.6*k); bt.ell(X, Y, 5.4*k, 5.4*k, 'K0'); bt.ell(X, Y-one*.5, 4.4*k, 4.4*k, 'W0'); bt.ell(X, Y-one, 2.8*k, 2.8*k, 'W2'); big and bt.px(X-2, Y-R(2), 'W5')
        btn(56, 26, 2.9); btn(51, 32.5, 2.9); pill(28, 45.5, 8); arect(6, 42, 9, 2, ac); grill(51, 41, 3)
    elif lay in ('fold', 'duo'):
        x, w = (9, 46) if lay == 'fold' else (4, 56); body(x, 2, w, 29, 4); body(x, 33, w, 29, 4)
        for q in (x+3, x+w-13): body(q, 29.5, 10, 5, 1, ('W0', 'W1', 'W3'))                                      # hinge
        if lay == 'duo':
            screen(20, 7, 24, 17); dots(8, 13, 3, 3); dots(49, 13, 3, 3); screen(22, 38, 20, 17); dpad(12.3, 45.5, 4.7); [btn(51.5+a, 45.5+b, 1.7) for a, b in ((0,-4),(4,0),(0,4),(-4,0))]; pill(10, 55, 4.5); pill(49.5, 55, 4.5)
        else: acc(lambda t: t.rbox(R(14), R(4.5), R(36), R(23), 'K2', 'K1', max(1, R(2)))) if big else None; screen(20, 8, 24, 16, 1.7); dpad(18.5, 46, 5); btn(49, 43.5, 2.9); btn(42, 47.5, 2.9); pill(25, 56, 5); pill(33.5, 56, 5); arect(29, 37.5, 6, 2, 'O4')
    elif lay == 'virt':
        arm = Pix(size, size); [arm.line(R(a), R(36), R(b), R(58), 'K0', max(2, R(4.6))) for a, b in ((22, 13), (42, 51))]; q = arm.a >= 0; s.a[q] = c('K0'); s.a[erode(q, 1)] = c('W0')
        body(9, 55, 46, 7, 2, ('K2', 'W0', 'W2')); body(5, 7, 54, 32, 10)
        for x in (11, 34):
            X, Y = R(x), R(12); scr.rbox(X, Y, R(19), R(17), 'K1', 'K0', max(1, R(4))); scr.rbox(X+R(3), Y+R(3.5), R(13), R(10), 'K2' if broken else own('R0', sd), 'K0', 1)
            if broken: scr.line(X+R(5), Y+R(5), X+R(14), Y+R(12), 'W4')
            else: scr.rect(X+R(5), Y+R(6), R(4), max(1, R(2)), own('R2', sl)); scr.rect(X+R(8), Y+R(10), R(6), max(1, R(1.6)), own('R2', sl))
        btn(20, 33.7, 1.9, 'W2'); btn(44, 33.7, 1.9, 'O4'); arect(28, 32.5, 8, 2, 'R2')
    elif lay == 'egg':
        s.ell(R(32), R(6.5), 5*k, 5*k, 'K0'); s.ell(R(32), R(6.5), 3.6*k, 3.6*k, 'W3'); s.ell(R(32), R(6), 1.7*k, 1.7*k, 'K1')
        s.ell(R(32), R(35), 22*k, 26*k, 'K0'); s.ell(R(32), R(35), 20.6*k, 24.6*k, bm); yy, xx = np.mgrid[0:size, 0:size]; m = s.a == c(bm); s.a[m & (((xx-R(30))/(20.6*k))**2+((yy-R(33))/(24.6*k))**2 > 1)] = c(bd); s.ell(R(23), R(19), 5*k, 3*k, bl)
        acc(lambda t: t.ell(R(32), R(32), 14.5*k, 13*k, bl)); acc(lambda t: t.ell(R(32), R(32), 13*k, 11.6*k, bd)); screen(24.5, 25, 15, 14, 1.8); btn(22.5, 50, 2.6); btn(32, 53, 2.6); btn(41.5, 50, 2.6)
    elif lay == 'micro':
        body(3, 18, 58, 27, 6); acc(lambda t: t.rect(R(17.5), 0, R(29), size, 'K2')) if big else None; arect(17.5, 19, 1, 25, bd); arect(46, 19, 1, 25, bd)
        screen(22, 23.5, 20, 15); dpad(10.8, 31, 4.6); btn(56, 28.5, 2.3, own('R1')); btn(51, 33.5, 2.3, own('R1')); pill(24, 41.8, 4); pill(35.5, 41.8, 4); dots(6.5, 39.5, 3, 1)
    elif lay == 'glide':
        body(0, 17, 64, 30, 11); screen(18, 21, 28, 18, 1.8); dpad(9.6, 27, 4.3); X, Y = R(11.5), R(37.5); well(X, Y, 3.4*k); bt.ell(X, Y, 2.6*k, 2.6*k, 'K0'); bt.ell(X, Y, 1.8*k, 1.8*k, 'W2')
        for q, col in (((54.4, 25), 'G2'), ((58.2, 29), 'R2'), ((54.4, 33), 'B4'), ((50.6, 29), 'M4')): btn(*q, 1.6, own(col))
        pill(22, 43.2, 4); pill(38, 43.2, 4); dots(51, 38.5, 3, 1)
    elif lay == 'vector':
        body(9, 1, 46, 48, 4); acc(lambda t: t.rbox(R(12), R(4), R(40), R(37), 'K1', 'K0', max(1, R(3)))) if big else None; screen(17, 8, 30, 29, 2.4); body(4, 48, 56, 15, 3); btn(14, 55.5, 3.6, 'K1'); [btn(29+a*7.5, 55.5, 2.2) for a in range(4)]; grill(41, 43, 3); arect(13, 43.5, 12, 1.5, ac)
    elif lay == 'cbox':
        [body(q, 48, 9, 5, 1, ('K1', 'K2', 'W0')) for q in (6, 49)]; body(3, 13, 58, 19, 2); body(3, 31, 58, 19, 2); arect(4, 32.5, 56, 4, 'W0'); slot(13, 17.5, 30, 8); arect(47, 17, 9, 1.4, ac); arect(47, 20, 9, 1.4, ac); led(7, 41); btn(14, 42.5, 2.6); btn(22, 42.5, 2.6, 'W0')
        for q in (39, 49): bt.rbox(R(q), R(39), R(7), R(8), 'K1', 'K0', 1); [bt.px(R(q)+2+a*2, R(43), 'W2') for a in range(2)]
    elif lay == 'cround':
        body(1, 14, 62, 36, 8); acc(lambda t: (t.ell(R(36), R(29), 20.5*k, 12.6*k, 'K0'), t.ell(R(36), R(28.5), 19*k, 11.4*k, bl), t.ell(R(36), R(28.5), 17.4*k, 10*k, bm))); slot(24, 24.5, 24, 8); btn(9.5, 22.5, 2.5); bt.rbox(R(6.6), R(29.5), R(6), R(9), 'K1', 'K0', 1); bt.rect(R(7.8), R(30.8), R(3.6), R(3), 'W3'); arect(22, 45.5, 20, 1.6, ac); btn(49.5, 44.6, 1.7); btn(55.5, 43.5, 1.7)
    elif lay == 'ctop':
        body(3, 12, 58, 38, 6); acc(lambda t: t.rbox(R(12), R(14.5), R(40), R(15), bd, 'W1', max(1, R(3)))); slot(18, 18, 28, 8); arect(4, 33.5, 56, 1.4, bd)
        for q in (11, 43): bt.rbox(R(q), R(37), R(10), R(6.5), ac, 'K0', 1, 'P5', 'P1')
        bt.rbox(R(28.5), R(36.5), R(7), R(7.5), 'W2', 'K0', 1, 'W4', 'W1'); led(24.5, 45.5)
    elif lay == 'cdisc':
        body(2, 9, 60, 46, 5); acc(lambda t: (t.ell(R(32), R(29), 20*k, 18*k, 'K0'), t.ell(R(32), R(28.6), 18.8*k, 16.8*k, bl), t.ell(R(32), R(29), 15.4*k, 13.8*k, bm)))
        scr.ell(R(32), R(29), 12.5*k, 11.2*k, 'K0'); scr.ell(R(32), R(29), 11.5*k, 10.2*k, 'K2' if broken else 'W3')
        if not broken and big: yy, xx = np.mgrid[0:size, 0:size]; an = np.arctan2(yy-R(29), xx-R(32)); m = scr.a == c('W3'); [scr._mask(m & (abs(an-q) < .28), col) for q, col in ((-2.2, 'P5'), (-1.6, 'B5'), (.94, 'M5'), (1.54, 'B5'))]
        scr.ell(R(32), R(29), 4*k, 3.6*k, sl if not broken else 'K1'); scr.ell(R(32), R(29), 1.5*k, 1.4*k, 'K0'); (scr.line(R(25), R(23), R(39), R(35), 'W5') if broken else None); btn(10.5, 48, 2.9); btn(53.5, 48, 2.9, 'W1'); arect(24, 50.2, 16, 1.8, ac)
    elif lay == 'clux':
        [body(q, 48, 9, 5, 1, ('K0', 'K1', 'W0')) for q in (6, 49)]; body(1, 15, 62, 35, 2); arect(1, 28.5, 62, 1.6, ac); slot(8, 19, 38, 6); btn(55.5, 22, 2.6); [bt.rbox(R(7+a*8), R(35), R(6), R(6.5), q, 'K0', 1, 'W5' if a < 2 else None) for a, q in enumerate(('W3','W3','R1','G2'))]
        acc(lambda t: t.rbox(R(41), R(33.5), R(17), R(10), 'K1', 'K0', 1)); arect(43, 36, 9, 1.8, 'N0'); arect(43, 39.5, 12, 1.2, 'O4')
    return s, scr, bt

def device(i, size=64, broken=False):
    a, b, d = layers(i, size, broken); a.blit(b, 0, 0); a.blit(d, 0, 0); return a

def parts(i):
    """96x96 repair layers: inside of the back, front shell with holes, buttons, screen, circuit board,
    outside of the back (mirrored, as you see it after turning the machine over), screen switched off; plus 4 screw positions on the back"""
    n = 96; sh, scr, bt = layers(i, n); bd, bm, bl = ALL[i][4]; ac = ALL[i][5]; m = sh.a >= 0; yy, xx = np.mgrid[0:n, 0:n]
    back = Pix(n, n); back.a[m] = c('K0'); back.a[erode(m, 1)] = c(bm); back.a[erode(m, 3)] = c(bd); back.a[erode(m, 4)] = c('K1')
    front = sh.copy(); hole = lambda q: q & m; front.a[hole(bt.a >= 0)] = c('K1'); front.a[hole(scr.a >= 0)] = c('K0')
    im = erode(m, 6); board = Pix(n, n); board.a[erode(m, 5)] = c('K0'); board.a[im] = c('G1')
    tr = im & ((yy % 9 == 2) & (xx % 23 < 15) | (xx % 13 == 5) & (yy % 17 > 8)); board.a[tr] = c('G2'); board.a[im & (yy % 9 == 2) & (xx % 23 == 14)] = c('O4')
    ys, xs = np.where(im); cy, cx = int(np.median(ys)), int(np.median(xs))
    for dx, dy, w, h in ((-14, -10, 20, 14), (10, -8, 12, 9), (6, 8, 16, 7), (-16, 10, 10, 6)):
        t = Pix(n, n); t.box(cx+dx, cy+dy, w, h, 'K1', 'K0', 'W1'); [(t.rect(cx+dx+q, cy+dy-1, 1, 1, 'W4'), t.rect(cx+dx+q, cy+dy+h, 1, 1, 'W4')) for q in range(2, w-1, 3)]; q = (t.a >= 0) & im; board.a[q] = t.a[q]
    # ---- the outside of the back
    f = m[:, ::-1]; out = Pix(n, n); out.a[f] = c('K0'); e1 = erode(f, 1); out.a[e1] = c(bm); out.a[e1 & ~erode(f, 3) & (yy > cy)] = c(bd); out.a[e1 & ~erode(f, 2) & (yy <= cy)] = c(bl)
    core = erode(f, 8); core = core if core.sum() > 60 else erode(f, 5); ys, xs = np.where(core); x0, x1 = xs.min(), xs.max(); y0, y1 = ys.min(), ys.max(); W, H = x1-x0, y1-y0
    def put(fn):
        t = Pix(n, n); fn(t); q = (t.a >= 0) & erode(f, 4); out.a[q] = t.a[q]
    consol = ALL[i][3] in ('cbox', 'cround', 'ctop', 'cdisc', 'clux'); mx = (x0+x1)//2; tall = H > W; lw = min(W-10, 40); lh = min(H//3, 16) if tall else min(H//3+3, 14); ly = y0+(13 if ALL[i][3] == 'egg' else 7) if tall else y0+(3 if H > 24 else 0)
    put(lambda t: [t.rect(x0+6, q, W-12, 1, bd) for q in range(y1-(H//2 if tall else H//3+3), y1-2, 3)])           # vents / battery door ribs
    bh = max(12, H//3) if H > 24 else 8; bw = max(24, int(W*.62)); by = y1-bh-(1 if tall else 0)
    if consol: put(lambda t: (t.box(mx-bw//2, y1-12, bw, 11, 'K1', 'K0', 'W0'), [t.ell(mx-bw//2+7+q*8, y1-7, 2.6, 2.6, v) for q, v in enumerate(('O4', 'W5', 'R1'))], t.box(mx+bw//2-13, y1-10, 9, 6, 'K0', 'W1')))
    else: put(lambda t: t.box(mx-bw//2, by, bw, bh, bm, bd, bl, bd)); bh > 8 and put(lambda t: (t.rect(mx-5, by+2, 10, 1, bd), t.rect(mx-3, by+4, 6, 1, bd), t.rect(mx-1, by+6, 2, 1, bd)))
    put(lambda t: (t.box(mx-lw//2, ly, lw, lh, 'W4', 'W1', 'W5'), t.rect(mx-lw//2+3, ly+3, lw//2, 2, 'K1'), t.rect(mx-lw//2+3, ly+7, lw*2//3, 1, 'W1'), t.rect(mx+lw//2-8, ly+3, 5, 5, ac), lh > 11 and [t.rect(mx-lw//2+3+q*2, ly+lh-4, 1, 3, 'K1') for q in range(lw//3)]))
    if ALL[i][3] == 'virt': q = m[:, ::-1] & (yy > 60); out.a[q] = sh.a[:, ::-1][q]
    sc = []
    for sx, sy in ((-1, -1), (1, -1), (-1, 1), (1, 1)): k = (xs*sx+ys*sy).argmax(); sc.append((int(xs[k]), int(ys[k])))
    for x, y in sc: out.ell(x, y, 4.6, 4.6, bd); out.ell(x, y, 3.4, 3.4, 'K0')
    # ---- the same screen with the power off
    off = scr.copy(); lay = ALL[i][3]; glass = (scr.a >= 0) & (scr.a != c('K0')) & (scr.a != c('K1')) & (scr.a != c('W0'))
    if lay not in ('cdisc', 'cbox', 'cround', 'ctop', 'clux'):
        off.a[glass] = c('K2'); g = glass & (((xx+yy) % 34) < 5) & (yy < cy+4); off.a[g] = c('W0')
    # ---- where a crack can run: across the back, on solid plastic
    solid = erode(f, 4); best = None
    for y in range(10, n-10):
        cols = solid[y-7:y+8].all(0); e = np.flatnonzero(np.diff(np.pad(cols.astype(int), 1))); runs = [(b-a, a, b) for a, b in zip(e[::2], e[1::2])]
        if runs and max(runs)[0] >= 40: w, a, b = max(runs); k = (abs(y-cy)//3, -w); best = min(best or (k, a, b, y), (k, a, b, y))
    return back, front, bt, scr, board, out, off, sc, (int(best[1]), int(best[2]), int(best[3]))
