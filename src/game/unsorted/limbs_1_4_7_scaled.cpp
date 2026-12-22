/* armcc 5.04 b82 matched TU. */
/* FUN_0029aa10 (0x29AA10): a PostLimbDraw: scales limbs 1, 4 and 7 by the actor's scale of each once it is at 4 or
 * more. Written from the game's code. */
#include "global.h"

struct Unk29AA10 {
    /* 0x000 */ char unk_000[0x7B4];
    /* 0x7B4 */ Vec3f scales[30];
    /* 0x91C */ char unk_91C[4];
    /* 0x920 */ s16 unk_920;
    /* 0x922 */ char unk_922[8];
    /* 0x92A */ s16 unk_92A;
}; // size = 0x92C

static inline void Scale(MtxF* mtx, f32 x, f32 y, f32 z) {
    mtx->mf[0][0] *= x;
    mtx->mf[1][0] *= x;
    mtx->mf[2][0] *= x;
    mtx->mf[0][1] *= y;
    mtx->mf[1][1] *= y;
    mtx->mf[2][1] *= y;
    mtx->mf[0][2] *= z;
    mtx->mf[1][2] *= z;
    mtx->mf[2][2] *= z;
}

extern "C" {

void FUN_0029aa10(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Unk29AA10* self = (Unk29AA10*)thisx;
    if (self->unk_92A >= 4 && (limbIndex == 1 || limbIndex == 4 || limbIndex == 7)) {
        Scale(mtx, self->scales[limbIndex].x, self->scales[limbIndex].y, self->scales[limbIndex].z);
    }
}
}
