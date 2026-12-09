/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Crow/z_en_crow.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnCrow_SetupFlyIdle
 * is static (MM3D inlines it into EnCrow_Respawn) and sets timer to 150 (mm's 100).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Crow/z_en_crow.h"

extern "C" {

#ifdef NON_MATCHING
// 15 words off: the game stores playSpeed through the skelAnime base in a register of its own, and before the
// collider's acFlags; armcc stores it from this at its offset, last.
static void EnCrow_SetupFlyIdle(EnCrow* self) {
    self->timer = 150;
    self->collider.base.acFlags |= AC_ON;
    self->actionFunc = EnCrow_FlyIdle;
    self->skelAnime.playSpeed = 1.0f;
}

void EnCrow_Respawn(EnCrow* self, PlayState* play) {
    f32 scaleTarget;

    if (self->timer != 0) {
        self->timer--;
    }
    if (self->timer == 0) {
        SkelAnime_Update(&self->skelAnime);
        self->actor.draw = EnCrow_Draw;
        if (self->actor.params != GUAY_TYPE_NORMAL) {
            scaleTarget = 0.03f;
        } else {
            scaleTarget = 0.01f;
        }
        if (Math_StepToF(&self->actor.scale.x, scaleTarget, scaleTarget * 0.1f)) {
            self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            self->actor.colChkInfo.health = 1;
            EnCrow_SetupFlyIdle(self);
        }
        CopyF32(&self->actor.scale.y, &self->actor.scale.x);
        CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    }
}
#endif
}
