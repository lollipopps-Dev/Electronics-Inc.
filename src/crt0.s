@ Cartridge header + startup. The header checksum is patched in by tools/gbafix.py
    .section .crt0,"ax",%progbits
    .arm
    .global _start
_start:
    b   start_vector
    .space 156                  @ logo area, filled by gbafix.py
    .ascii "ELECTRONICS\0"      @ title (12)
    .ascii "BEIE"               @ game code
    .ascii "EI"                 @ maker
    .byte 0x96, 0, 0, 0,0,0,0,0,0,0, 0, 0, 0,0   @ fixed, unit, device, reserved, version, checksum, reserved
    .space 32                   @ multiboot area (unused)
start_vector:
    mov r0, #0x12               @ IRQ stack
    msr cpsr_c, r0
    ldr sp, =0x03007FA0
    mov r0, #0x1F               @ system stack
    msr cpsr_c, r0
    ldr sp, =0x03007F00
    ldr r0, =__iwram_lma
    ldr r1, =__iwram_start
    ldr r2, =__iwram_end
1:  cmp r1, r2
    ldrlo r3, [r0], #4
    strlo r3, [r1], #4
    blo 1b
    ldr r1, =__bss_start
    ldr r2, =__bss_end
    mov r3, #0
2:  cmp r1, r2
    strlo r3, [r1], #4
    blo 2b
    ldr r1, =__ewram_start
    ldr r2, =__ewram_end
3:  cmp r1, r2
    strlo r3, [r1], #4
    blo 3b
    ldr r0, =main
    mov lr, pc
    bx  r0
4:  b 4b
    .pool
