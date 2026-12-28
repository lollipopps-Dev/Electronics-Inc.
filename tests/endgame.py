"""Plays the endgame: buys the last upgrade, designs a machine, sells, trades and repairs it, moves to a new street, sells the shop. usage: endgame.py [sheet.png]"""
from play import *
A = sys.argv[1:]; e = Emu(); I = []; snap = lambda: I.append(e.img()) if A else None
u32 = lambda n: struct.unpack('<I', e.read(e.sym[n], 4))[0]; in_shop = lambda: u32('hgrad') != 0
B = lambda n: G(e, n, 'B'); st = e.sym['G']+OFF['stock']
def until(ok, key='A', gap=14, limit=400, every=0):
    for i in range(limit):
        if ok(): return
        if every and i % every == 0: snap()
        e.press(key, gap)
    if A: snap(); sheet(I, A[0], 6)
    raise AssertionError('stuck')
def terminal(tab):
    tp(e, 130, 82); e.run(20, 'UP'); e.press('A', 40)
    for i in range(tab): e.press('RIGHT', 6)
def item(i): return struct.unpack('<BBBBH', e.read(st+6*i, 6))
def seat(kind, look):
    a = e.sym['act']+56; tp(e, 160, 94); b = bytearray(56); b[0] = 1; b[1] = look; b[2] = 1; b[4] = 4; b[5] = 3; b[13] = kind; e.write(a, bytes(b))
    e.write(a+16, struct.pack('<hh', 145*16, 141*16)); e.write(a+48, struct.pack('<h', 2000)); e.run(3); e.press('A', 6); choice(e)
intro(e, 2); e.run(130); snap(); e.write(e.sym['G']+OFF['book'], b'\5'*24)      # a full collection, so nobody brings old machines
# ---- locked at first
terminal(4); snap(); e.press('A', 60); assert not in_shop() and B('moves') == 0; e.press('B', 50); assert in_shop()
# ---- the last upgrade
setG(e, 'cash', 9000); setG(e, 'earned', 20000); e.write(e.sym['G']+OFF['upg'], bytes([3]*9+[2])); terminal(1); e.press('UP', 8); snap(); e.press('A', 40); assert bytes(e.read(e.sym['G']+OFF['upg'], 10)) == bytes([3]*10)
e.press('B', 60); e.run(150); snap(); e.press('A', 20); snap()
until(lambda: G(e, 'nstock', 'B') == 0); until(lambda: e.read(e.sym['G']+OFF['des']+17, 1)[0]); e.run(40); snap()          # clearance, then the studio
assert B('ach') & 1
D = lambda i: e.read(e.sym['G']+OFF['des']+20*i, 20)
for r in range(6):
    o = D(0)[11+r]; e.press('RIGHT', 12); assert D(0)[11+r] != o, f'row {r} does nothing'; e.press('DOWN', 6)
snap(); e.press('A', 50); snap(); e.press('A', 6); e.press('START', 60); snap(); e.press('A', 20); snap()
until(lambda: B('maker')); until(in_shop); e.run(90); snap()
assert B('nstock') == 3 and all(item(i)[0] == 24 for i in range(3)), 'first batch missing'
# ---- build more, and a second model
terminal(0); snap(); c = G(e, 'cash'); e.press('A', 20); assert B('nstock') == 4 and G(e, 'cash') < c; snap()
e.press('DOWN', 6); e.press('A', 60); e.press('SELECT', 20); snap(); e.press('START', 60); e.press('A', 60); assert D(1)[17] == 1, 'second design missing'; snap()
e.press('A', 20); assert item(4)[0] == 25; e.press('RIGHT', 8); e.press('RIGHT', 8); snap(); e.press('B', 60); assert in_shop()
# ---- customers bring and want nothing but these
n = [G(e, k, '<H') for k in ('n_sold', 'n_traded', 'own_sold')]
seat(0, 7); snap(); e.press('A', 6); until(in_shop); assert G(e, 'own_sold', '<H') == n[2]+1
seat(2, 9); snap(); e.press('A', 6); until(in_shop); assert G(e, 'n_traded', '<H') == n[1]+1
seat(3, 11); snap(); e.press('A', 6); until(in_shop); j = e.read(e.sym['G']+OFF['jobs'], 8); assert j[3] == 1 and j[0] >= 24, 'repair job is not one of ours'
seat(1, 12); snap(); e.press('A', 6); until(in_shop); assert all(item(i)[0] >= 24 for i in range(B('nstock')))
tp(e, 270, 82); e.run(20, 'UP'); e.press('A', 40); snap(); k = G(e, 'n_fixed', '<H'); e.press('A', 20); t = [0]
def shot(): t[0] += 1; snap() if t[0] % 9 == 3 else None
follow(e, lambda: G(e, 'n_fixed', '<H') > k, shot if A else None, 30 if A else 0); e.run(30); e.press('A', 60); until(in_shop, 'B', 40)
# ---- day turns over, save and continue keep the brand
day = G(e, 'day', '<h'); tp(e, 160, 192); e.run(6, 'DOWN'); e.press('A', 20); e.press('UP', 6); e.press('A', 200); until(lambda: G(e, 'day', '<h') == day+1, 'A', 20); e.run(60); snap()
sr = e.sram(); d0 = D(0)
e.press('A', 60); until(in_shop, 'A', 40)
# ---- move
loc, cash = B('loc'), G(e, 'cash'); terminal(4); snap(); e.press('A', 60); snap(); e.press('A', 10); e.press('UP', 6); snap(); e.press('A', 60)
for i in range(400):
    if B('moves'): break
    e.run(40, 'A'); e.run(8)
assert B('moves') == 1 and B('loc') != loc and G(e, 'cash') < cash and B('maker') == 1; snap()
day = G(e, 'day', '<h'); until(lambda: G(e, 'day', '<h') == day+1, 'A', 20, every=12); assert B('ach') & 2; until(in_shop, 'A', 40); e.run(60); snap()
# ---- sell the shop, start over
terminal(4); e.press('DOWN', 6); snap(); e.press('A', 80); snap(); e.press('A', 6); e.press('A', 20); e.press('A', 6); snap()
until(lambda: B('sold_shops') == 1 or e.press('UP', 4), 'A', 24, every=5) ; snap()
assert B('maker') == 0 and sum(e.read(e.sym['G']+OFF['upg'], 10)) == 0 and 300 <= G(e, 'cash') <= 1500 and B('ach') & 4 and G(e, 'day', '<h') == 0
e.run(60); snap(); e.close()
# ---- trophies are on the title screen, and the last morning's save still opens
q = Emu(sram=sr); boot(q); e = q; e.run(30); snap(); e.press('START', 20); e.press('A', 80); assert B('maker') == 1 and D(0)[:18] == d0[:18]; e.run(40); snap()
if A: sheet(I, A[0], 6)
print('endgame: maxed out, own brand, move and sale all work;', len(I), 'screens')
