/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zo/z_en_zo.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * FUN_002e980c is mm's EnZo_Destroy, the destroy slot of the profile at 0x687734; MM3D also frees the skeleton
 * (FUN_001fd148, 0x2E982C). */
#include "game/actors/En_Zo/z_en_zo.h"

extern "C" {

void FUN_002e980c(Actor* thisx, PlayState* play) {
    EnZo* self = (EnZo*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

void EnZo_TreadWater(EnZo* self, PlayState* play) {
    f32 targetYVel;

    if (self->actor.depthInWater < (sREG(0) + 50.0f)) {
        targetYVel = -1.0f;
    } else {
        targetYVel = 1.0f;
    }
    Math_ApproachF(&self->actor.velocity.y, targetYVel, (sREG(1) + 18.0f) * 0.01f, (sREG(2) + 12.0f) * 0.01f);
}
}
