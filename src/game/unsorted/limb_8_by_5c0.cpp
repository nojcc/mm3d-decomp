/* armcc 5.04 b82 matched TU. */
/* FUN_002f064c (0x2F064C): turns the limb 8 by the angle at +0x5C0. Written from the game's code. */
#include "global.h"

typedef struct Unk2F064C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x3C8];
    /* 0x5C0 */ s16 unk_5C0;
} Unk2F064C;

extern "C" {

s32 FUN_002f064c(PlayState* play, s32 limbIndex, MtxF* mtx, Unk2F064C* self) {
    if (limbIndex == 8) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_5C0));
    }
    return 0;
}
}
