/* armcc 5.04 b82 matched TU. */
/* FUN_0033106c (0x33106C): turns the limb 22 by two angles of the actor. Written from the game's code. */
#include "global.h"

typedef struct Unk33106C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x174];
    /* 0x36C */ Vec3s unk_36C;
} Unk33106C;
extern "C" {

s32 FUN_0033106c(PlayState* play, s32 limbIndex, MtxF* mtx, Unk33106C* self) {
    if (limbIndex == 22) {
        FUN_0021e974(mtx, 1, BINANG_TO_RAD(self->unk_36C.x));
        Mtx_RotateYS(mtx, self->unk_36C.y, 1);
    }
    return false;
}
}
