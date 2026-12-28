/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Sisters/z_en_po_sisters.c.
 * EnPoSisters_AimlessIdleFlying2, EnPoSisters_SpinToInvis and EnPoSisters_MegCloneWaitForSpinBack. Bodies as mm's but
 * for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: SkelAnime_Update is FUN_004cfab0 and
 * Animation_OnFrame is FUN_004cfac0 with a step of 2.0f / 3.0f; SkelAnime_GetEndFrame and FUN_004ab850 give the end and
 * the current frame (0x2FA3CC, 0x2FA3D8); EnPoSisters_SetupAimlessIdleFlying is FUN_002c315c (z_en_po_sisters_2.cpp),
 * which the game calls out of line, EnPoSisters_SetupSpinBackToVisible is FUN_00379554, EnPoSisters_SpinBackToVisible
 * FUN_00270570 and EnPoSisters_DeathStage1 FUN_00555bd4.
 * In EnPoSisters_Destroy MM3D also frees the skeleton (FUN_001fd148, 0x48121C), the model at +0xB58
 * (0x481228) and the eight model pairs at +0xB5C (0x48122C-0x481260). */
#include "game/actors/En_Po_Sisters/z_en_po_sisters.h"

extern "C" {

void EnPoSisters_AimlessIdleFlying2(EnPoSisters* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3.0f)) {
        DECR(self->idleFlyingAnimationCounter);
    }

    if ((self->idleFlyingAnimationCounter == 0) || (self->actor.xzDistToPlayer < 600.0f)) {
        FUN_002c315c(self);
    }
}

void EnPoSisters_SpinToInvis(EnPoSisters* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        self->color.a = 0;
        self->collider.elem.acDmgInfo.dmgFlags = (0x40000 | 0x1);
        FUN_002c315c(self);
    } else {
        s32 alpha = ((SkelAnime_GetEndFrame(&self->skelAnime) - FUN_004ab850(&self->skelAnime)) * 255.0f) /
                    SkelAnime_GetEndFrame(&self->skelAnime);

        self->color.a = CLAMP(alpha, 0, 255);
    }
}

void EnPoSisters_MegCloneWaitForSpinBack(EnPoSisters* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    EnPoSisters* parent = (EnPoSisters*)self->actor.parent;

    if (self->megCloneId == POE_SISTERS_MEG_REAL) {
        DECR(self->invisibleTimer);
        if (self->invisibleTimer == 0) {
            s32 rand = Rand_ZeroFloat(4.0f);

            self->actor.shape.rot.y = (rand * 0x4000) + self->actor.yawTowardsPlayer;
            self->actor.world.pos.y = player->actor.world.pos.y + 5.0f;
            FUN_00379554(self, play);
        }
    } else if (parent->actionFunc == FUN_00270570) {
        self->actor.shape.rot.y = self->actor.parent->shape.rot.y + (self->megCloneId * 0x4000);
        self->actor.world.pos.y = player->actor.world.pos.y + 5.0f;
        FUN_00379554(self, play);
    } else if (parent->actionFunc == FUN_00555bd4) {
        Actor_Kill(&self->actor);
    }
}

void EnPoSisters_Destroy(Actor* thisx, PlayState* play) {
    EnPoSisters* self = (EnPoSisters*)thisx;
    s32 i;

    LightContext_RemoveLight(play, &play->lightCtx, self->lightNode);
    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    func_0048E654(&self->model);

    for (i = 0; i < ARRAY_COUNT(self->unk_B5C); i++) {
        if (self->unk_B5C[i] != NULL) {
            FUN_005efcec(self->unk_B5C[i]);
            FUN_001dace8(D_0072F7F0, self->unk_B5C[i]);
            self->unk_B5C[i] = NULL;
        }
    }
}
}
