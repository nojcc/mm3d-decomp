/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pametfrog/z_en_pametfrog.c:
 * EnPametfrog_SetupLookAround, which EnPametfrog_MeleeAttack (z_en_pametfrog.cpp) calls out of line, and
 * EnPametfrog_JumpOnGround, which EnPametfrog_JumpToLink calls out of line, where armcc would inline them in one
 * unit. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, MM3D's animations, which are
 * indices (FUN_00515538, morphing in over 2 frames where mm plays at once), frames scaled to 30 a second
 * (Animation_OnFrame is FUN_0022dc60 with a 2/3 step), and the byte at 0x281 MM3D also clears.
 * EnPametfrog_JumpWaterEffects is static: MM3D inlines it.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Pametfrog/z_en_pametfrog.h"

extern "C" {

void EnPametfrog_SetupLookAround(EnPametfrog* self) {
    FUN_00515538(&self->skeleton.skelAnime, GEKKO_ANIM_LOOK_AROUND, -2.0f);
    EnPametfrogSkeleton_SetUnk89(&self->skeleton, 0);
    self->collider.base.atFlags &= ~AT_ON;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.speed = 0.0f;
    self->actionFunc = EnPametfrog_LookAround;
}

static void EnPametfrog_JumpWaterEffects(EnPametfrog* self, PlayState* play) {
    Vec3f pos;

    if (self->actor.depthInWater > 0.0f) {
        CopyF32(&pos.x, &self->actor.world.pos.x);
        CopyF32(&pos.z, &self->actor.world.pos.z);
        pos.y = self->actor.world.pos.y + self->actor.depthInWater;
        EffectSsGRipple_Spawn(play, &pos, 150, 550, 0);
        pos.y += 8.0f;
        EffectSsGSplash_Spawn(play, &pos, NULL, NULL, 0, 550);
    }
}

void EnPametfrog_JumpOnGround(EnPametfrog* self, PlayState* play) {
    if (FUN_0022dc60(&self->skeleton.skelAnime, 1.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_JUMP);
    } else if (FUN_0022dc60(&self->skeleton.skelAnime, 11.0f, 2.0f / 3)) {
        EnPametfrog_JumpWaterEffects(self, play);
        Actor_PlaySfx(&self->actor, NA_SE_EV_WALK_WATER);
    }
}
}
