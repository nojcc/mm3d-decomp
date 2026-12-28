/* armcc 5.04 b82 matched TU. */
/* FUN_0023d2ac (0x23D2AC): fills the interpolation task FUN_00229128 (record_fill_229128.cpp) fills, with a
 * destination of its own apart from the base, and the low byte of D_006A0160 as the group, read as +0x8 from
 * D_006A0158 as FUN_00229128 reads it (callers 0x23CF44 and 0x23ED9C). Written from the game's code: no zeldaret
 * counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"
#include "unk_229128.h"

extern "C" {

void FUN_0023d2ac(AnimTask* self, u8 arg1, SkelJoint* arg2, SkelJoint* arg3, SkelJoint* arg4, f32 arg5) {
    self->type = ANIMTASK_INTERP;
    self->group = D_006A0158.unk_8;
    self->vecCount = arg1;
    self->dest = arg2;
    self->src = arg3;
    self->mod = arg4;
    self->weight = arg5;
}
}
