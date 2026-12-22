/* armcc 5.04 b82 matched TU. */
/* FUN_002f2380 (0x2F2380): an OverrideLimbDraw: shrinks limb 11 as the actor's timer runs above 5. Written from the
 * game's code. */
#include "global.h"

typedef void (*Unk2F2380Func)(Unk2F2380* self, PlayState* play);
struct Unk2F2380 {
    /* 0x0000 */ char unk_0000[0x8CAC];
    /* 0x8CAC */ Unk2F2380Func actionFunc;
    /* 0x8CB0 */ char unk_8CB0[0x920];
    /* 0x95D0 */ s16 unk_95D0;
}; // size = 0x95D4

extern "C" {

s32 FUN_002f2380(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk2F2380* self = (Unk2F2380*)thisx;
    if (limbIndex == 11 && self->actionFunc == FUN_0054cd08) {
        s32 time = self->unk_95D0 - 5;
        if (time > 0) {
            f32 scale = 1.0f - time * 2.0f * (1.0f / 3.0f) * 0.1f;
            FUN_0021d250(mtx, MTXMODE_APPLY, scale, scale, scale);
        }
    }
    return false;
}
}
