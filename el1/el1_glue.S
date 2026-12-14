// SPDX-License-Identifier: GPL-2.0
// 入口: lift81_sync_sp0 (VBAR+0x000 用), lift81_sync_spx (VBAR+0x200 用)。
// 処理しない例外は、全レジスタを戻して lift81_chain_sp0 / _spx へ分岐する。
// 割り込まれた側のスタックを 272 byte 使う (SPx の場合)。

.macro SAVE
    sub     sp, sp, #272
    stp     x0,  x1,  [sp, #0]
    stp     x2,  x3,  [sp, #16]
    stp     x4,  x5,  [sp, #32]
    stp     x6,  x7,  [sp, #48]
    stp     x8,  x9,  [sp, #64]
    stp     x10, x11, [sp, #80]
    stp     x12, x13, [sp, #96]
    stp     x14, x15, [sp, #112]
    stp     x16, x17, [sp, #128]
    stp     x18, x19, [sp, #144]
    stp     x20, x21, [sp, #160]
    stp     x22, x23, [sp, #176]
    stp     x24, x25, [sp, #192]
    stp     x26, x27, [sp, #208]
    stp     x28, x29, [sp, #224]
.endm

.macro RESTORE
    ldp     x0,  x1,  [sp, #0]
    ldp     x2,  x3,  [sp, #16]
    ldp     x4,  x5,  [sp, #32]
    ldp     x6,  x7,  [sp, #48]
    ldp     x8,  x9,  [sp, #64]
    ldp     x10, x11, [sp, #80]
    ldp     x12, x13, [sp, #96]
    ldp     x14, x15, [sp, #112]
    ldp     x16, x17, [sp, #128]
    ldp     x18, x19, [sp, #144]
    ldp     x20, x21, [sp, #160]
    ldp     x22, x23, [sp, #176]
    ldp     x24, x25, [sp, #192]
    ldp     x26, x27, [sp, #208]
    ldp     x28, x29, [sp, #224]
    ldr     x30,      [sp, #240]
    add     sp, sp, #272
.endm

.macro ENTRY name, chain, getsp
    .global \name
\name:
    SAVE
    \getsp                          // x0 = 割り込まれた側の SP
    stp     x30, x0, [sp, #240]     // x30, sp
    mrs     x0, elr_el1
    mrs     x1, spsr_el1
    stp     x0, x1, [sp, #256]      // pc, spsr
    mov     x0, sp
    bl      lift81_el1_sync
    cbz     w0, 1f
    ldp     x0, x1, [sp, #256]
    msr     elr_el1, x0
    msr     spsr_el1, x1
    RESTORE
    eret
1:  RESTORE
    b       \chain
.endm

    .text
    ENTRY lift81_sync_sp0, lift81_chain_sp0, "mrs x0, sp_el0"
    ENTRY lift81_sync_spx, lift81_chain_spx, "add x0, sp, #272"
