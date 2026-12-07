/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.c:
 * EnBigpo_SetupIdleFlying, which MM3D calls from EnBigpo_SpinningDown rather than inlining it (z_en_bigpo.cpp). The
 * missed-attack idle and the hover cycle last 120 and 60 frames, mm's 80 and 40. */
#include "game/actors/En_Bigpo/z_en_bigpo.h"

extern "C" {

#ifdef NON_MATCHING
// 11 words off: MM3D copies world.pos.y into savedHeight through a core register (ldr/str at self + 0x7E4), where
// this goes through s0 and a base for the vstr; the 60 is also loaded a store later.
void EnBigpo_SetupIdleFlying(EnBigpo* self) {
    Animation_MorphToLoop(&self->skelAnime, EN_BIGPO_ANIM_FLOAT, -5.0f);
    // if poe missed attack, idle 4 seconds, otherwise its reappearing: attack immediately
    if (self->actionFunc == EnBigpo_SpinningDown) {
        self->idleTimer = 120;
    } else {
        self->idleTimer = 0;
    }
    self->hoverHeightCycleTimer = 60;
    self->actor.velocity.y = 0.0f;
    self->savedHeight = self->actor.world.pos.y;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->collider.base.acFlags |= AC_ON;
    self->collider.base.ocFlags1 |= OC1_ON;
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = EnBigpo_IdleFlying;
}
#endif
}
