/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wf/z_en_wf.c.
 * func_80992784. `this` is `self`. MM3D's: the floor's height is copied through a core register (0x2FE300), so that
 * copy is CopyF32 (CONTRIBUTING section 6). */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

#ifdef NON_MATCHING
// 11 words off: the game stores the speeds and the height before shape.rot.x (0x2FE328).
void func_80992784(EnWf* self, PlayState* play) {
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x9C4);
    if (FUN_004cfab0(&self->skelAnime) &&
        (self->actor.bgCheckFlags & (BGCHECKFLAG_GROUND | BGCHECKFLAG_GROUND_TOUCH))) {
        self->actor.shape.rot.x = 0;
        self->actor.world.rot.y = self->actor.yawTowardsPlayer;
        self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        self->actor.velocity.y = 0.0f;
        self->actor.speed = 0.0f;
        CopyF32(&self->actor.world.pos.y, &self->actor.floorHeight);
        if (!Actor_OtherIsTargeted(play, &self->actor)) {
            FUN_002ff744(self);
        } else {
            FUN_0030b5d0(self);
        }
    }
}
#endif
}
