"""Plays every repair minigame properly and checks that jobs pay out and stock improves. usage: repairs.py [sheet.png]"""
from play import *
fx = {m[1]: int(m[2]) for m in __import__('re').finditer(r'#define FX_(\w+) (\d+)', open(f'{ROOT}/build/gen/art.h').read())}
def oam(e): b = e.read(e.sym['oam'], 1024); return [(struct.unpack_from('<HHH', b, i*8)) for i in range(128) if not (b[i*8+1] & 3) == 2]
tiles = lambda e: [(a2 & 1023, a1 & 511, a0 & 255) for a0, a1, a2 in oam(e)]
KEY = {fx['A_UP']: 'UP', fx['A_DOWN']: 'DOWN', fx['A_LEFT']: 'LEFT', fx['A_RIGHT']: 'RIGHT'}
def play(e, snap):
    t = tiles(e); ids = {q[0] for q in t}
    if fx['IRON'] in ids:
        for j in range(5):                        # watch the needle on the real picture, release in the yellow
            for f in range(120):
                e.run(1, 'A'); im = e.img(); px = [im.getpixel((x, 150)) for x in range(13, 167)]
                yel = [i for i, c in enumerate(px) if c[0] > 220 and c[1] > 200 and c[2] < 150]; needle = [i for i, c in enumerate(im.getpixel((x, 139)) for x in range(13, 167)) if min(c) > 230]
                if yel and needle and needle[0] >= yel[len(yel)//2]-2: break
            e.run(4)
            if j == 1: snap()
            e.run(42)
        return 'solder'
    if fx['SPONGE'] in ids:
        for y in range(4):
            for k in ('RIGHT', 'LEFT'): e.run(42, k, 'A')
            if y == 1: snap()
            e.run(5, 'DOWN')
            if any(q[0] in (fx['DIRT0'], fx['DIRT1'], fx['DIRT2']) for q in tiles(e)) is False: break
        for y in range(4): e.run(42, 'RIGHT', 'A'); e.run(5, 'UP'); e.run(42, 'LEFT', 'A')
        return 'clean'
    for i in range(60):
        a = sorted((q[1], q[0]) for q in tiles(e) if q[0] in KEY)
        if not a: e.run(6); continue
        if i == 3: snap()
        e.run(2, KEY[a[0][1]]); e.run(3)
    return 'cable'
if __name__ == '__main__':
    e = Emu(); I = []; snap = lambda: I.append(e.img()); intro(e, 0); e.run(130); seen = set(); setG(e, 'cash', 500)
    e.write(e.sym['G']+OFF['jobs'], struct.pack('<BBBBH', 9, 9, 2, 1, 50))           # a paying job from LUX
    tp(e, 270, 82); e.run(20, 'UP'); e.press('A', 40); snap()
    for n in range(12):
        c = G(e, 'cash'); fixed = struct.unpack('<H', e.read(e.sym['G']+OFF['coins']+8, 2))[0]
        e.press('A', 60); kind = play(e, snap); e.run(60)
        if kind not in seen: snap()
        e.run(60); e.press('A', 50); snap() if n < 2 else None; e.press('A', 45); f2 = struct.unpack('<H', e.read(e.sym['G']+OFF['coins']+8, 2))[0]
        print(kind, 'fixed' if f2 > fixed else 'FAILED', 'cash', c, '->', G(e, 'cash')); seen.add(kind); assert f2 > fixed
        if n == 0: assert G(e, 'cash') > c
        if len(seen) == 3: break
    assert len(seen) == 3
    if len(sys.argv) > 1: sheet(I, sys.argv[1], 4)
