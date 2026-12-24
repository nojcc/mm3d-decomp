/* armcc 5.04 b82 matched TU. */
/* FUN_00229128 (0x229128): fills a record from its arguments (the second one twice), 2 at +0x20, and the low byte of
 * D_006A0160 at +0x8 (callers 0x231FDC, 0x238518 and 0x238A18). The game reads that word as +0x8 from D_006A0158's
 * address, as code in the variables' own unit would, so they are seen here as one struct; FUN_001df7b4
 * (global_flags_or.cpp) loads the two through separate addresses. Written from the game's code: no zeldaret
 * counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"
#include "unk_229128.h"

extern "C" {

void FUN_00229128(Unk229128* self, u8 arg1, s32 arg2, s32 arg3, f32 arg4) {
    self->unk_20 = 2;
    self->unk_08 = D_006A0158.unk_8;
    self->unk_09 = arg1;
    self->unk_0C = arg2;
    self->unk_10 = arg2;
    self->unk_14 = arg3;
    self->unk_18 = arg4;
}
}
