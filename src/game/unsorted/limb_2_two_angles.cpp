/* armcc 5.04 b82 matched TU. */
/* FUN_0028f310 (0x28F310): turns the limb 2 by two angles of the actor. Written from the game's code. */
#include "global.h"

typedef struct Unk28F310 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x306];
    /* 0x4FE */ s16 unk_4FE;
    /* 0x500 */ s16 unk_500;
} Unk28F310;

extern "C" {

s32 FUN_0028f310(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk28F310* self = (Unk28F310*)thisx;

    if (limbIndex == 2) {
        FUN_00226120(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_500));
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_4FE));
    }
    return 0;
}
}
