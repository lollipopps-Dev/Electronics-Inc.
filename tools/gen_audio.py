#!/usr/bin/env python3
"""Synthesises the soundtrack: seamless stereo loops, signed 8-bit, 21024 Hz (352 samples per GBA frame).
usage: gen_audio.py OUTDIR [--wav]"""
import sys, os, wave
import numpy as np
from concurrent.futures import ProcessPoolExecutor
SR = 21024; FR = 352
N = {n: i for i, n in enumerate("C C# D D# E F F# G G# A A# B".split())}
Q = {'': (0,4,7), 'm': (0,3,7), 'maj7': (0,4,7,11), 'm7': (0,3,7,10), '7': (0,4,7,10), 'maj9': (0,4,7,11,14), 'm9': (0,3,7,10,14), '9': (0,4,7,10,14), 'sus': (0,5,7,10), '6': (0,4,7,9), '7b9': (0,4,7,10,13)}
hz = lambda m: 440*2**((m-69)/12)

def lp(x, fc, res=0.0):
    """FFT low-pass with a gentle resonant bump"""
    F = np.fft.rfft(x); f = np.fft.rfftfreq(len(x), 1/SR); g = 1/np.sqrt(1+(f/fc)**6)
    if res: g = g*(1+res*np.exp(-((f-fc)/(fc*.25))**2))
    return np.fft.irfft(F*g, len(x))
def hp(x, fc):
    F = np.fft.rfft(x); f = np.fft.rfftfreq(len(x), 1/SR); return np.fft.irfft(F*(f/fc)**2/(1+(f/fc)**2), len(x))
def env(n, a, d, s, r, hold):
    t = np.arange(n)/SR; e = np.minimum(1, t/max(a, 1e-4)); e = np.where(t > a, s+(1-s)*np.exp(-(t-a)/d), e)
    return e*np.where(t > hold, np.exp(-(t-hold)/r), 1)
