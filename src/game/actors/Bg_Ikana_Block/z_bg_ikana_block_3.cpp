/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Ikana_Block/z_bg_ikana_block.c: func_80B7EB94. `this` is `self`. The yaw rotation is
 * FUN_00226120 on a matrix of the caller's, and Matrix_MultVecZ is static because MM3D inlines it. CopyF32 copies a
 * float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Bg_Ikana_Block/z_bg_ikana_block.h"

extern "C" {

#ifdef NON_MATCHING
// 35 words off. The yaw is loaded with a predicated ldrsh/ldrh pair (the game loads it once, then addle #0x8000),
// and the line-test arguments go out as a 4-register stm (the game stores the actor on its own).
// mm's Matrix_MultVecZ, on a matrix of the caller's.
static inline void Matrix_MultVecZ(MtxF* mtx, f32 z, Vec3f* dest) {
    dest->x = mtx->mf[0][3] + mtx->mf[0][2] * z;
    dest->y = mtx->mf[1][3] + mtx->mf[1][2] * z;
    dest->z = mtx->mf[2][3] + mtx->mf[2][2] * z;
}

s32 func_80B7EB94(BgIkanaBlock* self, PlayState* play) {
    s32 pad;
    Vec3f sp70;
    Vec3f sp64;
    Vec3f sp58;
    CollisionPoly* sp54;
    s32 bgId;
    s32 sp4C;
    s16 phi_a0;
    f32 phi_f12;
    MtxF mtx;

    sp4C = self->dyna.pushForce > 0.0f;
    phi_a0 = self->dyna.yRotation;
    if (!sp4C) {
        phi_a0 = BINANG_ROT180(phi_a0);
    }

    CopyF32(&sp70.x, &self->dyna.actor.world.pos.x);
    sp70.y = self->dyna.actor.world.pos.y + self->unk_220 + 2.0f;
    CopyF32(&sp70.z, &self->dyna.actor.world.pos.z);

    FUN_00226120(&mtx, MTXMODE_NEW, BINANG_TO_RAD(phi_a0));

    if (sp4C) {
        phi_f12 = 89.0f;
    } else {
        phi_f12 = 119.0f;
    }

    Matrix_MultVecZ(&mtx, phi_f12, &sp64);

    sp64.x += self->dyna.actor.world.pos.x;
    sp64.y += self->dyna.actor.world.pos.y + self->unk_220 + 2.0f;
    sp64.z += self->dyna.actor.world.pos.z;

    return !BgCheck_EntityLineTest3(&play->colCtx, &sp70, &sp64, &sp58, &sp54, true, false, false, true, &bgId,
                                    &self->dyna.actor, 0.0f);
}
#endif
}
