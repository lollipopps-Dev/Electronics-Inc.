<div align="center">

<img src="docs/media/title.gif" width="480" alt="Electronics Inc. title screen: a neon handheld shop in the rain">

# ELECTRONICS INC.

**Run a retro handheld shop on your Game Boy Advance.**<br>
Buy it broken. Fix it up. Haggle hard. Light up the neon.

[![Version](https://img.shields.io/badge/version-1.0.0-f04cc0)](CHANGELOG.md)
[![Platform](https://img.shields.io/badge/platform-Game_Boy_Advance-7a44d0)](#play-it)
[![RetroArch](https://img.shields.io/badge/RetroArch-mGBA_core-3e96ec)](#play-it)
[![License](https://img.shields.io/badge/license-MIT-20c0b0)](LICENSE)

[**Download the ROM**](rom/ElectronicsInc-v1.0.0.gba?raw=true) · [What's new](#whats-new) · [Play it](#play-it) · [How to play](#how-to-play) · [Build it](#build-it-yourself)

</div>

---

It's 1998 and everyone is throwing out their old handhelds. You have a toolbox, $300 in a coffee tin, and a plan. Talk a landlord down, sign the lease, hang the SOLD sign, and switch on the neon.

**Electronics Inc.** is an original, open source homebrew game for the Game Boy Advance. It is written from scratch in C, with its own engine, pixel art and soundtrack.

<table>
<tr>
<td width="50%"><img src="docs/media/shop.gif" alt="Walking around a fully upgraded shop"></td>
<td width="50%"><img src="docs/media/haggle.png" alt="Haggling with a customer while a card shows the profit"></td>
</tr>
<tr>
<td align="center"><b>Run the floor</b></td>
<td align="center"><b>Haggle face to face</b></td>
</tr>
<tr>
<td><img src="docs/media/repair.gif" alt="Taking a handheld apart, fixing the button pads and putting it back together"></td>
<td><img src="docs/media/location.png" alt="Choosing where to open the shop"></td>
</tr>
<tr>
<td align="center"><b>Take it apart, fix it, rebuild it</b></td>
<td align="center"><b>Pick your street</b></td>
</tr>
</table>

## What's new

### v1.0.0

| | |
|---|---|
| **Regulars** | All 18 customers remember you and what you did for them. Treat them well and they pay more and stay patient. Treat them badly and they go cold |
| **Six stories** | Six regulars ask for favors over three chapters each, with a gift at the end |
| **Weekly goals** | Three small goals every week, with a triple bonus for the last one |
| **Notebook** | Press **L** or **R** in the shop for your goals, the people you know and your collection |
| **Collection and display case** | Find all 24 machines, note their best condition and gold editions, and show off five of them |
| **An employee** | Hire someone to serve customers or fix machines while you do something else |
| **Three saves** | Run three shops side by side |
| **Three new trophies** | Good Neighbor, Full Set and On a Roll |

<div align="center">
<img src="docs/media/story.png" width="49%" alt="A regular asking for a favor"> <img src="docs/media/floor.png" width="49%" alt="The display case on the shop floor">
</div>

<div align="center">
<img src="docs/media/goals.png" width="32%" alt="Weekly goals and favors in the notebook"> <img src="docs/media/people.png" width="32%" alt="The people page with friendship hearts"> <img src="docs/media/collection.png" width="32%" alt="The collection page"><br>
<img src="docs/media/case.png" width="32%" alt="Choosing what goes in the display case"> <img src="docs/media/staff.png" width="32%" alt="Giving your employee a task"> <img src="docs/media/saves.png" width="32%" alt="Three save slots">
</div>

<details>
<summary><b>Earlier versions</b></summary>

### v0.1.2 Beta

| | |
|---|---|
| **Honest deal card** | Shows your cash before and after every deal. Green is money in hand, yellow is money you still have to earn |
| **Short on cash?** | Customers settle for what you have if it's close. If not, it costs a heart and they leave in the end |
| **Fair suggestions** | The starred price is always one they'll accept |
| **Shorter walks** | Customers go straight from the shelves to the counter |
| **A real cash register** | Redrawn with a drawer, keypad, receipt and customer display |

### v0.1.1 Beta

| | |
|---|---|
| **Your own brand** | Max out every upgrade, then design, build, sell, trade and repair your own handhelds and consoles |
| **Move your shop** | Earn enough and take the business to another street, stock and upgrades included |
| **Sell your shop** | Cash out, hang the SOLD sign, and start over with a small nest egg |
| **Trophies** | Four to earn. They stay on the title screen, even after you start again |
| **Machines redrawn** | All 24 have cleaner, more realistic shapes. Controls no longer touch the screen and nothing sticks out of the shell |
| **Screws on the back** | Turn the machine over to open it, and again to close it |
| **Two new repairs** | Reconnect a loose battery, and hunt down software bugs |
| **Repair manual** | An illustrated guide opens the first time you meet each repair |
| **Fairer repairs** | Dead screen is slower and lets you try again. Cracked shell moves at your own pace |
| **Longer opening** | A new animated opening, about 14 seconds, that you can skip with any press of A or START |

<div align="center">
<img src="docs/media/studio.gif" width="49%" alt="Designing a handheld in the design studio"> <img src="docs/media/build.png" width="49%" alt="Building your own models">
</div>

<div align="center">
<img src="docs/media/manual.png" width="32%" alt="The repair manual explaining the loose battery repair"> <img src="docs/media/battery.png" width="32%" alt="Matching battery plugs to their sockets"> <img src="docs/media/software.png" width="32%" alt="Hunting bugs in the code">
</div>

### v0.1.0 Beta

| | |
|---|---|
| **A new opening** | Tour the town, negotiate the rent with the owner, sign the lease, and watch the SOLD sign go up |
| **Clear prices** | Every deal shows what an item is worth, what you paid and exactly how much you make or lose, with a suggested price |
| **Hands-on repairs** | Undo the screws, lift out each part, fix the faulty one, then rebuild it in the right order |
| **Seven faults** | Four new repairs join the original three |
| **24 machines** | Six new handhelds and six home consoles that cost more and pay more |
| **Two new locations** | Starlight Mall and Frostpine, each with its own music, view, strengths and drawbacks |
| **New faces** | Ten new customers, five landlords, and personalities that change how people haggle |
| **Four new upgrades** | Demo TVs, jukebox, toolkit and website |

<div align="center">
<img src="docs/media/lease.png" width="32%" alt="Negotiating the rent with a landlord"> <img src="docs/media/contract.png" width="32%" alt="Signing the lease"> <img src="docs/media/sold.png" width="32%" alt="A SOLD sign on the shop">
</div>

</details>

Saves from every earlier version carry over. The full list is in the [changelog](CHANGELOG.md).

## Features

- **Buy, sell, trade and repair.** Every customer has a personality and a limit. Push the price, but watch their hearts.
- **Always know your profit.** A deal card updates as you change the price and shows how likely they are to say yes.
- **Real repairs.** Take the machine apart, tray by tray, and work on the part that is broken. Better work means better pay.
- **Five locations**, each with its own landlord, rent, crowd, colors, view and music.
- **30 upgrades** in ten lines, most of them visible in the shop, from cardboard boxes to a wall of demo TVs and a neon jukebox.
- **18 fictional handhelds and 6 home consoles** in five conditions, plus rare gold editions, on a market that moves every day.
- **A living day.** The light through the window shifts from morning to sunset to neon night while customers browse, queue and play the arcade.
- **People who remember.** Friendships, six stories, weekly goals and a collection to complete.
- **Help in the shop.** Hire an employee for the counter or the workbench.
- **An endgame.** Move, sell up, or finish the shop and launch your own brand of machines.
- **Three battery saves**, written every morning.

<div align="center">
<img src="docs/media/machines.png" width="100%" alt="All 24 machines in the game">
</div>

### Your own brand

Buy all 30 upgrades and the shop stops dealing in other companies' machines. Whatever is on the shelves goes in one last sale, and the design studio opens.

- **16 bodies**, from pocket handhelds to disc consoles, with 13 shells, 11 button colors and 8 screens
- **Three quality levels and six extras.** Better machines cost more to build and earn more
- **Up to six models at a time.** Name them, build up to six machines a day, and redesign one once it is off your shelves
- **Hype.** New models sell high and slowly cool off, so keep designing
- Customers buy, sell back, trade and bring in only the machines you made

<div align="center">
<img src="docs/media/designs.png" width="100%" alt="The 16 bodies you can design with">
</div>

### Regulars and their stories

Every deal, repair and refusal counts towards a friendship, shown as up to four hearts. Friends visit more often, say hello, pay up to 8% more, and give you an extra try when you haggle. Six of them have a story: find a machine in the right condition, or save one that means a lot to them. There is no deadline for finding a machine, repairs are due within four days, and favors pay well over the usual price.

### Your employee

Once you have earned $2,000 in total, hire one of the three people you didn't pick at the start, in the terminal's **SHOP** tab. Each has a different talent and daily wage, and gets better with time.

| Task | What they do |
|---|---|
| **Counter** | Serve whoever is waiting while you're away from the counter. Regulars with a story always wait for you |
| **Workbench** | Fix customer jobs first, then broken stock, and pay for the parts from the register |

They're reliable, but you haggle better and only you do perfect repairs.

### Moving and selling

Both unlock in the terminal's **SHOP** tab once you have earned $3,000 in total.

| | What it costs or pays | What you keep |
|---|---|---|
| **Move** | 20 days of the new street's usual rent, and a little reputation | Cash, stock, upgrades and designs |
| **Sell up** | A price based on your upgrades, stock and reputation | Trophies, your collection, and 10% of your money ($300 to $1,500) to start a new shop |

<div align="center">
<img src="docs/media/office.png" width="32%" alt="The SHOP tab: move, sell up, trophies"> <img src="docs/media/trophy.png" width="32%" alt="Unlocking a trophy"> <img src="docs/media/sale.png" width="32%" alt="The final tally after selling a shop">
</div>

### Locations

| | Rent per day | Crowd | Strengths | Drawbacks |
|---|:---:|:---:|---|---|
| **Neon Downtown** | $60 | ★★★ | Crowds of buyers all day | Impatient guests, high rent |
| **Harbor Walk** | $45 | ★★☆ | Tourists pay 10% extra, more trades | Few repair jobs, rainy days |
| **Maple Hill** | $30 | ★☆☆ | Cheap, patient, many repairs | Fewer visitors |
| **Starlight Mall** | $72 | ★★★ | Consoles everywhere, and they sell for 12% more | The mall keeps 5% of every sale |
| **Frostpine** | $34 | ★☆☆ | Repairs pay 20% more, rarer finds | Quiet, and parts cost 50% more |

Rents are the usual price. What you pay depends on how well you negotiate, and it goes up a little every week.

<div align="center">
<img src="docs/media/shop0.png" width="32%" alt="Neon Downtown shop"> <img src="docs/media/shop1.png" width="32%" alt="Harbor Walk shop"> <img src="docs/media/shop2.png" width="32%" alt="Maple Hill shop"><br>
<img src="docs/media/shop3.png" width="32%" alt="Starlight Mall shop"> <img src="docs/media/shop4.png" width="32%" alt="Frostpine shop"> <img src="docs/media/trade.png" width="32%" alt="A trade offer with the gain worked out">
</div>

## Play it

1. Download [**`ElectronicsInc-v1.0.0.gba`**](rom/ElectronicsInc-v1.0.0.gba?raw=true) (13.6 MB).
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
| **L / R** | Open the notebook | Switch tabs |
| **SELECT** | Open the stock room | |
| **START** | Pause, stats, help | Confirm a name |

## How to play

1. **Serve the queue.** Stand behind the counter and press **A**. The bubble shows what each customer wants: a bag to buy, **$** to sell, arrows to trade, a wrench for a repair.
2. **Read the deal card.** It shows what the item is worth, what you paid, and your cash before and after. Green is profit in hand, yellow is profit you still have to earn by selling or fixing, red is a loss.
3. **Haggle.** The price starts at the suggested amount, marked with a star, which they always accept. You can push further, but the meter shows the odds. A refusal costs a heart, an outrageous price costs two, and at zero they walk out.
4. **Use the workbench.** Broken stock sells for less than half its value. The bench shows the parts cost and what you would gain. Customer jobs are due within two days.
5. **Read the morning paper.** It tells you what is hot and what to buy cheap.
6. **Reinvest at the terminal** by the window: order stock, buy upgrades, book ads.
7. **Pay the rent.** Three nights in a row in debt and the lease is gone.

Climb from *Garage Seller* to *Electronics Inc.*

### Repairs

Turn the machine over, undo the screws, and turn it back. Pull each part into its tray, repair the one that is left, then put everything back: board, screen, buttons, shell. The manual explains each repair the first time, and SELECT opens it again before you start.

| Fault | What you do |
|---|---|
| Loose solder | Heat each joint and let go in the green |
| Dirty contacts | Scrub the edge connector before time runs out |
| Loose ribbon | Copy the arrows to seat the cable |
| Dead screen | Press A when the new screen slides onto the line. Miss, and you can try again |
| Worn pads | Watch the pads light up, then repeat |
| Bad voltage | Keep the needle inside the moving zone |
| Cracked shell | Hold A to lay glue and steer along the crack. Let go to pause |
| Loose battery | Match each plug to its socket, first by sight, then from memory |
| Software bugs | Move onto each bug in the code and squash it |

## Under the hood

| Hardware feature | How the game uses it |
|---|---|
| Mode 0, four layers | Text canvas, overhead objects, room, and a parallax skyline behind the windows |
| HBlank DMA | Per-scanline sky gradients that follow the time of day |
| Alpha blending | Neon and lamp glow |
| Affine sprites | Parts flying to their trays, the SOLD sign, breathing sign light |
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
python3 tests/repairs.py      # take apart and fix every machine and design body, all 9 faults
python3 tests/counter.py      # prices, hearts, cash and customer routes
python3 tests/endgame.py      # max out, build a brand, move, sell the shop, start over
python3 tests/manual.py       # the repair manual shows once, SELECT reopens it
python3 tests/oldsave.py      # saves from v0.0.1 and v0.1.0 still open
python3 tests/life.py         # stories, goals, collection, display case, employee, save slots
python3 tests/check_art.py    # controls clear of screens, nothing outside a shell
python3 tests/check_text.py   # bench text fits its panel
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

The game is in beta. Ideas for what comes next:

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
