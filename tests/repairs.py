"""Plays every fault, start to finish, on every machine and every design body; checks pay, stock and scores. usage: repairs.py [sheet.png] [part/of]"""
from play import *
A = sys.argv[1:]; part, of = (int(q) for q in A.pop().split('/')) if A and '/' in A[-1] else (0, 1)
e = Emu(); I = []; snap = lambda: I.append(e.img()); intro(e, part % 5); e.run(130)
st = e.sym['G']+OFF['stock']; jb = e.sym['G']+OFF['jobs']
def go(n0): follow(e, lambda: G(e, 'n_fixed', '<H') > n0, snap if A else None, 90 if A else 0)
for k in range(part, 40, of):
    assert struct.unpack('<I', e.read(e.sym['hgrad'], 4))[0], 'not back in the shop'
    f = k % 9; setG(e, 'cash', 500); setG(e, 'nstock', 1, 'B'); setG(e, 'upg', 0, 'B')
    e.write(e.sym['G']+OFF['upg']+1, bytes([k % 4])); e.write(e.sym['G']+OFF['upg']+8, bytes([k//4 % 4]))      # bench and toolkit levels
    ty = k
    if k >= 24: ty = 24; e.write(e.sym['G']+OFF['des'], b'TEST\0'.ljust(11, b'\0')+bytes([k-24, 1, 1, 1, 1, 0, 1])+struct.pack('<h', 100))      # one of the player's own
    e.write(st, struct.pack('<BBBBH', ty, 1, 1, f, 10)); job = k % 2
    e.write(jb, struct.pack('<BBBBBxH', ty, 4+k % 18, 2, job, (f+3) % 9, 50))
    tp(e, 270, 82); e.run(20, 'UP'); e.press('A', 40); snap() if A else None
    n = G(e, 'n_fixed', '<H'); c = G(e, 'cash'); e.press('A', 20); go(n); e.run(30); snap() if A else None; got = G(e, 'cash')-c
    fl, cond = e.read(st+2, 1)[0], e.read(st+1, 1)[0]; what = (f+3) % 9 if job else f
    print(f'machine {k:2} fault {what} {"job" if job else "stock"}: cash {got:+}, item cond {cond} broken {fl & 1}')
    assert got >= 50 if job else (cond >= 2 and not fl & 1), 'a clean run should score well'
    e.press('A', 60)
    for i in range(3):
        if struct.unpack('<I', e.read(e.sym['hgrad'], 4))[0]: break
        e.press('B', 40)
if A: sheet(I, A[0], 6)
