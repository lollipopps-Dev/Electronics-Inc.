// Minimal GBA hardware definitions (no SDK required)
#pragma once
#include <stdint.h>
#include <stddef.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32;
typedef int8_t s8; typedef int16_t s16; typedef int32_t s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;
#define IWRAM __attribute__((section(".iwram.text"), long_call, target("arm"), noinline))
#define EWRAM __attribute__((section(".ewram")))
#define ARRAY_LEN(a) ((int)(sizeof(a) / sizeof((a)[0])))
#define R16(a) (*(vu16 *)(0x04000000 + (a)))
#define R32(a) (*(vu32 *)(0x04000000 + (a)))
#define DISPCNT R16(0x00)
#define DISPSTAT R16(0x04)
#define VCOUNT R16(0x06)
#define BGCNT(n) R16(0x08 + (n) * 2)
#define BGHOFS(n) R16(0x10 + (n) * 4)
#define BGVOFS(n) R16(0x12 + (n) * 4)
#define MOSAIC R16(0x4C)
#define BLDCNT R16(0x50)
#define BLDALPHA R16(0x52)
#define BLDY R16(0x54)
#define SND1SWEEP R16(0x60)
#define SND1CNT R16(0x62)
#define SND1FREQ R16(0x64)
#define SND2CNT R16(0x68)
#define SND2FREQ R16(0x6C)
#define SND4CNT R16(0x78)
#define SND4FREQ R16(0x7C)
#define SOUNDCNT_L R16(0x80)
#define SOUNDCNT_H R16(0x82)
#define SOUNDCNT_X R16(0x84)
#define SOUNDBIAS R16(0x88)
#define FIFO_A 0x040000A0
#define FIFO_B 0x040000A4
#define DMASAD(n) R32(0xB0 + (n) * 12)
#define DMADAD(n) R32(0xB4 + (n) * 12)
#define DMACNT(n) R32(0xB8 + (n) * 12)
#define TM0D R16(0x100)
#define TM0CNT R16(0x102)
#define KEYINPUT R16(0x130)
#define IE R16(0x200)
#define IF R16(0x202)
#define WAITCNT R16(0x204)
#define IME R16(0x208)
#define PALRAM ((vu16 *)0x05000000)
#define VRAM 0x06000000
#define OBJVRAM 0x06010000
#define OAMRAM 0x07000000
#define SRAM ((volatile u8 *)0x0E000000)
#define RGB(r, g, b) ((r) | (g) << 5 | (b) << 10)
enum { K_A = 1, K_B = 2, K_SELECT = 4, K_START = 8, K_RIGHT = 16, K_LEFT = 32, K_UP = 64, K_DOWN = 128, K_R = 256, K_L = 512 };
static inline void dma3(const void *s, void *d, u32 bytes) {
  DMASAD(3) = (u32)s; DMADAD(3) = (u32)d; DMACNT(3) = ((bytes + 3) >> 2) | 1u << 31 | 1u << 26;
}
