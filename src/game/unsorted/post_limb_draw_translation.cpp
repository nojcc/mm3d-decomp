/* armcc 5.04 b82 matched TU. */
/* FUN_002bc4a4 (0x2BC4A4): a post-limb-draw: copies the translation of limb 10's matrix to the Vec3f at +0x3C. The
 * game copies through core registers, so the copies are CopyF32. FUN_002bc998 (0x2BC998): a post-limb-draw: copies
 * the translation of limb 14's matrix to the Vec3f at +0x3C. The game copies through core registers, so the copies
 * are CopyF32. FUN_002bcc60 (0x2BCC60): a post-limb-draw: copies the translation of limb 12's matrix to the Vec3f at
 * +0x3C. The game copies through core registers, so the copies are CopyF32. FUN_002bcc84 (0x2BCC84): a
 * post-limb-draw: copies the translation of limb 12's matrix to the Vec3f at +0x3C. The game copies through core
 * registers, so the copies are CopyF32. FUN_003ba604 (0x3BA604): a post-limb-draw: copies the translation of limb
 * 16's matrix to the Vec3f at +0x3C. The game copies through core registers, so the copies are CopyF32. FUN_004acd0c
 * (0x4ACD0C): a post-limb-draw: copies the translation of limb 12's matrix to the Vec3f at +0x3C. The game copies
 * through core registers, so the copies are CopyF32. Written from the game's code. */
#include "global.h"

typedef struct Unk2BC4A4 {
    /* 0x000 */ char unk_000[0x3C];
    /* 0x03C */ Vec3f unk_3C;
} Unk2BC4A4;

typedef struct Unk2BC998 {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ Vec3f unk_3C;
} Unk2BC998;

extern "C" {

void FUN_002bc4a4(void* arg0, s32 limbIndex, MtxF* mtx, Unk2BC4A4* self) {
    if (limbIndex == 10) {
        CopyF32(&self->unk_3C.x, &mtx->mf[0][3]);
        CopyF32(&self->unk_3C.y, &mtx->mf[1][3]);
        CopyF32(&self->unk_3C.z, &mtx->mf[2][3]);
    }
}

void FUN_002bc998(void* arg0, s32 limbIndex, MtxF* mtx, Unk2BC998* self) {
    if (limbIndex == 14) {
        CopyF32(&self->unk_3C.x, &mtx->mf[0][3]);
        CopyF32(&self->unk_3C.y, &mtx->mf[1][3]);
        CopyF32(&self->unk_3C.z, &mtx->mf[2][3]);
    }
}

void FUN_002bcc60(void* arg0, s32 limbIndex, MtxF* mtx, Unk2BC998* self) {
    if (limbIndex == 12) {
        CopyF32(&self->unk_3C.x, &mtx->mf[0][3]);
        CopyF32(&self->unk_3C.y, &mtx->mf[1][3]);
        CopyF32(&self->unk_3C.z, &mtx->mf[2][3]);
    }
}

void FUN_002bcc84(void* arg0, s32 limbIndex, MtxF* mtx, Unk2BC998* self) {
    if (limbIndex == 12) {
        CopyF32(&self->unk_3C.x, &mtx->mf[0][3]);
        CopyF32(&self->unk_3C.y, &mtx->mf[1][3]);
        CopyF32(&self->unk_3C.z, &mtx->mf[2][3]);
    }
}

void FUN_003ba604(void* arg0, s32 limbIndex, MtxF* mtx, Unk2BC998* self) {
    if (limbIndex == 16) {
        CopyF32(&self->unk_3C.x, &mtx->mf[0][3]);
        CopyF32(&self->unk_3C.y, &mtx->mf[1][3]);
        CopyF32(&self->unk_3C.z, &mtx->mf[2][3]);
    }
}

void FUN_004acd0c(void* arg0, s32 limbIndex, MtxF* mtx, Unk2BC998* self) {
    if (limbIndex == 12) {
        CopyF32(&self->unk_3C.x, &mtx->mf[0][3]);
        CopyF32(&self->unk_3C.y, &mtx->mf[1][3]);
        CopyF32(&self->unk_3C.z, &mtx->mf[2][3]);
    }
}
}
