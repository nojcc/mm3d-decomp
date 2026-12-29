/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.c.
 * EnDinofos_SetupLand in its own unit: in the one that has EnDinofos_JumpSlash the compiler inlines it there. `this` is
 * `self`. MM3D's: the animations are indices, 1 for gDinolfosLandAnim (0x30044C) and 6 for gDinolfosAttackAnim
 * (0x30045C), through FUN_0050f550; the last frame is FUN_00240c08, which takes the skeleton (0x300464); and it is
 * stored through the skeleton's accessor (0x30046C to 0x300474).
 * EnDinofos_Jump's own body is mm's; MM3D inlines EnDinofos_SetupLand in it (0x55A50C to 0x55A584). */
#include "game/actors/En_Dinofos/z_en_dinofos.h"

extern "C" {

void EnDinofos_SetupLand(EnDinofos* self) {
    if (self->actionFunc != EnDinofos_JumpSlash) {
        FUN_0050f550(&self->skelAnime, EN_DINOFOS_ANIM_LAND);
    } else {
        SkelAnime_SetEndFrame(&self->skelAnime, FUN_00240c08(&self->skelAnime, EN_DINOFOS_ANIM_ATTACK));
    }

    if (self->actor.speed < 0.0f) {
        self->isJumpingBackward = true;
    } else {
        self->isJumpingBackward = false;
    }

    self->actor.speed = 0.0f;
    EnDinofos_EnableBumperCollision(self);
    Actor_PlaySfx(&self->actor, NA_SE_EN_BOMCHU_WALK);
    self->actionFunc = EnDinofos_Land;
}

void EnDinofos_Jump(EnDinofos* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnDinofos_SetupLand(self);
    }
}
}
