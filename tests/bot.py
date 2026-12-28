"""Runs a shop for several days with a simple strategy (haggle once, then take the offer).
usage: bot.py LOCATION DAYS [sheet.png|-] [own]   Checks for hangs, bad state, dropped frames and save/continue."""
from play import *
loc, days = int(sys.argv[1]), int(sys.argv[2])
e = Emu(); I = []; snap = lambda: I.append(e.img())
u32 = lambda n: struct.unpack('<I', e.read(e.sym[n], 4))[0]
clk = lambda: u32('clock_t_'); in_shop = lambda: u32('hgrad') != 0
def waiting():
    a = [e.read(e.sym['act']+56*i, 56) for i in range(1, 6)]
    w = [(struct.unpack('<I', b[52:])[0], 9 if b[15] else b[13]) for b in a if b[0] and b[4] == 4]; return min(w)[1] if w else None
intro(e, loc)
if 'own' in sys.argv:                            # the endgame: a finished shop that sells only its own two models
    d = lambda n, *q: n.ljust(11, b'\0')+bytes(q)+struct.pack('<h', 120)
    s = patch(e.sram(), upg=bytes([3]*10), maker=b'\1', nstock=b'\0', cash=struct.pack('<i', 900), des=d(b'POCKET ONE', 1, 3, 3, 0, 1, 0, 1)+d(b'SKY BOX', 12, 9, 8, 6, 2, 3, 1))
    e.close(); e = Emu(sram=s); boot(e); e.press('START', 20); e.press('A', 80); e.press('A', 60); e.press('A', 60); e.run(40); assert in_shop() and G(e, 'maker', 'B') == 1
e.run(60); log = []; haggles = [0, 0]; f0, g0 = e.frame, u32('g_frame'); f, g = e.frame, g0; e.run(400); idle = 400-(u32('g_frame')-g); deals = 0
assert G(e, 'loc', 'B') == loc and G(e, 'day', '<h') == 1
was = [0, 0, 0]; favors = 0; T = [('t_sales', 1), ('t_repair', 1), ('t_arcade', 1), ('t_web', 1), ('t_buys', -1), ('t_upg', -1)]
for d in range(1, days+1):
    morning = G(e, 'cash'); aside = 0
    if d > 1:                                    # morning: buy the two best lots, then an upgrade if rich
        e.run(60); e.press('A', 60); e.run(40); assert in_shop(), 'shop did not open'
        tp(e, 130, 82); e.run(20, 'UP'); e.press('A', 40)
        for i in range(G(e, 'nstock', 'B')):      # stand-in for workbench time: pay for parts, clear the fault
            a = e.sym['G']+OFF['stock']+6*i; fl = e.read(a+2, 1)[0]
            if fl & 1: e.write(a+2, bytes([fl & ~1])); setG(e, 'cash', G(e, 'cash')-10); aside += 10
        for i in range(2):
            if G(e, 'cash') > 150 and G(e, 'nstock', 'B') < 5: e.press('A', 50)
            e.press('DOWN', 6)
        e.press('RIGHT', 8)
        for i in range(10):
            if G(e, 'cash') > 700: e.press('A', 50)
            e.press('DOWN', 6)
        if d == 2: snap()
        e.press('B', 60); e.run(20); tp(e, 160, 94); e.run(4, 'DOWN'); assert in_shop()
    shots = {2500, 5000, 6900} if d == days else set(); t = 0
    while clk() < 7200:
        t += 1; assert t < 6000, 'stuck'
        for s in [s for s in shots if clk() >= s]: shots.discard(s); snap()
        k = waiting()
        if k is None: e.run(20); continue
        e.press('A', 6); e.run(20)
        if in_shop(): continue
        if not choice(e): e.run(16); continue
        if k == 9: favors += 1
        if k == 9: pass                                                       # a regular's favor: say yes
        elif k == 3: e.press('DOWN', 4); e.press('DOWN', 4)              # no repair jobs for this bot
        else: e.press('DOWN', 4); e.press('A', 8); e.press('A', 60)          # say the suggested price
        if k < 3: sold = [G(e, q, '<H') for q in ('n_sold', 'n_bought', 'n_traded')]; haggles[0] += 1; haggles[1] += sold != was; was = sold
        n = 0
        while not in_shop(): e.press('A', 20); n += 1; assert n < 60, 'haggle never ended'
        was = [G(e, q, '<H') for q in ('n_sold', 'n_bought', 'n_traded')]; deals += 1; e.run(16)
    e.run(300); e.run(60); rent = G(e, 'rent', '<H')*(100+12*((d-1)//7))//100; net = sum(G(e, n)*k for n, k in T)-rent
    assert G(e, 'cash')-morning == net-aside, ('the results do not match the register', d, morning, G(e, 'cash'), net, aside)
    if d == days: snap()
    log.append((G(e, 'cash'), G(e, 'earned'), G(e, 'rep', '<h'), G(e, 'nstock', 'B')))
    n = 0
    while G(e, 'day', '<h') == d: e.press('A', 20); n += 1; assert n < 90, 'results never ended'
sr = e.sram(); cash, day = G(e, 'cash'), G(e, 'day', '<h'); e.run(60); snap(); total, drop = e.frame-f0, (e.frame-f0)-(u32('g_frame')-g0)
if len(sys.argv) > 3 and sys.argv[3] != '-': sheet(I, sys.argv[3], 3)
e.close(); e2 = Emu(sram=sr); boot(e2); e2.press('START', 20); e2.press('A', 80); assert (G(e2, 'day', '<h'), G(e2, 'cash')) == (day, cash), 'save did not load'
print(f"loc {loc}: {deals} customers, {favors} favors, deals closed at the suggested price {haggles[1]}/{haggles[0]}, evenings (cash, earned, rep, stock) {log} | dropped {drop}/{total} frames, {idle}/400 while idling in shop | continue ok")
