"""Shared helpers for scripted play."""
import sys, os, struct; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import *
OFF = {}   # field offsets of `Save G`, mirrored from src/game.h
def layout():
    o = 0
    def f(n, sz, al=None):
        nonlocal o; al = al or min(sz, 4); o = (o+al-1)//al*al; OFF[n] = o; o += sz
    f('magic', 4); f('rng', 4); f('owner', 11, 1); f('shop', 11, 1); f('look', 1); f('loc', 1); f('music', 1); f('manual', 2); f('cash', 4); f('earned', 4); f('day', 2); f('rep', 2)
    f('upg', 10, 1); f('nstock', 1); f('ad', 1); f('strikes', 1); f('rank', 1); f('stock', 18*6, 2); f('jobs', 4*8, 2); f('lots', 4*6, 2); f('lot_sold', 1); f('event', 1); f('hot', 1); f('cold', 1); f('trend', 48, 2); f('coins', 2)
    f('n_sold', 2); f('n_bought', 2); f('n_traded', 2); f('n_fixed', 2); f('rent', 2); f('seen', 4)
    for n in ('t_sales', 't_buys', 't_repair', 't_arcade', 't_upg', 't_web'): f(n, 4)
    OFF.update(ach=324, des=328, maker=328+6*20, moves=329+6*20, sold_shops=330+6*20, tips=331+6*20, lease_day=332+6*20, own_sold=334+6*20)
    o = 456; N = 18
    for n, sz, al in (('bond', N, 1), ('met', N, 1), ('mem_type', N, 1), ('mem_kind', N, 1), ('story', 24, 2), ('goal', 18, 2), ('goal_until', 2, 2), ('goals_done', 2, 2), ('goal_weeks', 1, 1), ('staff', 1, 1), ('staff_task', 1, 1), ('staff_days', 1, 1), ('book', 24, 1), ('shown', 30, 2), ('case_on', 1, 1)):
        o = (o+al-1)//al*al; OFF[n] = o; o += sz
    OFF['sum'] = (o+3)//4*4
layout()
def G(e, n, fmt='<i'): return struct.unpack(fmt, e.read(e.sym['G']+OFF[n], struct.calcsize(fmt)))[0]
def setG(e, n, v, fmt='<i'): e.write(e.sym['G']+OFF[n], struct.pack(fmt, v))
KEYS = {1: 'A', 16: 'RIGHT', 32: 'LEFT', 64: 'UP', 128: 'DOWN'}
def follow(e, until, snap=None, every=0, limit=6000, clumsy=0):
    """play a repair by following the game's own hint (rp_hint) until until() is true; clumsy = ignore it every nth frame"""
    prev = 0
    for t in range(limit):
        h = struct.unpack('<H', e.read(e.sym['rp_hint'], 2))[0]; k = [n for b, n in KEYS.items() if h & b]
        if h & 0x8000 and prev: k = []
        if clumsy and t % clumsy == 0: k = []
        e.run(1, *k); prev = bool(k)
        if every and t % every == 0: snap()
        if until(): return t
    raise AssertionError('repair never finished')
def boot(e):
    """skip the opening and wait until the title asks for START"""
    for i in range(60):
        if e.read(e.sym['title_ready'], 1)[0]: return
        e.press('START', 30)
    raise AssertionError('title never became ready')
def intro(e, loc=0, snap=lambda: None, name=('RIGHT', 'A', 'DOWN', 'A', 'R', 'A')):
    boot(e); e.press('START', 20); e.press('START', 10); e.run(110); snap()
    def talk(n):
        for i in range(n): e.press('A', 6); e.press('A', 10)
    talk(2); e.run(40)
    for k in name: e.press(k)
    snap(); e.press('START', 60); snap()                                    # -> pick a street
    for i in range(loc): e.press('RIGHT', 30); snap()
    e.press('A', 10); snap(); e.press('UP', 4); e.press('A', 60); e.press('A', 8); snap(); e.press('A', 8); e.press('A', 6); snap(); e.press('A', 12); snap()   # landlord names a price
    for i in range(9):                                                      # offer; repeat what the slider suggests until agreed
        if G(e, 'rent', '<H') != 50: break
        e.press('A', 10); e.press('A', 6); snap() if i == 0 else None; e.press('A', 10)
    assert G(e, 'rent', '<H') != 50, 'no deal with the landlord'
    talk(2); e.run(70)
    for k in ('RIGHT', 'RIGHT', 'A', 'DOWN', 'A', 'RIGHT', 'A', 'A', 'UP', 'A'): e.press(k)
    snap(); e.press('START', 45); snap(); e.run(60, 'A'); snap(); e.run(100, 'A'); e.run(28); snap(); e.press('A', 60)      # sign, stamp
    snap(); e.run(50); snap(); e.press('A', 6); e.press('A', 6); snap(); e.press('A', 100); snap(); e.run(40); e.press('A', 60); snap()  # SOLD, bye, lights
    e.press('A', 30); n = G(e, 'n_fixed', '<H'); follow(e, lambda: G(e, 'n_fixed', '<H') > n); e.run(40); snap()       # first repair -> news
    e.press('A', 30); snap(); e.press('A', 60); snap()
def patch(sr, end=None, **raw):
    """Edits fields of a save (raw bytes per field) and signs it again.  end = where the checksum sits."""
    end = end or OFF['sum']; s = bytearray(sr); h = 2166136261
    for k, v in raw.items(): s[OFF[k]:OFF[k]+len(v)] = v
    for b in s[:end]: h = (h ^ b)*16777619 & 0xffffffff
    s[end:end+4] = struct.pack('<I', h); return bytes(s)
def choice(e, limit=900):
    """wait for the ACCEPT / HAGGLE menu, reading past greetings"""
    for t in range(limit):
        if e.read(e.sym['hag_ready'], 1)[0]: e.run(2); return True
        if t > 20 and struct.unpack('<I', e.read(e.sym['hgrad'], 4))[0]: return False      # back in the shop without one
        e.run(1, *(['A'] if t % 40 == 39 else []))
    raise AssertionError('no choice came up')
def tp(e, x, y): e.write(e.sym['act']+16, struct.pack('<hh', x*16, y*16))     # teleport the player (tests only)
