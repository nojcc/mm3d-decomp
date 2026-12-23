/* armcc 5.04 b82 matched TU. */
/* FUN_00331468 (0x331468): turns the limb 111 by the actor's three angles. Written from the game's code. */
#include "global.h"

typedef struct Unk331468 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x54C4];
    /* 0x56BC */ Vec3s limbRot;
} Unk331468;

extern "C" {

static inline void Matrix_RotateYS(MtxF* mtx, s16 angle, s32 mode) {
    FUN_00226120(mtx, mode, BINANG_TO_RAD(angle));
}

s32 FUN_00331468(PlayState* play, s32 limbIndex, MtxF* mtx, Unk331468* self) {
    if (limbIndex == 111) {
        FUN_0021e974(mtx, 1, BINANG_TO_RAD(self->limbRot.y));
        Matrix_RotateYS(mtx, self->limbRot.x, 1);
        FUN_0022ae28(mtx, 1, BINANG_TO_RAD(self->limbRot.z));
    }
    return false;
}
}
