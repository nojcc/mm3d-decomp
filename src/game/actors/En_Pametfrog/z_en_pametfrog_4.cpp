/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Pametfrog/z_en_pametfrog.c.
 * EnPametfrog_JumpOnGround in its own unit. EnPametfrog_JumpWaterEffects is inlined. Animation_OnFrame is
 * FUN_0022dc60, on frames 1 and 11, with 2/3. The jump sound is 0x10005C3 and the water step is 0x1000358.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Pametfrog/z_en_pametfrog.h"

#define NA_SE_EN_FROG_JUMP 0x10005C3
#define NA_SE_EV_WALK_WATER 0x1000358

extern "C" {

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
    if (FUN_0022dc60(&self->skelAnime, 1.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FROG_JUMP);
    } else if (FUN_0022dc60(&self->skelAnime, 11.0f, 2.0f / 3)) {
        EnPametfrog_JumpWaterEffects(self, play);
        Actor_PlaySfx(&self->actor, NA_SE_EV_WALK_WATER);
    }
}
}
