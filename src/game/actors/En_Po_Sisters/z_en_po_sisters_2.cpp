/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Sisters/z_en_po_sisters.c.
 * FUN_002c315c (0x2C315C) is mm's EnPoSisters_SetupAimlessIdleFlying. It is apart from z_en_po_sisters.cpp because
 * the game calls it out of line there. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; the
 * animation is an index and Rand_S16Offset is MM3D's frame-scaled FUN_001f7488. EnPoSisters_PoeSpawn: MM3D tests
 * unk_288 against 0 (0x2540E4) where mm tests type against POE_SISTERS_TYPE_MEG, and FUN_00414658 stands where mm has
 * EnPoSisters_MegCloneVanish. FUN_004ab850 reads the frame, and armlink puts SkelAnime_GetEndFrame's load in place of
 * its call (0x254164). FUN_0024c268 (0x24C268) is mm's EnPoSisters_AttackConnectDrift, with FUN_002c315c inlined and
 * the same test of unk_288 (0x24C2C8); its turn is 2/3 of mm's a frame (0x24C340 to 0x24C348). */
#include "game/actors/En_Po_Sisters/z_en_po_sisters.h"

extern "C" {

void FUN_002c315c(EnPoSisters* self) {
    if (self->actionFunc != FUN_0024f320) {
        Animation_MorphToLoop(&self->skelAnime, 4, -3.0f);
    }
    self->idleFlyingAnimationCounter = FUN_001f7488(15, 3);
    self->poSisterFlags |=
        (POE_SISTERS_FLAG_CHECK_Z_TARGET | POE_SISTERS_FLAG_UPDATE_SHAPE_ROT | POE_SISTERS_FLAG_CHECK_AC);
    self->actionFunc = FUN_0053c7f8;
}

void FUN_0024c268(EnPoSisters* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    self->actor.shape.rot.y -= TRUNCF_BINANG(self->actor.speed * 10.0f * 128.0f * 2.0f / 3.0f);

    if (Math_StepToF(&self->actor.speed, 0.0f, 0.1f)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        if (self->unk_288 != 0) {
            FUN_002c315c(self);
        } else {
            Actor_PlaySfx(&self->actor, 0x1000557);
            FUN_00414658(self, play);
        }
    }
}

void EnPoSisters_PoeSpawn(EnPoSisters* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        self->color.a = 255;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->poSisterFlags |= (POE_SISTERS_FLAG_UPDATE_BGCHECK_INFO | POE_SISTERS_FLAG_MATCH_PLAYER_HEIGHT);
        if (self->unk_288 == 0) {
            FUN_00414658(self, play);
        } else {
            FUN_002c315c(self);
        }
    } else {
        f32 alphaPercent = FUN_004ab850(&self->skelAnime) / SkelAnime_GetEndFrame(&self->skelAnime);
        s32 alpha = 255.0f * alphaPercent;

        self->color.a = CLAMP(alpha, 0, 255);
    }
}
}
