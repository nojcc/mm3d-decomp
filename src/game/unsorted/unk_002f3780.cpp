/* armcc 5.04 b82 matched TU. */
/* FUN_002f3780 (0x2F3780): a limb callback: turns limb 0 around y by unk_4FE, about a point 4000 along x. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk2F3780 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x306];
    /* 0x4FE */ s16 unk_4FE;
} Unk2F3780;

extern "C" {

s32 FUN_002f3780(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk2F3780* self = (Unk2F3780*)thisx;

    if (limbIndex == 0) {
        Mtx_Translate(mtx, 4000.0f, 0.0f, 0.0f);
        Mtx_RotateYSInline(mtx, self->unk_4FE, MTXMODE_APPLY);
        Mtx_Translate(mtx, -4000.0f, 0.0f, 0.0f);
    }
    return false;
}
}
