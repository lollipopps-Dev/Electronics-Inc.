"""Records the title track past its loop point: must never drop out, and the second pass must match the first."""
from play import *
import re
e = Emu(audio=True); e.run(340); a0 = sum(len(x) for x in e.aud)//2; e.run(60*52); m = np.concatenate(e.aud).reshape(-1, 2).astype(float)[a0:].mean(1)
w = 3276; rms = [m[i:i+w].std() for i in range(0, len(m)-w, w)]
frames = int(re.search(r'mus_title_r, (\d+)', open(f'{ROOT}/build/gen/music.h').read()).group(1)); exp = frames*280896/2**24*32768
q = m[:131072]; n = 1 << 22; c = np.fft.irfft(np.fft.rfft(m, n)*np.conj(np.fft.rfft(q, n)), n)[:len(m)-len(q)]; c[:200000] = 0; k = int(c.argmax())
r = np.corrcoef(q, m[k:k+len(q)])[0, 1]
print(f'quietest 0.1 s rms {min(rms):.0f}, median {np.median(rms):.0f}; loop found at {k/32768:.3f} s, expected {exp/32768:.3f} s, match {r:.3f}')
assert r > .9 and abs(k-exp) < 200 and min(rms) > 100
