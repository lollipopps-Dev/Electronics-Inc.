"""Every machine must look buildable: controls clear of the screen, nothing outside the shell, screws on the back."""
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', 'tools'))
from art_chars import *
grow = lambda q, t: ~erode(~q, t) if t else q
bad = 0
for i, d in enumerate(DEV):
    for n, gap, rim in ((96, 1, 2), (64, 1, 1)):
        sh, scr, bt = layers(i, n); m = sh.a >= 0; b = bt.a >= 0; q = scr.a >= 0; pad = np.pad(m, 4)
        inside = erode(pad, rim)[4:-4, 4:-4]; edge = lambda z: z[0].any() or z[-1].any() or z[:, 0].any() or z[:, -1].any()
        for what, count in (('controls touch the screen', (grow(b, gap) & q).sum()), ('controls leave the shell', (b & ~inside).sum()), ('screen leaves the shell', (q & ~inside).sum()), ('no controls', not b.any()), ('stray outline', edge(b) or edge(q))):
            if count: print(f'{d[0]} at {n}px: {what} ({int(count)} px)'); bad += 1
        line = m & ~erode(pad, 1)[4:-4, 4:-4]                      # the rim itself must be the dark outline all the way round
        if (sh.a[line] != c('K0')).any(): print(f'{d[0]} at {n}px: outline broken ({int((sh.a[line] != c("K0")).sum())} px)'); bad += 1
    p = parts(i); out = p[5].a >= 0
    if (out != (p[0].a >= 0)[:, ::-1]).any() or not all(out[y, x] for x, y in p[7]) or len(set(p[7])) < 4: print(d[0], 'back does not match the front'); bad += 1
print('machines checked:', len(DEV), 'problems:', bad); sys.exit(bad > 0)
