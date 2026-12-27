"""The repair manual opens by itself once per repair, and SELECT brings it back before the work starts."""
from play import *
e = Emu(); intro(e, 2); e.run(130); assert G(e, 'manual', '<H') == 1, 'the first repair should have shown page one'
hint = lambda: struct.unpack('<H', e.read(e.sym['rp_hint'], 2))[0]
paper = lambda: sum(e.img().getpixel((200, 125))) > 600
for again in (0, 1):
    setG(e, 'nstock', 0, 'B'); e.write(e.sym['G']+OFF['jobs'], struct.pack('<BBBBBxH', 9, 5, 2, 1, 7, 50)); tp(e, 270, 82); e.run(20, 'UP'); e.press('A', 40); n = G(e, 'n_fixed', '<H'); e.press('A', 45)
    assert paper() == (not again), 'manual should show the first time only'
    if again:
        for t in range(3000):                       # play up to the "start the repair" prompt, then ask for the manual
            h = hint(); k = ['SELECT'] if h == 0x8001 else [k for b, k in KEYS.items() if h & b]   # a fresh A is only asked for at the prompt
            e.run(1, *k); e.run(1, *([] if h & 0x8000 else k))
            if paper(): break
        assert paper(), 'SELECT did not open the manual'
    follow(e, lambda: G(e, 'n_fixed', '<H') > n); e.run(30); e.press('A', 60)
    for i in range(3):
        if struct.unpack('<I', e.read(e.sym['hgrad'], 4))[0]: break
        e.press('B', 40)
    assert G(e, 'manual', '<H') == 1 | 1 << 7
print('manual: once per repair, SELECT reopens it')
