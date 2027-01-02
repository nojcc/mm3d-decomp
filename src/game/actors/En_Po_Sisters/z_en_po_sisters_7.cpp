/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Sisters/z_en_po_sisters.c.
 * FUN_0027a3c0 (0x27A3C0) is mm's EnPoSisters_DamageFlinch, with EnPoSisters_SetupFlee and
 * EnPoSisters_SetupDeathStage1 inlined. `this` is `self`. MM3D's: unk_288 is 0 where mm's type is
 * POE_SISTERS_TYPE_MEG; the flee animation is index 3 (0x27A40C), the speed is set before fleeTimer (0x27A430,
 * 0x27A434), and that is 8, mm's 5 (0x27A424); the parent's height is copied through a core register (0x27A4F0,
 * 0x27A4F4), written CopyF32. FUN_004cfab0 is SkelAnime_Update, FUN_00414658 EnPoSisters_MegCloneVanish, FUN_004196cc
 * EnPoSisters_MatchPlayerXZ, FUN_0027c49c EnPoSisters_Flee and FUN_00555bd4 EnPoSisters_DeathStage1. */
#include "game/actors/En_Po_Sisters/z_en_po_sisters.h"

extern "C" {

static void EnPoSisters_SetupFlee(EnPoSisters* self) {
    Animation_MorphToLoop(&self->skelAnime, 3, -3.0f);
    self->actor.world.rot.y = BINANG_ROT180(self->actor.shape.rot.y);
    self->actor.speed = 5.0f;
    self->fleeTimer = 8;
    self->poSisterFlags |=
        (POE_SISTERS_FLAG_MATCH_PLAYER_HEIGHT | POE_SISTERS_FLAG_UPDATE_SHAPE_ROT | POE_SISTERS_FLAG_CHECK_AC);
    self->actionFunc = FUN_0027c49c;
}

static void EnPoSisters_SetupDeathStage1(EnPoSisters* self) {
    self->deathTimer = 0;
    self->actor.speed = 0.0f;
    self->actor.world.pos.y += 42.0f;
    self->actor.shape.yOffset = -6000.0f;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->poSisterFlags = 0;
    self->actionFunc = FUN_00555bd4;
}

void FUN_0027a3c0(EnPoSisters* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime) && !(self->actor.flags & ACTOR_FLAG_ATTACHED_TO_ARROW)) {
        if (self->actor.colChkInfo.health != 0) {
            if (self->unk_288 != 0) {
                EnPoSisters_SetupFlee(self);
            } else if (self->megCloneId != POE_SISTERS_MEG_REAL) {
                FUN_00414658(self, NULL);
            } else {
                FUN_00414658(self, play);
            }
        } else {
            EnPoSisters_SetupDeathStage1(self);
        }
    }

    if (self->megCloneId != POE_SISTERS_MEG_REAL) {
        s32 alpha;

        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.parent->shape.rot.y,
                           (self->megCloneId == POE_SISTERS_MEG_CLONE2) ? 0x800 : 0x400);
        alpha = ((SkelAnime_GetEndFrame(&self->skelAnime) - FUN_004ab850(&self->skelAnime)) * 255.0f) /
                SkelAnime_GetEndFrame(&self->skelAnime);
        self->color.a = CLAMP(alpha, 0, 255);
        CopyF32(&self->actor.world.pos.y, &self->actor.parent->world.pos.y);
        FUN_004196cc(self, play);
    } else if (self->unk_288 != 0) {
        Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    }
}
}
