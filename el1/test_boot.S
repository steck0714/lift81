// SPDX-License-Identifier: GPL-2.0
// qemu -M virt (EL1, MMU off) 用の最小起動コードとベクタ
    .section .text.boot, "ax"
    .global _start
_start:
    msr     spsel, #1
    ldr     x0, =stack_top
    mov     sp, x0
    adr     x0, vectors
    msr     vbar_el1, x0
    isb
    bl      main
    ldr     x0, =0x84000008         // PSCI SYSTEM_OFF
    hvc     #0
    b       .

    .text
    .balign 2048
vectors:
    b       lift81_sync_sp0
    .balign 0x200
    b       lift81_sync_spx
    .balign 0x800

// テスト用の「元のハンドラ」: 回数を数えて命令を飛ばす (レジスタは保存)
    .global lift81_chain_sp0, lift81_chain_spx
lift81_chain_sp0:
lift81_chain_spx:
    stp     x0, x1, [sp, #-16]!
    ldr     x0, =chained
    ldr     x1, [x0]
    add     x1, x1, #1
    str     x1, [x0]
    mrs     x0, elr_el1
    add     x0, x0, #4
    msr     elr_el1, x0
    ldp     x0, x1, [sp], #16
    eret

    .bss
    .balign 16
    .skip   0x8000
stack_top:
