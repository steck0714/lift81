// SPDX-License-Identifier: GPL-2.0
#include "el1_glue.h"

int lift81_el1_sync(el1_frame *f)
{
    uint64_t esr;
    __asm__ volatile("mrs %0, esr_el1" : "=r"(esr));
    if ((esr >> 26) != 0)            /* EC=0: Undefined Instruction 以外は触らない */
        return 0;
    uint32_t insn = *(const volatile uint32_t *)(uintptr_t)f->c.pc;
    return lse_emulate(&f->c, insn) == LSE_OK;
}
