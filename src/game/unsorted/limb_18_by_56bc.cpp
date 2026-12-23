/* armcc 5.04 b82 matched TU. */
/* FUN_003b6a30 (0x3B6A30): turns the limb 18 by the angle at +0x56BC. Written from the game's code. */
#include "global.h"

typedef struct Unk3B6A30 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x54C4];
    /* 0x56BC */ s16 unk_56BC;
} Unk3B6A30;

extern "C" {

s32 FUN_003b6a30(PlayState* play, s32 limbIndex, MtxF* mtx, Unk3B6A30* self) {
    if (limbIndex == 18) {
        FUN_00226120(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_56BC));
    }
    return 0;
}
}
