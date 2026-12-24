/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dy_Extra/z_en_dy_extra.c.
 * EnDyExtra_WaitForTrigger. `this` is `self`. Once triggered the timer is 75, mm's 50.
 * EnDyExtra_Fall fades by 0.02f * 2.0f / 3.0f a frame (mm's 0.02) and dies below that.
 * Grouping the product as 0.02f * (2.0f / 3.0f) is one ulp off the game's constant. */
#include "game/actors/En_Dy_Extra/z_en_dy_extra.h"

extern "C" {

void EnDyExtra_WaitForTrigger(EnDyExtra* self, PlayState* play) {
    Math_ApproachF(&self->actor.gravity, 0.0f, 0.1f, 0.005f);

    if (self->actor.world.pos.y < -85.0f) {
        self->actor.velocity.y = 0.0f;
    }

    if ((self->timer == 0) && self->trigger) {
        self->timer = 75;
        self->actionFunc = EnDyExtra_Fall;
    }
}

void EnDyExtra_Fall(EnDyExtra* self, PlayState* play) {
    Math_ApproachF(&self->actor.gravity, 0.0f, 0.1f, 0.005f);

    if ((self->timer == 0) || (self->alphaScale < 0.02f * 2.0f / 3.0f)) {
        Actor_Kill(&self->actor);
        return;
    }

    self->alphaScale -= 0.02f * 2.0f / 3.0f;

    if (self->actor.world.pos.y < -85.0f) {
        self->actor.velocity.y = 0.0f;
    }
}

// 0x4248F4, mm's EnDyExtra_Destroy by the destroy slot of the actor's profile (0x675074); mm's is empty, MM3D's frees
// the model.
void FUN_004248f4(Actor* thisx, PlayState* play) {
    EnDyExtra* self = (EnDyExtra*)thisx;

    func_0048E654(&self->model);
}
}