def osc(kind, f, n, ph=0., vib=0.):
    t = np.arange(n)/SR; p = f*t+ph
    if vib: p = p+vib*f/5/6.28*np.sin(2*np.pi*5*t)*np.minimum(1, t*2)
    if kind == 'sin': return np.sin(2*np.pi*p)
    o = np.zeros(n); H = max(1, min(24, int(SR*.45/f)))         # band-limited additive
    for h in range(1, H+1):
        if kind == 'saw': o += np.sin(2*np.pi*h*p)/h*.6
        elif kind == 'sq' and h & 1: o += np.sin(2*np.pi*h*p)/h*.8
        elif kind == 'pul': o += np.sin(np.pi*h*.25)*np.cos(2*np.pi*h*p)/h*.9
        elif kind == 'tri' and h & 1: o += (-1)**(h//2)*np.sin(2*np.pi*h*p)/h**2
    return o

class Song:
    def __init__(s, bpm, bars, seed=0):
        s.frames = round(bars*4*60/bpm*SR/FR); s.n = s.frames*FR; s.step = s.n/(bars*16); s.bars = bars
        s.L = np.zeros(s.n+SR*4); s.R = np.zeros(s.n+SR*4); s.sL = np.zeros_like(s.L); s.sR = np.zeros_like(s.R); s.rng = np.random.default_rng(seed); s.duck = np.ones(s.n+SR*4)
    def at(s, st): return int(round(st*s.step))
    def add(s, st, x, v=1., pan=0., send=0.):
        i = s.at(st); x = x*v; l, r = x*(1-max(0, pan)), x*(1+min(0, pan))
        s.L[i:i+len(x)] += l; s.R[i:i+len(x)] += r; s.sL[i:i+len(x)] += l*send; s.sR[i:i+len(x)] += r*send
    def pad(s, st, ln, notes, v=.09, fc=1500, kind='saw'):
        n = int(ln*s.step)+SR
        for k, m in enumerate(notes):
            for d, pn in ((-.06, -.7), (.07, .7)):
                x = lp(osc(kind, hz(m+d), n, s.rng.random()), fc)*env(n, .12, .5, .8, .25, ln*s.step/SR); s.add(st, x, v, pn, .35)
    def keys(s, st, ln, notes, v=.13, strum=.012):
        n = int(ln*s.step)+SR//2
        for k, m in enumerate(notes):
            t = np.arange(n)/SR; f = hz(m); x = np.sin(2*np.pi*f*t+1.6*np.exp(-t*5)*np.sin(2*np.pi*f*t)+.35*np.exp(-t*18)*np.sin(2*np.pi*f*7*t))
            x *= env(n, .004, .9, .15, .12, ln*s.step/SR)*(1+.12*np.sin(2*np.pi*4.5*t)); s.add(st+k*strum*SR/s.step, x, v, (k-1.5)*.2, .22)
    def bass(s, st, ln, m, v=.34, fc=520, kind='saw'):
        n = int(ln*s.step)+SR//10; x = lp(osc(kind, hz(m), n), fc, .5)+.5*osc('sin', hz(m), n); s.add(st, x*env(n, .005, .35, .55, .03, ln*s.step/SR), v)
    def pluck(s, st, m, v=.1, pan=0., kind='pul', d=.16, send=.45, fc=5200):
        n = int(SR*d*5); x = lp(osc(kind, hz(m), n), fc)*env(n, .003, d, 0, .05, 9); s.add(st, x, v, pan, send)
    def mallet(s, st, m, v=.16, pan=0.):
        n = SR; t = np.arange(n)/SR; f = hz(m); s.add(st, (np.sin(2*np.pi*f*t)*np.exp(-t*5.5)+.35*np.sin(2*np.pi*f*3.93*t)*np.exp(-t*22))*np.minimum(1, t*600), v, pan, .3)
    def lead(s, st, ln, m, v=.13, kind='sq', fc=3000, pan=.1):
        n = int(ln*s.step)+SR//4; x = lp(osc(kind, hz(m), n, vib=.012)+.5*osc(kind, hz(m+.06), n, .3), fc)*env(n, .015, .5, .65, .09, ln*s.step/SR); s.add(st, x, v, pan, .5)
    def kick(s, st, v=.75):
        n = SR//4; t = np.arange(n)/SR; s.add(st, np.sin(2*np.pi*(46*t+11*(1-np.exp(-t*32))/1.6))*np.exp(-t*13)+.15*np.exp(-t*300)*s.rng.normal(size=n), v)
        i = s.at(st); d = int(.22*SR); s.duck[i:i+d] = np.minimum(s.duck[i:i+d], .5+.5*np.linspace(0, 1, d)**.7)
    def snare(s, st, v=.32, clap=False):
        n = SR//4; t = np.arange(n)/SR; x = hp(s.rng.normal(size=n), 900)*np.exp(-t*(20 if not clap else 24))*.6
        if clap: x *= 1+.8*np.sign(np.sin(2*np.pi*45*t))*(t < .035)
        else: x += np.sin(2*np.pi*185*t)*np.exp(-t*28)*.8
        s.add(st, x, v, 0, .25)
    def hat(s, st, v=.1, op=False, pan=.25):
        n = SR//5; t = np.arange(n)/SR; s.add(st, hp(s.rng.normal(size=n), 6000)*np.exp(-t*(16 if op else 70)), v, pan)
    def shaker(s, st, v=.05): n = SR//10; t = np.arange(n)/SR; s.add(st, hp(s.rng.normal(size=n), 4500)*np.sin(np.pi*np.minimum(1, t*14)), v, -.35)
    def finish(s, drive=1.35):
        n = s.n
        def wrap(a): b = a[:n].copy(); b[:len(a)-n] += a[n:]; return b
        L, R, a, b = map(wrap, (s.L, s.R, s.sL, s.sR)); dl = int(3*s.step)
        for k in range(1, 5): g = .42**k; L += np.roll(b if k & 1 else a, dl*k)*g; R += np.roll(a if k & 1 else b, dl*k)*g   # ping-pong delay
        for j, (d, g) in enumerate(((1553, .2), (2411, .16), (3467, .13), (4801, .1), (6733, .07))): L += np.roll(lp(b if j & 1 else a, 3500), d)*g; R += np.roll(lp(a if j & 1 else b, 3500), d+197)*g
        out = []
        pk = np.percentile(np.abs(np.concatenate([L, R])), 99.6)
        for x in (L, R):
            x = np.tanh(hp(np.tile(x, 3), 28)[n:2*n]/pk*drive)*.93*127; q = np.zeros(n, np.int8); e = 0.; d = s.rng.random(n)-.5
            for i in range(n): w = x[i]-e*.55+d[i]*.6; v = int(max(-128, min(127, round(w)))); e = v-x[i]; e = max(-2, min(2, e)); q[i] = v
            out.append(q)
        return s.frames, out

def ch(name, oct_=4, inv=0):
    r = name[:2] if name[1:2] == '#' else name[0]; root = N[r]+12*(oct_+1); ns = [root+i for i in Q[name[len(r):]]]
    for _ in range(inv): ns = ns[1:]+[ns[0]+12]
    return ns
def root(name, o=2): r = name[:2] if name[1:2] == '#' else name[0]; return N[r]+12*(o+1)
def mel(s, st, txt, fn, tr=0):
    """'note:len' tokens, '.' = rest"""
    for tok in txt.split():
        a, _, l = tok.partition(':'); l = float(l or 2)
        if a != '.': nm = a[:-1]; fn(st, l, N[nm]+12*(int(a[-1])+1)+tr)
        st += l

def title():
    s = Song(96, 16, 1); P = ['Fmaj7','G','Am7','Em7','Fmaj7','G','Cmaj7','C']*2
    for b, c in enumerate(P):
        t = b*16; nt = ch(c, 3, 1)+[ch(c, 4)[1]]; s.pad(t, 16, nt, .075, 1300+(b//8)*700)
        for i in range(8): s.bass(t+i*2, 1.7, root(c, 2)+(12 if i % 4 == 3 else 0), .27, 480+(b//8)*200)
        ar = ch(c, 4)+[ch(c, 5)[0]]
        for i in range(16): s.pluck(t+i, ar[(i*3) % len(ar)]+(12 if i % 8 > 5 else 0), .062, .5*(-1)**i)
        if b >= 2: [s.kick(t+i, .62) for i in (0, 4, 8, 12)]; [s.hat(t+i+2, .07, True) for i in (0, 4, 8, 12)]
        if b >= 4: s.snare(t+4, .3, True); s.snare(t+12, .3, True)
        if b in (7, 15): [s.snare(t+i, .12+.03*(i-8)) for i in range(10, 16)]
    m = "A5:6 G5:2 E5:4 C5:4 D5:6 E5:2 G5:4 D5:4 E5:10 . C5:2 D5:2 E5:4 D5:4 B4:8 "
    mel(s, 64, "C6:6 B5:2 A5:4 G5:4 B5:6 A5:2 G5:4 D5:4 E5:12 G5:4 E5:12 .:4", lambda a, l, n: s.lead(a, l, n, .1))
    mel(s, 128, "A5:6 G5:2 E5:4 C5:4 D5:6 E5:2 G5:4 B5:4 C6:6 B5:2 A5:4 E5:4 G5:12 .:4 A5:6 B5:2 C6:4 E6:4 D6:6 C6:2 B5:4 G5:4 C6:16 .:4 G5:4 A5:4 B5:4", lambda a, l, n: s.lead(a, l, n, .115, 'saw', 3600))
    return s.finish()

def shop0():      # neon downtown: night-drive city pop
    s = Song(104, 16, 2); P = ['Fmaj9','E7','Am9','Gm9','Fmaj9','E7','Am9','C9']*2
    for b, c in enumerate(P):
        t = b*16; v = ch(c, 3, 1)
        for q, l in ((0, 3), (3, 2), (6, 4), (11, 2), (14, 1.5)): s.keys(t+q, l, v, .075 if q else .095)
        r = root(c, 2); [s.bass(t+q, l, r+o, .33, 600) for q, l, o in ((0, 2.5, 0), (3, 1, 12), (4, 1.5, 0), (6, 1.6, 7), (8, 2, 0), (11, 1, 12), (12, 1.5, 10 if c != 'Fmaj9' else 7), (14, 1.6, 12))]
        s.kick(t); s.kick(t+7, .5); s.kick(t+8 if b % 2 == 0 else t+10, .65); s.snare(t+4, .28, True); s.snare(t+12, .28, True)
        for i in range(16): s.hat(t+i+(.12 if i & 1 else 0), (.075, .03, .055, .035)[i % 4], i % 8 == 6)
        if b >= 8: s.pad(t, 16, ch(c, 4)[:4], .03, 2400)
    mel(s, 0, ".:4 C5:2 E5:2 G5:3 A5:3 E5:2 .:4 D5:2 E5:2 G#5:3 B5:3 D6:2 C6:6 B5:2 A5:4 E5:4 .:4 D5:2 F5:2 A5:3 A#5:3 A5:2 .:4 C5:2 E5:2 G5:3 A5:3 C6:2 B5:6 G#5:2 E5:4 D5:4 E5:12 .:4", lambda a, l, n: s.pluck(a, n, .13, .15, 'tri', .35, .4))
    mel(s, 128, "A5:3 G5:3 E5:2 C5:2 E5:2 G5:4 G#5:3 B5:3 E6:2 D6:4 B5:4 C6:3 B5:3 A5:2 E5:2 G5:2 A5:4 A#5:4 A5:4 F5:4 D5:4 A5:3 G5:3 E5:2 G5:2 A5:2 C6:4 D6:3 C6:3 B5:2 G#5:2 B5:2 E6:4 C6:12 B5:2 A5:2 G5:8 E5:8", lambda a, l, n: s.lead(a, l, n, .085, 'sq', 2600))
    return s.finish(1.25)

def shop1():      # harbor boardwalk: breezy bossa
    s = Song(112, 16, 3); P = ['Gmaj9','Em9','Am9','D9','Gmaj9','Bm7','Cmaj9','D9']*2
    for b, c in enumerate(P):
        t = b*16; v = ch(c, 3, 1)
        for q, l in (((0, 2), (3, 2), (6, 3), (10, 2), (13, 2)) if b % 2 == 0 else ((2, 2), (5, 2), (8, 3), (12, 2))): s.keys(t+q, l, v, .08, .02)
        r = root(c, 2); [s.bass(t+q, l, r+o, .33, 380, 'tri') for q, l, o in ((0, 5, 0), (6, 1.8, 7), (8, 5, 7 if c[0] != 'D' else 0), (14, 1.8, 0))]
        s.kick(t, .5); s.kick(t+6, .35); s.kick(t+8, .5); s.kick(t+14, .35)
        for q in ((0, 3, 6, 10, 13) if b % 2 == 0 else (2, 5, 8, 12)): n = SR//12; tt = np.arange(n)/SR; s.add(t+q, np.sin(2*np.pi*1650*tt)*np.exp(-tt*90), .11, -.3, .3)
        for i in range(16): s.shaker(t+i, .06 if i % 4 == 2 else .035)
        if b >= 8: s.pad(t, 16, ch(c, 4)[:4], .028, 2000)
    A = "D5:3 B4:3 G4:2 A4:2 B4:2 D5:4 E5:3 D5:3 B4:2 G4:8 C5:3 E5:3 G5:2 E5:2 C5:2 A4:4 F#5:3 E5:3 D5:2 A4:8 "
    B = "B5:3 A5:3 G5:2 D5:2 E5:2 G5:4 F#5:3 D5:3 B4:2 F#5:8 E5:3 G5:3 B5:2 C6:2 B5:2 G5:4 A5:4 F#5:4 D5:8 "
    mel(s, 0, A+B, lambda a, l, n: s.mallet(a, n, .2, .2)); mel(s, 128, B+A.replace("G4:8", "F#4:8"), lambda a, l, n: (s.mallet(a, n, .2, .25), s.pluck(a, n+12, .035, -.4, 'tri', .2)))
    return s.finish(1.25)

def shop2():      # maple hill: rainy-day lofi
    s = Song(84, 12, 4); P = ['D#maj9','D7','Gm9','F9','D#maj9','Cm9','Dm7','Gm9','D#maj9','D7','Gm9','Cm9']
    for b, c in enumerate(P):
        t = b*16; v = ch(c, 3, 1); s.keys(t, 7, v, .1, .03); s.keys(t+7, 3, v[1:], .06); s.keys(t+10.2, 5, v, .08, .03)
        r = root(c, 2); s.bass(t, 5.5, r, .36, 300, 'tri'); s.bass(t+7, 2, r, .3, 300, 'tri'); s.bass(t+10, 3.5, r+7, .3, 300, 'tri'); s.bass(t+14, 1.6, r+12, .26, 300, 'tri')
        s.kick(t, .62); s.kick(t+7.2, .45); s.kick(t+10, .55); s.snare(t+4.1, .24); s.snare(t+12.1, .24)
        for i in range(0, 16, 2): s.hat(t+i+(.45 if i % 4 == 2 else 0), .06 if i % 4 else .04)
    mel(s, 0, ".:2 A#4:2 D5:4 G5:4 F5:4 F#5:6 D5:2 C5:4 A4:4 A#4:10 .:2 D5:4 C5:6 A4:2 F4:8 .:2 G4:2 A#4:4 D5:4 G5:4 D#5:6 D5:2 C5:4 G4:4 F5:4 D5:4 A4:4 C5:4 A#4:12 .:4 G5:6 F5:2 D5:4 A#4:4 A5:6 F#5:2 D5:8 A#5:4 A5:4 G5:4 D5:4 D#5:4 D5:4 C5:8", lambda a, l, n: s.pluck(a, n, .15, .1, 'tri', .5, .5, 2600))
    c = lp(s.rng.normal(size=len(s.L)), 2500)*.008; k = s.rng.random(len(s.L)) > .9996; s.L += c+k*.05; s.R += np.roll(c, 999)+np.roll(k, 500)*.05
    return s.finish(1.2)

def shop3():      # starlight mall: glossy food-court groove
    s = Song(98, 16, 8); P = ['Cmaj9','Am9','Dm9','G9','Cmaj9','Em7','Fmaj9','G9']*2
    for b, c in enumerate(P):
        t = b*16; v = ch(c, 3, 1); s.pad(t, 16, ch(c, 3, 2), .032, 1500)
        for q, l in ((2, 1.5), (6, 1.5), (9, 1), (10, 1.5), (14, 1.5)): s.keys(t+q, l, v, .085, .02)
        r = root(c, 2); [s.bass(t+q, l, r+o, .32, 520) for q, l, o in ((0, 2, 0), (3, .9, 0), (4, 1, 12), (7, .9, 7), (8, 2, 0), (11, .9, 12), (12, 1, 7), (14, 1.2, 12))]
        [s.kick(t+q, .58) for q in (0, 4, 8, 12)]; s.snare(t+4, .2, True); s.snare(t+12, .2, True)
        for i in range(0, 16, 2): s.hat(t+i, .07 if i % 4 == 2 else .035, i % 4 == 2)
        if b >= 8:
            ar = ch(c, 4)
            for i in range(16): s.pluck(t+i, ar[(i*2+i//4) % len(ar)]+12, .035, .5*(-1)**i, 'sq', .08, .4, 4200)
    mel(s, 0, "G5:3 E5:3 G5:2 B5:4 G5:4 A5:3 G5:3 E5:2 C5:8 F5:3 A5:3 C6:2 A5:4 F5:4 D5:6 B4:2 G4:8 E5:3 G5:3 E5:2 D5:4 C5:4 B4:3 D5:3 G5:2 E5:8 A5:3 G5:3 F5:2 C5:4 A4:4 B4:4 D5:4 G5:8", lambda a, l, n: s.mallet(a, n, .17, .2))
    mel(s, 128, "C6:6 B5:2 G5:4 E5:4 A5:6 G5:2 E5:8 F5:4 A5:4 D6:4 C6:4 B5:12 .:4 G5:4 C6:4 E6:4 D6:4 B5:6 G5:2 E5:8 A5:4 C6:4 A5:4 F5:4 G5:6 A5:2 B5:8", lambda a, l, n: s.lead(a, l, n, .08, 'sq', 2800))
    return s.finish(1.25)

def shop4():      # frostpine: snowed-in music box
    s = Song(80, 12, 9); P = ['Dmaj9','Bm7','Gmaj9','A','Dmaj9','F#m7','Gmaj9','Gm9','Dmaj9','Bm7','Em9','A']
    for b, c in enumerate(P):
        t = b*16; v = ch(c, 3, 1); s.keys(t, 7, v, .085, .03); s.keys(t+8, 7, v, .07, .03); s.pad(t, 16, v, .034, 1300)
        r = root(c, 2); s.bass(t, 7, r, .33, 300, 'tri'); s.bass(t+8, 5, r+7, .28, 300, 'tri'); s.bass(t+14, 1.7, r+12, .22, 300, 'tri')
        ar = ch(c, 5)
        for i in range(8): s.mallet(t+i*2, ar[(0, 2, 1, 3, 2, 1, 3, 2)[i] % len(ar)], .045, .5*(-1)**i)
        s.kick(t, .5); s.kick(t+8, .4); s.snare(t+4.1, .15); s.snare(t+12.1, .15)
        for i in range(0, 16, 2): s.shaker(t+i, .05 if i % 4 == 2 else .025)
    mel(s, 0, "F#5:6 E5:2 D5:4 A4:4 B4:4 D5:4 F#5:8 G5:6 F#5:2 D5:4 B4:4 C#5:8 E5:8 F#5:4 A5:4 F#5:4 D5:4 E5:4 C#5:4 A4:8 B4:4 D5:4 G5:4 F#5:4 F5:8 D5:8 A5:6 F#5:2 E5:4 D5:4 F#5:4 D5:4 B4:8 G5:4 F#5:4 E5:4 B4:4 C#5:4 E5:4 A5:8", lambda a, l, n: s.pluck(a, n, .14, .1, 'tri', .5, .5, 3000))
    return s.finish(1.2)

def bench():      # repair focus: pulsing arps
    s = Song(124, 12, 5); P = ['Am9','Am9','Fmaj7','G','Am9','Am9','Dm7','Em7','Fmaj7','G','Am9','E7']
    for b, c in enumerate(P):
        t = b*16; ar = ch(c, 4)+[ch(c, 5)[0], ch(c, 5)[1]]
        for i in range(16): s.pluck(t+i, ar[(0, 2, 4, 1, 3, 2, 5, 1)[i % 8] % len(ar)], .085 if i % 4 else .11, .55*(-1)**i, 'sq', .1, .5, 3800)
        [s.bass(t+i, .8, root(c, 2)+(12 if i % 4 == 2 else 0), .27, 700) for i in range(0, 16) if i % 4 != 0]
        s.pad(t, 16, ch(c, 3, 1), .035, 1100)
        [s.kick(t+i, .6) for i in (0, 4, 8, 12)]; [s.hat(t+i+2, .06, True) for i in (0, 4, 8, 12)]; [s.hat(t+i, .03) for i in range(16)]
        if b >= 4: s.snare(t+4, .22, True); s.snare(t+12, .22, True)
    mel(s, 64, "E5:8 A5:8 G5:6 E5:2 C5:8 F5:8 A5:8 B5:6 G5:2 E5:8 C6:8 A5:8 B5:8 D6:8 C6:6 B5:2 A5:8 G#5:8 E5:8", lambda a, l, n: s.lead(a, l, n, .07, 'saw', 2400))
    return s.finish(1.25)

def night():      # closing time
    s = Song(72, 8, 6); P = ['Cmaj9','Am9','Fmaj9','G9','Em7','Am9','Dm9','G9']
    for b, c in enumerate(P):
        t = b*16; s.pad(t, 16, ch(c, 3, 1), .05, 1200); v = ch(c, 4)
        for i, k in enumerate((0, 1, 2, 3, 2, 1, 2, 3)): s.keys(t+i*2, 5, [v[k % len(v)]], .13)
        s.bass(t, 14, root(c, 2), .26, 260, 'tri')
    mel(s, 0, ".:8 G5:4 E5:4 D5:4 C5:12 .:4 A5:4 G5:4 E5:4 F5:6 E5:2 D5:8 B4:4 E5:4 G5:8 A5:4 G5:4 E5:8 F5:4 A5:4 C6:8 B5:12 .:4", lambda a, l, n: s.mallet(a, n, .16, .2))
    return s.finish(1.1)

SONGS = [('title', title), ('shop0', shop0), ('shop1', shop1), ('shop2', shop2), ('shop3', shop3), ('shop4', shop4), ('bench', bench), ('night', night)]
def run(i): return SONGS[i][1]()
if __name__ == '__main__':
    out = sys.argv[1]; os.makedirs(out, exist_ok=True)
    with ProcessPoolExecutor() as ex: res = list(ex.map(run, range(len(SONGS))))
    with open(f'{out}/music.s', 'w') as a, open(f'{out}/music.h', 'w') as h:
        a.write('.section .rodata.music,"a",%progbits\n'); h.write('// generated by tools/gen_audio.py\n#pragma once\n'); tab = ''
        for (n, _), (fr, (L, R)) in zip(SONGS, res):
            for c, d in (('l', L), ('r', R)):
                open(f'{out}/mus_{n}_{c}.bin', 'wb').write(d.tobytes()+d[:1024].tobytes()); a.write(f'.balign 4\n.global mus_{n}_{c}\nmus_{n}_{c}:\n.incbin "{out}/mus_{n}_{c}.bin"\n'); h.write(f'extern const signed char mus_{n}_{c}[];\n')
            tab += f'  {{mus_{n}_l, mus_{n}_r, {fr}}}, \\\n'; print(n, fr/59.73, 's')
            if '--wav' in sys.argv:
                w = wave.open(f'{out}/{n}.wav', 'wb'); w.setparams((2, 2, SR, 0, 'NONE', '')); w.writeframes((np.stack([L, R], 1).astype(np.int16)*200).tobytes()); w.close()
        h.write('enum { ' + ', '.join('MUS_'+n.upper() for n, _ in SONGS) + ', MUS_COUNT };\n#define MUSIC_TABLE { \\\n' + tab + '}\n')
