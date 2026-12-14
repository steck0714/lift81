/* SPDX-License-Identifier: GPL-2.0 */
/* EL1 の同期例外から lse_emulate を呼ぶ接続層。EL1 発の例外だけを扱う。 */
#ifndef LIFT81_EL1_GLUE_H
#define LIFT81_EL1_GLUE_H
#include "../lse_emul.h"

typedef struct {
    lse_ctx  c;      /* x0..x30, sp, pc(=ELR_EL1) */
    uint64_t spsr;
} el1_frame;         /* 272 byte (el1_glue.S と一致させる) */

_Static_assert(sizeof(el1_frame) == 272, "frame size");

int lift81_el1_sync(el1_frame *f);   /* 1: 処理した / 0: 元のハンドラへ */
#endif
