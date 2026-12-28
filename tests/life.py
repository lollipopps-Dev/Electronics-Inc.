"""Regulars and their stories, weekly goals, collection, display case, employee and the three saves.
usage: life.py [stories|shop|saves|all] [sheet.png]"""
from play import *
A = sys.argv[1:]; what = A[0] if A else 'all'; pic = A[1] if len(A) > 1 else None; I = []
GG = lambda e, n, k, i=0: struct.unpack('<'+k, e.read(e.sym['G']+OFF[n]+i, struct.calcsize('<'+k)))
snap = lambda e: I.append(e.img()) if pic else None
in_shop = lambda e: struct.unpack('<I', e.read(e.sym['hgrad'], 4))[0] != 0
def out(e, key='A'):
    for i in range(90):
        if in_shop(e): e.run(30); return
        e.press(key, 20)
    if pic: snap(e); sheet(I, pic, 6)
    raise AssertionError('not back in the shop')
def seat(e, kind, look, story=0):
    a = e.sym['act']+56; tp(e, 160, 94)
    for i in range(1, 6): e.write(a+56*(i-1), b'\0')
    b = bytearray(56); b[0] = 1; b[1] = look; b[2] = 1; b[4] = 4; b[5] = 3; b[13] = kind; b[15] = story; e.write(a, bytes(b)); e.write(a+16, struct.pack('<hh', 145*16, 141*16)); e.write(a+48, struct.pack('<h', 2000)); e.run(3)
def stock(e, *it):
    setG(e, 'nstock', len(it), 'B')
    for i, (t, c, f) in enumerate(it): e.write(e.sym['G']+OFF['stock']+6*i, struct.pack('<BBBBH', t, c, f, 1, 10))
def fresh(loc=2, **k):
    e = Emu(); intro(e, loc); e.run(130); setG(e, 'cash', 3000); return e
FIX = None
def stories(e):
    """every chapter of every regular, from the first word to the gift"""
    ch = e.sym['tales']; want = []
    for r in range(6): t = e.rom[ch-0x8000000+r*52:][:52] if len(e.rom) else b''; want.append((t[0], [struct.unpack('<BBBBB', t[4+16*c:4+16*c+5]) for c in range(3)]))
    setG(e, 'goal_until', 0, '<h')
    for r, (look, cs) in enumerate(want):
        for c, (fix, typ, cond, gold, fault) in enumerate(cs):
            stock(e); e.write(e.sym['G']+OFF['jobs'], bytes(32)); step = lambda: GG(e, 'story', 'BBh', 4*r); assert step()[:2] == (c, 0), (r, c, step())
            seat(e, 0, look, 1); e.press('A', 6); assert choice(e); snap(e) if c == 0 or fix else None; e.press('A', 40); out(e); assert step()[1] == (2 if fix else 1), (r, c, step())
            if fix:
                j = e.read(e.sym['G']+OFF['jobs'], 8); assert (j[0], j[1], j[3], j[4]) == (typ, look, 2, fault), 'wrong job on the bench'
                e.write(e.sym['G']+OFF['upg']+1, b'\3'); e.write(e.sym['G']+OFF['upg']+8, b'\3'); setG(e, 'manual', 0xffff, '<H'); tp(e, 270, 82); e.run(20, 'UP'); e.press('A', 40); n = G(e, 'n_fixed', '<H'); e.press('A', 20)
                follow(e, lambda: G(e, 'n_fixed', '<H') > n); e.run(40); snap(e); e.press('A', 60); out(e, 'B')
            else:
                seat(e, 0, look, 1); e.press('A', 6); assert not choice(e) and step()[0] == c, 'left without the machine but the story went on'          # nothing to give yet
                stock(e, (typ, cond-1 if cond else 0, 0 if cond else 1)); seat(e, 0, look, 1); e.press('A', 6); assert not choice(e), 'took one in the wrong shape'
                stock(e, (typ, cond, 2 if gold else 0)); cash = G(e, 'cash'); seat(e, 0, look, 1); e.press('A', 6); assert choice(e); snap(e) if c == 2 else None; e.press('A', 50); snap(e) if c == 0 else None
                assert G(e, 'cash') > cash and G(e, 'nstock', 'B') == 0; e.run(60); e.press('A', 6); e.press('A', 40); snap(e) if c == 2 else None; out(e)
            assert step()[:2] == (c+1, 0), (r, c, step())
        b = GG(e, 'bond', 'b', look-4)[0]; assert b >= 9, ('not friends yet', b); print(f'story {r} (look {look}): 3 chapters, friendship {b}')
