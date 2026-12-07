/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Encount2/z_en_encount2.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * EnEncount2_Idle's oscillationAngle steps by 1000.0f (mm's 1500.0f, scaled by 2 / 3 for 30 frames a second), and
 * after a hit it calls FUN_00512adc with the collider's first element and whether the hit left the balloon whole
 * (arg2: false when it pops).
 */
#include "game/actors/En_Encount2/z_en_encount2.h"

extern "C" {

void EnEncount2_Idle(EnEncount2* self, PlayState* play) {
    self->oscillationAngle += 1000.0f;
    self->dyna.actor.velocity.y = Math_SinS(self->oscillationAngle);
    Math_ApproachF(&self->scale, 0.1f, 0.3f, 0.01f);

    if (self->collider.base.acFlags & AC_HIT) {
        s32 arg2 = true;

        if (self->dyna.actor.colChkInfo.damageEffect == 0xE) {
            self->dyna.actor.colChkInfo.health = 0;
            self->isPopped = true;
            self->actionFunc = EnEncount2_Popped;
            arg2 = false;
        }
        FUN_00512adc(play, &self->collider.elements[0].base, arg2);
    }
}
}
