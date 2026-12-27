"""A battery save written by the v0.0.1 alpha ROM must open in this version with the shop intact."""
from play import *
old = open(f'{ROOT}/tests/fixtures/alpha.sav', 'rb').read(); cash, = struct.unpack_from('<i', old, 36); shop = old[19:30].split(b'\0')[0]
e = Emu(sram=old.ljust(32768, b'\xff')); e.run(330); e.press('START', 20); e.press('A', 80)
o = lambda n, k: e.read(e.sym['G']+OFF[n], k)
assert o('shop', 11).split(b'\0')[0] == shop and G(e, 'cash') == cash, (shop, o('shop', 11), cash, G(e, 'cash'))
assert G(e, 'rent', '<H') in (60, 45, 30) and G(e, 'nstock', 'B') > 0 and struct.unpack('<24h', o('trend', 48))[23] == 100
e.run(40); e.press('A', 60); e.press('A', 60); e.run(120); assert struct.unpack('<I', e.read(e.sym['hgrad'], 4))[0], 'shop did not open'
print('alpha save opens:', shop.decode(), 'cash', cash, 'day', G(e, 'day', '<h'), 'stock', G(e, 'nstock', 'B'))