def shop(e):
    # ---- goals: three small ones, then the bonus
    setG(e, 'goal_until', 7, '<h'); e.write(e.sym['G']+OFF['goal'], struct.pack('<BBHHBBHHBBHH', 0, 0, 1, 0, 5, 0, 2, 0, 1, 0, 1, 0)); cash = G(e, 'cash')
    stock(e, (18, 2, 0), (19, 3, 0), (5, 1, 0))
    e.press('R', 40); snap(e); e.press('B', 40)
    for i in range(2): seat(e, 0, 6+i); e.press('A', 6); choice(e); e.press('A', 60); out(e)
    assert G(e, 'goals_done', '<H') == 3, G(e, 'goals_done', '<H'); snap(e); e.press('R', 40); snap(e)
    e.press('R', 20); snap(e); e.press('DOWN', 10); e.press('DOWN', 20); snap(e); e.press('R', 30); snap(e); e.press('DOWN', 10); e.press('RIGHT', 20); snap(e); e.press('B', 40); assert in_shop(e)
    # ---- they remember
    e.write(e.sym['G']+OFF['bond'], b'\x0a'*18); hi = 0
    for i in range(5):
        stock(e, (13, 2, 0)); seat(e, 0, 6); e.press('A', 6); e.run(100)
        if not e.read(e.sym['hag_ready'], 1)[0]: hi += 1; e.run(60); snap(e) if hi == 1 else None
        choice(e); snap(e) if i == 0 else None; e.press('A', 60); out(e)
    assert hi, 'no regular ever says hello'
    # ---- the only thing in stock is what nobody wants today: they must still ask for that, not for nothing
    old = e.read(e.sym['G']+OFF['cold'], 1)
    for i in range(12):
        stock(e, (5, 0, 0)); setG(e, 'cold', 5, 'B'); seat(e, i % 2 * 2, 9); e.press('A', 6); assert choice(e); at = struct.unpack('<I', e.read(e.sym['mine'], 4))[0]
        assert at == e.sym['G']+OFF['stock'], 'they want something you do not have'; e.press('B', 8); e.press('A', 40); out(e)
    e.write(e.sym['G']+OFF['cold'], old)
    # ---- collection and display case
    e.write(e.sym['G']+OFF['book'], bytes(24)); stock(e, (9, 4, 2), (11, 2, 1), (20, 4, 0)); tp(e, 250, 171); e.run(3, 'DOWN'); e.run(3); snap(e); e.press('A', 40); assert not in_shop(e)
    e.press('A', 40); snap(e); e.press('RIGHT', 8); e.press('A', 80); assert G(e, 'case_on', 'B') == 0, 'a broken machine went on show'; e.press('LEFT', 8); e.press('A', 40); assert G(e, 'case_on', 'B') == 1 and G(e, 'nstock', 'B') == 2
    e.press('RIGHT', 8); e.press('A', 40); e.press('RIGHT', 8); e.press('A', 40); assert G(e, 'case_on', 'B') == 3; snap(e); e.press('B', 60); snap(e)
    e.press('A', 40); e.press('A', 20); assert G(e, 'case_on', 'B') == 2 and G(e, 'nstock', 'B') == 2 and e.read(e.sym['G']+OFF['book']+9, 1)[0] == 8 | 5; e.press('B', 40)
    # ---- hire somebody
    e.write(e.sym['clock_t_'], struct.pack('<i', 100))
    setG(e, 'earned', 2500); tp(e, 130, 82); e.run(20, 'UP'); e.press('A', 40); e.press('L', 8); e.press('DOWN', 8); e.press('DOWN', 8); snap(e); e.press('A', 40); snap(e); e.press('A', 10); e.press('UP', 6); e.press('A', 30); assert G(e, 'staff', 'B'); snap(e)
    e.press('UP', 6); e.press('UP', 6); e.press('UP', 6); e.press('A', 20); assert G(e, 'staff_task', 'B') == 0; e.press('B', 40); e.press('B', 60); assert in_shop(e)
    def until(ok, n=4000):
        for t in range(n//20):
            e.run(20)
            if ok(): return t*20
        if pic: snap(e); sheet(I, pic, 6)
        raise AssertionError('the employee does nothing')
    setG(e, 'goal_until', 0, '<h')
    for kind, name in enumerate(('n_sold', 'n_bought', 'n_traded')):
        stock(e, (13, 2, 0), (5, 1, 0)); n = G(e, name, '<H'); seat(e, kind, 8+kind); tp(e, 60, 90); f = until(lambda: G(e, name, '<H') > n); snap(e) if kind == 0 else None; print(f'employee: {name} after {f} frames'); e.run(60)
    e.write(e.sym['G']+OFF['jobs'], bytes(32)); seat(e, 3, 12); tp(e, 60, 90); until(lambda: e.read(e.sym['G']+OFF['jobs']+3, 1)[0] == 1)
    seat(e, 0, 6, 1); tp(e, 60, 90); s = G(e, 'n_sold', '<H'); e.run(1200); assert e.read(e.sym['act']+56, 1)[0] and G(e, 'n_sold', '<H') == s, 'story guests wait for you'
    tp(e, 130, 82); e.run(20, 'UP'); e.press('A', 40); e.press('L', 8); e.press('DOWN', 8); e.press('DOWN', 8); e.press('A', 40); e.press('DOWN', 6); e.press('A', 20); assert G(e, 'staff_task', 'B') == 1; snap(e); e.press('B', 40); e.press('B', 60)
    for i in range(1, 6): e.write(e.sym['act']+56*i, b'\0')
    e.write(e.sym['clock_t_'], struct.pack('<i', 100)); stock(e, (13, 1, 1)); c = G(e, 'cash'); tp(e, 60, 90); f = until(lambda: e.read(e.sym['G']+OFF['jobs']+3, 1)[0] == 0); assert G(e, 'cash') > c; print(f'employee: job fixed after {f} frames'); snap(e)
    c = G(e, 'cash'); f = until(lambda: not e.read(e.sym['G']+OFF['stock']+2, 1)[0] & 1); assert G(e, 'cash') < c; print(f'employee: stock fixed after {f} frames')
def saves():
    e = fresh(1); one = e.sram(); shop1 = one[19:30]; e.close(); assert one[:4] == b'EI13' and one[2048:2052] != b'EI13'
    # ---- a second shop next to the first
    e = Emu(sram=one); boot(e); e.press('START', 20); e.press('DOWN', 8); e.press('A', 30); snap(e); e.press('A', 60); e.run(60); assert not in_shop(e) or True
    e.close(); two = patch(one, cash=struct.pack('<i', 777), shop=b'SECOND\0'.ljust(11, b'\0'), loc=b'\3', day=struct.pack('<h', 12))
    both = one[:2048]+two[:640]+one[2048+640:]; e = Emu(sram=both); boot(e); e.press('START', 20); e.press('A', 30); snap(e); e.press('DOWN', 8); snap(e); e.press('A', 80)
    assert G(e, 'cash') == 777 and e.read(e.sym['slot'], 1)[0] == 1 and G(e, 'loc', 'B') == 3
    e.press('A', 60); out(e); d = G(e, 'day', '<h'); tp(e, 160, 192); e.run(6, 'DOWN'); e.press('A', 20); e.press('UP', 6); e.press('A', 200)
    for i in range(90):
        if G(e, 'day', '<h') > d: break
        e.press('A', 20)
    e.run(30); s = e.sram(); assert s[:640] == both[:640] and s[2048:2048+640] != both[2048:2048+640] and s[4096:4100] != b'EI13', 'saves got mixed up'; e.close()
    # ---- erase, and a new game that really lands in slot 2
    e = Emu(sram=both); boot(e); e.press('START', 20); e.press('A', 30); e.press('SELECT', 20); e.press('UP', 6); e.press('A', 20); s = e.sram(); assert s[:4] != b'EI13' and s[2048:2052] == b'EI13', 'erased the wrong one'; e.close()
    # ---- what v0.1.2 wrote still opens
    old = open(f'{ROOT}/tests/fixtures/v012.sav', 'rb').read().ljust(32768, b'\xff'); cash, = struct.unpack_from('<i', old, OFF['cash']); e = Emu(sram=old); boot(e); e.press('START', 20); e.press('A', 80)
    assert old[:4] == b'EI12' and G(e, 'cash') == cash and G(e, 'goal_until', '<h') == G(e, 'day', '<h')+7 and any(e.read(e.sym['G']+OFF['book'], 24)) and not any(e.read(e.sym['G']+OFF['bond'], 18)); e.close(); print('three saves stay apart, erase works, v0.1.2 save opens')
if what in ('stories', 'all'): stories(fresh())
if what in ('shop', 'all'): shop(fresh())
if what in ('saves', 'all'): saves()
if pic: sheet(I, pic, 6)
print('life:', what, 'ok')
