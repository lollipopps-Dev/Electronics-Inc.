"""Sanity-check the scores: melodies must fit their loops, and long notes must sit well on the chord."""
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', 'tools'))
import gen_audio as g
bad = 0
g.Song.finish = lambda s, *a: s
real = g.mel
for name, fn in g.SONGS:
    calls = []; chords = {}
    g.mel = lambda s, st, txt, f, tr=0: calls.append((st, txt))
    op, ok = g.Song.pad, g.Song.keys
    def rec(o):
        def f(s, st, ln, notes, *a, **k): chords.setdefault(int(st)//16, set()).update(n % 12 for n in notes)
        return f
    g.Song.pad, g.Song.keys = rec(op), rec(ok); s = fn(); g.Song.pad, g.Song.keys = op, ok
    for st, txt in calls:
        t = st
        for tok in txt.split():
            a, _, l = tok.partition(':'); l = float(l or 2)
            if a != '.' and l >= 4:
                n = g.N[a[:-1]]; c = chords.get(int(t)//16 % s.bars, set())
                clash = [x for x in c if (n-x) % 12 == 1]      # minor ninth above a chord tone
                if n not in c and clash: print(f"{name}: bar {int(t)//16} {tok} rubs against {sorted(c)}"); bad += 1
            t += l
        if t > s.bars*16: print(f"{name}: melody overruns loop by {t-s.bars*16} steps"); bad += 1
        print(f"{name}: melody {st}..{t:g} of {s.bars*16}")
sys.exit(bad > 0)
