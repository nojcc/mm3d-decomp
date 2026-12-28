/* armcc 5.04 b82 matched TU. */
/* FUN_00229128 (0x229128): fills an interpolation task (AnimTask, include/unk_229128.h) from its arguments (the second
 * one as both destination and base), with the low byte of D_006A0160 as its group (callers 0x231FDC, 0x238518 and
 * 0x238A18, and AnimTaskQueue_AddInterp, 0x2290E8, which falls into it). FUN_00232144 (0x232144) fills a copy task the
 * same way (caller 0x23EFD8); the two are the data fills of zeldaret/mm's AnimTaskQueue_AddInterp and
 * AnimTaskQueue_AddCopy (z_skelanime.c). The game reads D_006A0160 as +0x8 from D_006A0158's address, as code in the
 * variables' own unit would, so they are seen here as one struct; FUN_001df7b4 (global_flags_or.cpp) loads the two
 * through separate addresses. Written from the game's code. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"
#include "unk_229128.h"

extern "C" {

void FUN_00229128(AnimTask* self, u8 arg1, SkelJoint* arg2, SkelJoint* arg3, f32 arg4) {
    self->type = ANIMTASK_INTERP;
    self->group = D_006A0158.unk_8;
    self->vecCount = arg1;
    self->dest = arg2;
    self->src = arg2;
    self->mod = arg3;
    self->weight = arg4;
}

void FUN_00232144(AnimTask* self, u8 arg1, SkelJoint* arg2, SkelJoint* arg3) {
    self->type = ANIMTASK_COPY;
    self->group = D_006A0158.unk_8;
    self->vecCount = arg1;
    self->dest = arg2;
    self->src = arg3;
}
}
