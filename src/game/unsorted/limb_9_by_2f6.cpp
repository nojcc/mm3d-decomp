/* armcc 5.04 b82 matched TU. */
/* FUN_00318768 (0x318768): turns the limb 9 by the angle at +0x2F6. Written from the game's code. */
#include "global.h"

typedef struct Unk318768 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xFE];
    /* 0x2F6 */ s16 unk_2F6;
} Unk318768;

extern "C" {

s32 FUN_00318768(PlayState* play, s32 limbIndex, MtxF* mtx, Unk318768* self) {
    if (limbIndex == 9) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_2F6));
    }
    return 0;
}
}
