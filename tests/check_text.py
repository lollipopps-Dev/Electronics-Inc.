"""Every line shown on the repair bench must fit its panel."""
import re, sys, os; sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', 'tools'))
from pix import glyph
R = os.path.join(os.path.dirname(__file__), '..', 'src')
icon = {k: chr(int(v, 8)) for k, v in re.findall(r'#define (I_\w+) "\\(\d+)"', open(f'{R}/engine.h').read())}
width = lambda s: sum(glyph(ord(ch)).shape[1]+1 for ch in s)
LIT = r'(?:"(?:[^"\\]|\\.)*"|I_\w+)(?:\s*(?:"(?:[^"\\]|\\.)*"|I_\w+))*'
src = open(f'{R}/scene_repair.c').read(); bad = n = 0
for m in re.finditer(LIT, src):
    s = ''.join(icon[t] if t.startswith('I_') else t[1:-1] for t in re.findall(r'"(?:[^"\\]|\\.)*"|I_\w+', m[0]))
    s = s.replace('%s', 'BUTTONS').replace('%d', '100').replace('%%', '%'); n += 1
    if width(s) > 222: print(width(s), repr(s)); bad += 1
print('lines checked:', n, 'too long:', bad); sys.exit(bad > 0)
