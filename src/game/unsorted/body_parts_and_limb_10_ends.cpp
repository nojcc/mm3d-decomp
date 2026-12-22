/* armcc 5.04 b82 matched TU. */
/* FUN_00389958 (0x389958): a PostLimbDraw: keeps where the body parts are, and two points 1000 to either side of
 * limb 10. FUN_003b8ac4 (0x3B8AC4): a PostLimbDraw: keeps where the body parts are, and two points 1000 to either
 * side of limb 10. Written from the game's code. */
#include "global.h"

struct Unk389958 {
    /* 0x000 */ char unk_000[0x858];
    /* 0x858 */ Vec3f bodyPartsPos[9];
    /* 0x8C4 */ Vec3f unk_8C4;
    /* 0x8D0 */ Vec3f unk_8D0;
}; // size = 0x8DC

static inline void TransformX(MtxF* mtx, f32 x, Vec3f* dest) {
    dest->x = mtx->mf[0][3] + mtx->mf[0][0] * x;
    dest->y = mtx->mf[1][3] + mtx->mf[1][0] * x;
    dest->z = mtx->mf[2][3] + mtx->mf[2][0] * x;
}

struct Unk3B8AC4 {
    /* 0x000 */ char unk_000[0x850];
    /* 0x850 */ Vec3f bodyPartsPos[9];
    /* 0x8BC */ Vec3f unk_8BC;
    /* 0x8C8 */ Vec3f unk_8C8;
}; // size = 0x8D4

extern "C" {

void FUN_00389958(PlayState* play, s32 limbIndex, MtxF* mtx, Unk389958* self) {
    s8 part = D_00686E10[limbIndex];
    if (part != -1) {
        CopyF32(&self->bodyPartsPos[part].x, &mtx->mf[0][3]);
        CopyF32(&self->bodyPartsPos[part].y, &mtx->mf[1][3]);
        CopyF32(&self->bodyPartsPos[part].z, &mtx->mf[2][3]);
    }
    if (limbIndex == 10) {
        TransformX(mtx, 1000.0f, &self->unk_8C4);
        TransformX(mtx, -1000.0f, &self->unk_8D0);
    }
}

void FUN_003b8ac4(PlayState* play, s32 limbIndex, MtxF* mtx, Unk3B8AC4* self) {
    s8 part = D_00675D38[limbIndex];
    if (part != -1) {
        CopyF32(&self->bodyPartsPos[part].x, &mtx->mf[0][3]);
        CopyF32(&self->bodyPartsPos[part].y, &mtx->mf[1][3]);
        CopyF32(&self->bodyPartsPos[part].z, &mtx->mf[2][3]);
    }
    if (limbIndex == 10) {
        TransformX(mtx, 1000.0f, &self->unk_8BC);
        TransformX(mtx, -1000.0f, &self->unk_8C8);
    }
}
}
