"""Shared helpers for scripted play."""
import sys, os, struct; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import *
OFF = {}   # field offsets of `Save G`, mirrored from src/game.h
def layout():
    o = 0
    def f(n, sz, al=None):
        nonlocal o; al = al or min(sz, 4); o = (o+al-1)//al*al; OFF[n] = o; o += sz
    f('magic', 4); f('rng', 4); f('owner', 11, 1); f('shop', 11, 1); f('look', 1); f('loc', 1); f('music', 1); f('cash', 4); f('earned', 4); f('day', 2); f('rep', 2)
    f('upg', 6, 1); f('nstock', 1); f('ad', 1); f('strikes', 1); f('rank', 1); f('stock', 18*6, 2); f('jobs', 4*6, 2); f('lots', 4*6, 2); f('lot_sold', 1); f('event', 1); f('hot', 1); f('cold', 1); f('trend', 24, 2); f('coins', 2)
layout()
def G(e, n, fmt='<i'): return struct.unpack(fmt, e.read(e.sym['G']+OFF[n], struct.calcsize(fmt)))[0]
def setG(e, n, v, fmt='<i'): e.write(e.sym['G']+OFF[n], struct.pack(fmt, v))
def intro(e, loc=0, snap=lambda: None):
    e.run(330); e.press('START', 20); e.press('START', 10); e.run(140)
    for i in range(3): e.press('A', 4); e.run(6); snap(); e.press('A', 10)
    e.run(60); snap(); e.run(100)                       # iron reveal, then the first repair
    for i in range(3): e.run(43, 'A'); e.run(4); snap(); e.run(50)
    e.run(60); snap(); e.run(110)
    for i in range(2): e.press('A', 6); e.press('A', 10)
    e.run(50); snap()
    for k in ('RIGHT', 'A', 'DOWN', 'A', 'R', 'A'): e.press(k)
    snap(); e.press('START', 60); snap()
    for i in range(loc): e.press('RIGHT', 30); snap()
    e.press('A', 10); snap(); e.press('UP', 4); e.press('A', 50)
    for k in ('RIGHT', 'RIGHT', 'A', 'DOWN', 'A', 'RIGHT', 'A', 'A', 'UP', 'A'): e.press(k)
    snap(); e.press('START', 60); snap(); e.run(100); snap(); e.run(30); e.press('A', 60); snap()   # sign lights up -> news
    e.press('A', 30); snap(); e.press('A', 60); snap()
def tp(e, x, y): e.write(e.sym['act']+16, struct.pack('<hh', x*16, y*16))     # teleport the player (tests only)
