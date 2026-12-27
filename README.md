<div align="center">

<img src="docs/media/title.gif" width="480" alt="Electronics Inc. title screen: a neon handheld shop in the rain">

# ELECTRONICS INC.

**Run a retro handheld shop on your Game Boy Advance.**<br>
Buy it broken. Fix it up. Haggle hard. Light up the neon.

[![Version](https://img.shields.io/badge/version-0.0.1_alpha-f04cc0)](CHANGELOG.md)
[![Platform](https://img.shields.io/badge/platform-Game_Boy_Advance-7a44d0)](#play-it)
[![RetroArch](https://img.shields.io/badge/RetroArch-mGBA_core-3e96ec)](#play-it)
[![License](https://img.shields.io/badge/license-MIT-20c0b0)](LICENSE)

[**Download the ROM**](rom/ElectronicsInc-v0.0.1-alpha.gba?raw=true) · [Play it](#play-it) · [How to play](#how-to-play) · [Build it](#build-it-yourself)

</div>

---

It's 1998. Rain on the roof, a cardboard box in the attic, and a dozen dead handhelds inside. You pick up a soldering iron, one of them chimes back to life, and just like that you have a business plan.

**Electronics Inc.** is an original, open source homebrew game for the Game Boy Advance. It is written from scratch in C, with its own engine, pixel art and soundtrack.

<table>
<tr>
<td width="50%"><img src="docs/media/shop.gif" alt="Walking around a fully upgraded shop"></td>
<td width="50%"><img src="docs/media/haggle.png" alt="Haggling with a customer at the counter"></td>
</tr>
<tr>
<td align="center"><b>Run the floor</b></td>
<td align="center"><b>Haggle face to face</b></td>
</tr>
<tr>
<td><img src="docs/media/repair.png" alt="Soldering minigame"></td>
<td><img src="docs/media/location.png" alt="Choosing where to open the shop"></td>
</tr>
<tr>
<td align="center"><b>Repair by hand</b></td>
<td align="center"><b>Pick your street</b></td>
</tr>
</table>

## Features

- **Buy, sell, trade and repair.** Every customer wants something different, and every one of them has a limit. Push the price, but watch their hearts.
- **Three repair minigames.** Solder joints, scrub corroded contacts, and seat ribbon cables. Better work means better pay.
- **A playable intro.** Fix your first handheld, choose a name and a look, sign a lease, and see your shop's name go up in neon.
- **Three locations**, each with its own rent, crowd, colors, view and music.
- **18 upgrades you can see.** Six parts of the shop, three tiers each, from cardboard boxes to a row of arcade cabinets and a claw machine.
- **12 fictional handhelds** in five conditions, plus rare gold editions, on a market that moves every day.
- **A living day.** The light through the window shifts from morning to sunset to neon night while customers browse, queue and play the arcade.
- **Battery saves** every morning.

### Locations

| | Rent per day | Crowd | What to expect |
|---|:---:|:---:|---|
| **Neon Downtown** | $60 | ★★★ | Lots of buyers with little patience |
| **Harbor Boardwalk** | $45 | ★★☆ | Tourists who overpay, more trades, more gold finds |
| **Maple Hill** | $30 | ★☆☆ | Cheap, patient, and full of repair jobs |

<div align="center">
<img src="docs/media/shop0.png" width="32%" alt="Neon Downtown shop"> <img src="docs/media/shop1.png" width="32%" alt="Harbor Boardwalk shop"> <img src="docs/media/shop2.png" width="32%" alt="Maple Hill shop">
</div>

## Play it

1. Download [**`ElectronicsInc-v0.0.1-alpha.gba`**](rom/ElectronicsInc-v0.0.1-alpha.gba?raw=true) (8.3 MB).
2. In **RetroArch**, open *Online Updater → Core Downloader* and install **Nintendo - Game Boy Advance (mGBA)**.
3. Choose *Load Content*, select the ROM, and pick the mGBA core.

No BIOS file is needed. For crisp pixels, turn on *Settings → Video → Scaling → Integer Scale*.

> **Saving:** the game saves on its own each morning. RetroArch writes that save to disk when you close the content, so use *Close Content* or quit normally instead of killing the app.

Tested on RetroArch with the mGBA core. Other GBA emulators and flash cartridges should work, but have not been tested yet.

### Controls

| Button | In the shop | In menus |
|---|---|---|
| **D-Pad** | Walk | Move / change price |
| **A** | Interact, serve | Confirm |
| **B** | Hold to run | Back |
| **L / R** | | Switch tabs |
| **SELECT** | Open the stock room | |
| **START** | Pause, stats, help | Confirm a name |

## How to play

1. **Serve the queue.** Stand behind the counter and press **A**. The bubble shows what each customer wants: a bag to buy, **$** to sell, arrows to trade, a wrench for a repair.
2. **Haggle.** Their first offer is never their best. Ask for a little more each time. An outrageous price costs two hearts, and at zero they walk out.
3. **Use the workbench.** Broken stock sells for less than half its value. Fix it, or raise its condition, before you sell. Customer jobs are due within two days.
4. **Read the morning paper.** It tells you what is hot and what to buy cheap.
5. **Reinvest at the terminal** by the window: order stock, buy upgrades, book ads.
6. **Pay the rent.** Three nights in a row in debt and the lease is gone.

Climb from *Garage Seller* to *Electronics Inc.*

## Under the hood

| Hardware feature | How the game uses it |
|---|---|
| Mode 0, four layers | Text canvas, overhead objects, room, and a parallax skyline behind the windows |
| HBlank DMA | Per-scanline sky gradients that follow the time of day |
| Alpha blending | Neon and lamp glow |
| Affine sprites | Spinning and zooming handhelds, breathing sign light |
| Mosaic | Transitions between locations |
| Palette animation | Flickering neon, arcade screens, dusk tint |
| Direct Sound, both FIFOs | Stereo music streamed from ROM at 21 kHz |
| PSG channels | Sound effects, on top of the music |
| SRAM | Checksummed battery save |

There are no third-party game libraries. The startup code, linker script, renderer, mixer setup and tools are all in this repository. Every sprite, tile and song is generated by the Python scripts in [`tools/`](tools).

## Build it yourself

You need `make`, the Arm bare-metal GCC toolchain with newlib, and Python 3 with Pillow and NumPy.

```sh
# Debian / Ubuntu
sudo apt install make gcc-arm-none-eabi libnewlib-arm-none-eabi python3-pil python3-numpy
make -j4
```

The ROM lands in `build/`. The first build also draws the art and renders the music.

### Tests

The tests drive the ROM on the same mGBA libretro core that RetroArch uses (`sudo apt install libretro-mgba`).

```sh
python3 tests/bot.py 0 4      # play 4 days downtown, then check save and continue
python3 tests/repairs.py      # beat all three repair minigames
python3 tests/audio.py        # music never drops out and loops cleanly
```

### Project layout

```
rom/      ready-to-play ROM
src/      game and engine (C, plus a small startup file)
tools/    art, music and ROM header generators (Python)
tests/    headless emulator harness and play bots
docs/     README media
```

## Roadmap

This is an early alpha. Ideas for what comes next:

- [ ] Regular customers with stories and requests
- [ ] Games, accessories and custom shells
- [ ] Hire staff
- [ ] A second branch in another location
- [ ] Multiple save slots
- [ ] Testing on real hardware

Found a bug? [Open an issue](../../issues) with your location, the day number and what you were doing.

## Legal

Electronics Inc. is an unofficial fan-made homebrew game. It is not affiliated with or endorsed by Nintendo or any other hardware maker. All handhelds, shops and characters in the game are fictional. "Game Boy Advance" is a trademark of Nintendo.

Released under the [MIT License](LICENSE).
