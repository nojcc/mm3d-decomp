/* armcc 5.04 b82 matched TU. */
/* FUN_002f48f8 (0x2F48F8): places a point at the limb 8 and turns the limb by two angles. Written from the game's code.
 */
#include "global.h"

typedef struct Unk2F48F8 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x2C8];
    /* 0x04C0 */ s16 unk_04C0;
    /* 0x04C2 */ s16 unk_04C2;
    /* 0x04C4 */ char unk_04C4[0x1950];
    /* 0x1E14 */ Vec3f unk_1E14;
} Unk2F48F8;

extern "C" {

s32 FUN_002f48f8(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk2F48F8* self = (Unk2F48F8*)thisx;

    if (limbIndex == 8) {
        FUN_00224540(&self->unk_1E14, mtx, &gZeroVec3f);
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_04C2));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_04C0));
    }
}
}
