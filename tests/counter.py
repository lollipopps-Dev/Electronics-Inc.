"""At the counter: running short of cash costs hearts and never loops, the suggested price is always accepted, the card adds up,
and customers take the short way to the queue. usage: counter.py [sheet.png]"""
from play import *
A = sys.argv[1:]; e = Emu(); I = []; snap = lambda: I.append(e.img()) if A else None
s32 = lambda n: struct.unpack('<i', e.read(e.sym[n], 4))[0]; in_shop = lambda: s32('hgrad') != 0
act = e.sym['act']; st = e.sym['G']+OFF['stock']; cnt = lambda: [G(e, n, '<H') for n in ('n_sold', 'n_bought', 'n_traded')]+[sum(e.read(e.sym['G']+OFF['jobs']+8*i+3, 1)[0] for i in range(4))]
def reset(cash):
    setG(e, 'cash', cash); setG(e, 'nstock', 3, 'B'); e.write(e.sym['G']+OFF['jobs'], bytes(32))
    for i in range(3): e.write(st+6*i, struct.pack('<BBBBH', (6, 13, 20)[i], 2, 0, 1, 40))
def seat(kind, look):
    for i in range(2, 6): e.write(act+56*i, b'\0')
    tp(e, 160, 94); b = bytearray(56); b[0] = 1; b[1] = look; b[2] = 1; b[4] = 4; b[5] = 3; b[13] = kind; e.write(act+56, bytes(b))
    e.write(act+56+16, struct.pack('<hh', 145*16, 141*16)); e.write(act+56+48, struct.pack('<h', 2000)); e.run(3); e.press('A', 6); choice(e)
def out():
    for i in range(60):
        if in_shop(): e.run(30); return
        e.press('A', 20)
    raise AssertionError('the haggle never ends')
intro(e, 0); e.run(130); setG(e, 'goal_until', 0, '<h')      # no goal bonuses in between
# ---- the suggested price is a price they accept
for i in range(16):
    kind = i % 4; reset(5000); seat(kind, 4+i); n = cnt(); snap() if i < 4 else None; e.press('DOWN', 4); e.press('A', 10); tip = s32('tip'); c = G(e, 'cash'); e.press('A', 60); snap() if i < 4 else None
    m = cnt(); assert m[kind if kind != 2 else 2] == n[kind]+1 if kind < 3 else m[3] == 1, f'customer {i} refused the suggested price'
    if kind != 3: assert G(e, 'cash')-c == (tip if kind != 1 else -tip), 'register does not match the price'
    else: assert G(e, 'cash') == c, 'a repair is paid when it is fixed'
    out()
# ---- also with an almost empty register, friends, enemies and a full display case
for i in range(12):
    reset(60); e.write(e.sym['G']+OFF['bond'], bytes([(0, 20, 246)[i % 3]])*18); setG(e, 'case_on', i % 2*31, 'B'); kind = 1+i % 2; seat(kind, 4+i); n = cnt(); e.press('DOWN', 4); e.press('A', 10); e.press('A', 60)
    assert cnt() != n and G(e, 'cash') >= 0, f'customer {i} refused the suggested price'; out()
e.write(e.sym['G']+OFF['bond'], bytes(18)); setG(e, 'case_on', 0, 'B')
# ---- short of cash, but close: they settle for what is in the register
reset(5000); seat(1, 9); n = cnt(); cap = s32('cap'); setG(e, 'cash', cap); e.press('A', 90); snap(); assert cnt() == n; e.press('A', 60); snap(); assert cnt()[1] == n[1]+1 and G(e, 'cash') == 0; out()
# ---- nowhere near: a heart each time, then they leave
reset(5000); seat(1, 9); n = cnt(); setG(e, 'cash', 3)
for i in range(7):
    if in_shop(): break
    e.press('A', 100); snap()
out(); assert i < 7 and cnt() == n and G(e, 'cash') == 3
# ---- with little money, nobody brings a $200 console
for i in range(6): reset(60); seat(1, 4+i); assert s32('cap') <= 90; e.press('B', 6); e.press('A', 60); out()
# ---- shelf to queue: no detours
for s in range(3):
    for i in range(1, 6): e.write(act+56*i, b'\0')
    tp(e, 160, 94); b = bytearray(56); b[0] = 1; b[1] = 6+s; b[4] = 2; b[5] = 1; b[6] = s; e.write(act+56, bytes(b)); e.write(act+56+16, struct.pack('<hh', (26+26*s)*16, 84*16)); e.write(act+56+48, struct.pack('<h', 2)); pos = lambda: struct.unpack('<hh', e.read(act+56+16, 4)); p = pos(); d = 0; low = 0
    for t in range(500):
        e.run(1); q = pos(); d += abs(q[0]-p[0])+abs(q[1]-p[1]); p = q; low = max(low, q[1]//16)
        if t == 120 and s == 0: snap()
        if e.read(act+56+4, 1)[0] == 4: break
    assert low <= 156 and p[1]//16 == 141 and d//16 <= (p[0]//16-(26+26*s))+70+13+2, (s, low, d//16, p)
    print(f'shelf {s} to queue: {d//16} px in {t} frames')
if A: sheet(I, A[0], 5)
print('counter: prices, hearts, register and routes all check out')
