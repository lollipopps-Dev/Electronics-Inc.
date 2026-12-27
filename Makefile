# Electronics Inc. - needs arm-none-eabi-gcc (with newlib), python3, Pillow and numpy
NAME    := ElectronicsInc-v0.0.1-alpha
PREFIX  := arm-none-eabi-
PYTHON  ?= python3
GEN     := build/gen
SRC     := $(wildcard src/*.c)
OBJ     := $(SRC:src/%.c=build/%.o) build/crt0.o build/art.o build/music.o
CFLAGS  := -O2 -mcpu=arm7tdmi -mthumb -mthumb-interwork -ffreestanding -fno-strict-aliasing -ffunction-sections -fdata-sections -Wall -Wextra -Wno-misleading-indentation -std=gnu11 -Isrc -I$(GEN)
LDFLAGS := -mcpu=arm7tdmi -mthumb -mthumb-interwork -nostartfiles -Tsrc/gba.ld -Wl,--gc-sections,--no-warn-rwx-segments,-Map=build/game.map -specs=nosys.specs

all: build/$(NAME).gba
build/$(NAME).gba: build/game.elf tools/gbafix.py
	$(PREFIX)objcopy -O binary $< $@
	$(PYTHON) tools/gbafix.py $@
build/game.elf: $(OBJ) src/gba.ld
	$(PREFIX)gcc $(LDFLAGS) $(OBJ) -lc -lgcc -o $@
	@$(PREFIX)size $@
build/%.o: src/%.c src/engine.h src/game.h src/hw.h $(GEN)/art.h $(GEN)/music.h
	$(PREFIX)gcc $(CFLAGS) -c $< -o $@
build/crt0.o: src/crt0.s
	@mkdir -p build
	$(PREFIX)gcc -mcpu=arm7tdmi -c $< -o $@
build/art.o: $(GEN)/art.h
	$(PREFIX)gcc -mcpu=arm7tdmi -c $(GEN)/art.s -o $@
build/music.o: $(GEN)/music.h
	$(PREFIX)gcc -mcpu=arm7tdmi -c $(GEN)/music.s -o $@
$(GEN)/art.h: tools/gen_art.py tools/pix.py tools/art_chars.py tools/art_scenes.py
	$(PYTHON) tools/gen_art.py $(GEN)
$(GEN)/music.h: tools/gen_audio.py
	$(PYTHON) tools/gen_audio.py $(GEN)
clean:
	rm -rf build
.PHONY: all clean
.SECONDARY:
