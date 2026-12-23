/* armcc 5.04 b82 matched TU. */
/* FUN_00411b50 (0x411B50): turns the limb 1 by the angle at +0xE4E. Written from the game's code. */
#include "global.h"

typedef struct Unk411B50 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC56];
    /* 0xE4E */ s16 unk_E4E;
} Unk411B50;

extern "C" {

s32 FUN_00411b50(PlayState* play, s32 limbIndex, MtxF* mtx, Unk411B50* self) {
    if (limbIndex == 1) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_E4E));
    }
    return 0;
}
}
