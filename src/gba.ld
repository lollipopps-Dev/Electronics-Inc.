OUTPUT_ARCH(arm)
ENTRY(_start)
MEMORY {
  rom   (rx)  : ORIGIN = 0x08000000, LENGTH = 32M
  iwram (rwx) : ORIGIN = 0x03000000, LENGTH = 32K
  ewram (rwx) : ORIGIN = 0x02000000, LENGTH = 256K
}
SECTIONS {
  .text : { KEEP(*(.crt0)) *(.text .text.* .gnu.linkonce.t.*) *(.glue_7 .glue_7t) . = ALIGN(4); } > rom
  .rodata : { KEEP(*(.rodata.saveid)) *(.rodata .rodata.*) . = ALIGN(4); } > rom
  .ARM.exidx : { *(.ARM.exidx*) } > rom
  __iwram_lma = LOADADDR(.iwram);
  .iwram : { __iwram_start = .; *(.iwram .iwram.*) *(.data .data.*) . = ALIGN(4); __iwram_end = .; } > iwram AT > rom
  .bss (NOLOAD) : { __bss_start = .; *(.bss .bss.* COMMON) . = ALIGN(4); __bss_end = .; } > iwram
  .ewram (NOLOAD) : { __ewram_start = .; *(.ewram .ewram.*) . = ALIGN(4); __ewram_end = .; } > ewram
  /DISCARD/ : { *(.comment) *(.note*) *(.ARM.attributes) }
}
