/* armcc 5.04 b82 matched TU. */
/* FUN_003ef090 (0x3EF090): turns the limb 4 by the angle at +0x930. Written from the game's code. */
#include "global.h"

typedef struct Unk3EF090 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x738];
    /* 0x930 */ s16 unk_930;
} Unk3EF090;

extern "C" {

s32 FUN_003ef090(PlayState* play, s32 limbIndex, MtxF* mtx, Unk3EF090* self) {
    if (limbIndex == 4) {
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_930));
    }
    return 0;
}
}
