#!/usr/bin/env python3
"""Fills in the cartridge header (boot logo + complement checksum) so the ROM boots everywhere."""
import sys, zlib
LOGO = bytes.fromhex("24FFAE51699AA2213D84820A84E409AD11248B98C0817F21A352BE199309CE2010464A4AF82731EC58C7E83382E3CEBF85F4DF94CE4B09C194568AC01372A7FC"
 "9F844D73A3CA9A615897A327FC039876231DC7610304AE56BF38840040A70EFDFF52FE036F9530F197FBC08560D68025A963BE03014E38E2F9A234FFBB3E0344"
 "780090CB88113A9465C07C6387F03CAFD625E48B380AAC7221D4F807")
assert len(LOGO) == 156 and zlib.crc32(LOGO) == 0xD0BEB55E, "logo data corrupt"
p = sys.argv[1]; d = bytearray(open(p, 'rb').read())
d[4:160] = LOGO; d[0xBD] = (-sum(d[0xA0:0xBD]) - 0x19) & 0xFF
d += b'\xff' * (-len(d) % 65536)
open(p, 'wb').write(d); print(f"{p}: {len(d)/1048576:.2f} MB, title {bytes(d[0xA0:0xAC])!r}")
