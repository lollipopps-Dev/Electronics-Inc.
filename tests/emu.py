"""Headless libretro frontend: runs the ROM on the same mGBA core RetroArch uses."""
import ctypes as C, subprocess, os, glob
import numpy as np
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
CORE = os.environ.get('MGBA_CORE', '/usr/lib/x86_64-linux-gnu/libretro/mgba_libretro.so')
ROM = os.environ.get('ROM') or max(glob.glob(f'{ROOT}/build/*.gba'), key=os.path.getmtime)
BTN = {'B': 0, 'SELECT': 2, 'START': 3, 'UP': 4, 'DOWN': 5, 'LEFT': 6, 'RIGHT': 7, 'A': 8, 'L': 10, 'R': 11}
class GameInfo(C.Structure): _fields_ = [('path', C.c_char_p), ('data', C.c_void_p), ('size', C.c_size_t), ('meta', C.c_char_p)]
class Desc(C.Structure): _fields_ = [('flags', C.c_uint64), ('ptr', C.c_void_p), ('offset', C.c_size_t), ('start', C.c_size_t), ('select', C.c_size_t), ('disconnect', C.c_size_t), ('len', C.c_size_t), ('space', C.c_char_p)]
class Map(C.Structure): _fields_ = [('d', C.POINTER(Desc)), ('n', C.c_uint)]
ENV = C.CFUNCTYPE(C.c_bool, C.c_uint, C.c_void_p); VID = C.CFUNCTYPE(None, C.c_void_p, C.c_uint, C.c_uint, C.c_size_t)
AUD = C.CFUNCTYPE(None, C.c_int16, C.c_int16); AUB = C.CFUNCTYPE(C.c_size_t, C.POINTER(C.c_int16), C.c_size_t); POL = C.CFUNCTYPE(None); INP = C.CFUNCTYPE(C.c_int16, C.c_uint, C.c_uint, C.c_uint, C.c_uint)
class Emu:
    def __init__(s, sram=None, audio=False):
        s.keys = set(); s.fb = None; s.fmt = 0; s.aud = []; s.rec = audio; s.regions = []; s.frame = 0; s.shape = (160, 240)
        s.dir = C.c_char_p(b'/tmp')
        L = s.L = C.CDLL(CORE)
        s.cb = [ENV(s._env), VID(s._vid), AUD(lambda l, r: None), AUB(s._aub), POL(lambda: None), INP(lambda p, d, i, b: int(d == 1 and b in s.keys))]
        for f, c in zip(('environment', 'video_refresh', 'audio_sample', 'audio_sample_batch', 'input_poll', 'input_state'), s.cb): getattr(L, 'retro_set_'+f)(c)
        L.retro_init(); s.rom = open(ROM, 'rb').read(); s.buf = C.create_string_buffer(s.rom, len(s.rom))
        gi = GameInfo(ROM.encode(), C.cast(s.buf, C.c_void_p), len(s.rom), None); assert L.retro_load_game(C.byref(gi)), 'core rejected the ROM'
        L.retro_get_memory_data.restype = C.c_void_p; L.retro_get_memory_size.restype = C.c_size_t
        s.sym = {l.split()[2]: int(l.split()[0], 16) for l in subprocess.check_output(['arm-none-eabi-nm', f'{ROOT}/build/game.elf'], text=True).splitlines() if len(l.split()) == 3}
        if sram: s.sram(sram)
    def _env(s, cmd, p):
        cmd &= 0xFFFF
        if cmd == 10: s.fmt = C.cast(p, C.POINTER(C.c_int))[0]; return True
        if cmd in (9, 31, 30): C.cast(p, C.POINTER(C.c_char_p))[0] = b'/tmp'; return True
        if cmd == 36: m = C.cast(p, C.POINTER(Map))[0]; s.regions = [(m.d[i].start, m.d[i].len, m.d[i].ptr) for i in range(m.n)]; return True
        return False
    def _vid(s, d, w, h, pitch):
        if d and s.want: s.fb = (C.string_at(d, pitch*h), w, h, pitch)
    def _aub(s, d, n):
        if s.rec: s.aud.append(np.ctypeslib.as_array(d, (n*2,)).copy())
        return n
    want = True
    def run(s, n=1, *keys):
        s.keys = {BTN[k] for k in keys}
        for i in range(n): s.want = i == n-1; s.L.retro_run(); s.frame += 1
        s.keys = set()
    def press(s, k, after=6): s.run(3, k); s.run(after)
    def img(s):
        from PIL import Image
        b, w, h, p = s.fb
        if s.fmt == 1: a = np.frombuffer(b, np.uint8).reshape(h, p)[:, :w*4].reshape(h, w, 4)[:, :, [2, 1, 0]]
        else:
            v = np.frombuffer(b, np.uint16).reshape(h, p//2)[:, :w].astype(int); g = 63 if s.fmt == 2 else 31
            a = np.stack([(v >> (11 if g == 63 else 10) & 31)*255//31, (v >> 5 & g)*255//g, (v & 31)*255//31], -1).astype(np.uint8)
        return Image.fromarray(a.copy(), 'RGB')
    def read(s, addr, n):
        for st, ln, p in s.regions:
            if st <= addr < st+ln: return C.string_at(p+addr-st, n)
        raise KeyError(hex(addr))
    def write(s, addr, data):
        for st, ln, p in s.regions:
            if st <= addr < st+ln: C.memmove(p+addr-st, bytes(data), len(data)); return
        raise KeyError(hex(addr))
    def sram(s, data=None):
        p, n = s.L.retro_get_memory_data(0), s.L.retro_get_memory_size(0)
        if data: C.memmove(p, data, min(len(data), n))
        return C.string_at(p, n)
    def close(s): s.L.retro_unload_game(); s.L.retro_deinit()
def sheet(ims, path, cols=4, k=2):
    from PIL import Image
    S = Image.new('RGB', (cols*244, -(-len(ims)//cols)*164))
    for i, im in enumerate(ims): S.paste(im, (i % cols*244, i//cols*164))
    S.resize((S.width*k, S.height*k), 0).save(path)
