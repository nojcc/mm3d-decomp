/* armcc 5.04 b82 matched TU. */
/* FUN_0046b8f4 (0x46B8F4): copies limb 3's matrix to +0xBF8 of the actor. FUN_0043e5f0 (0x43E5F0): updates the
 * spheres of the collider at +0x424 with the actor's matrix for limb 0. FUN_002f38a0 (0x2F38A0): for limb 3, sets
 * the actor's focus to the limb's position and updates the spheres of the collider at +0x5C8. FUN_002bc46c
 * (0x2BC46C): copies limb 9's matrix to +0x2E4 and sets the actor's focus to limb 10's position. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk46B8F4 {
    /* 0x0 */ char unk_0[0xBF8];
    /* 0xBF8 */ MtxF unk_BF8;
} Unk46B8F4;

typedef struct Unk43E5F0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x22C];
    /* 0x424 */ ColliderJntSph collider;
} Unk43E5F0;

typedef struct Unk2F38A0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x3D0];
    /* 0x5C8 */ ColliderJntSph collider;
} Unk2F38A0;

typedef struct Unk2BC46C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xEC];
    /* 0x2E4 */ MtxF unk_2E4;
} Unk2BC46C;

extern "C" {

void FUN_0046b8f4(PlayState* play, s32 limbIndex, MtxF* mtx, Unk46B8F4* self) {
    if (limbIndex == 3) {
        FUN_001fe8a0(&self->unk_BF8, mtx);
    }
}

void FUN_0043e5f0(PlayState* play, s32 limbIndex, MtxF* mtx, Unk43E5F0* self) {
    if (limbIndex == 0) {
        Collider_UpdateSpheres(1, &self->collider, &self->actor.modelMtx);
    }
}

void FUN_002f38a0(PlayState* play, s32 limbIndex, MtxF* mtx, Unk2F38A0* self) {
    if (limbIndex == 3) {
        CopyF32(&self->actor.focus.pos.x, &mtx->mf[0][3]);
        CopyF32(&self->actor.focus.pos.y, &mtx->mf[1][3]);
        CopyF32(&self->actor.focus.pos.z, &mtx->mf[2][3]);
        Collider_UpdateSpheres(limbIndex, &self->collider, mtx);
    }
}

void FUN_002bc46c(PlayState* play, s32 limbIndex, MtxF* mtx, Unk2BC46C* self) {
    if (limbIndex == 9) {
        FUN_001fe8a0(&self->unk_2E4, mtx);
    } else if (limbIndex == 10) {
        CopyF32(&self->actor.focus.pos.x, &mtx->mf[0][3]);
        CopyF32(&self->actor.focus.pos.y, &mtx->mf[1][3]);
        CopyF32(&self->actor.focus.pos.z, &mtx->mf[2][3]);
    }
}
}
