/* armcc 5.04 b82. NON_MATCHING: see EnPametfrog_DefeatGekko. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pametfrog/z_en_pametfrog.c.
 * EnPametfrog_DefeatGekko, in its own unit so the statics in the other units stay inlined.
 * `this` is `self`. The snapper setup is inlined.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * MM3D's: there is no color-filter timer, the wait is 30 frames, and the camera's at point is the
 * world position with its y raised by 10. The eye is then 20 above that. */
#include "game/actors/En_Pametfrog/z_en_pametfrog.h"

extern "C" {

#ifdef NON_MATCHING
// 62 off, one short. play and this are saved before the timer test, where the game saves them once the
// timer reaches zero, and the stack frame is 8 bytes larger.
void EnPametfrog_DefeatGekko(EnPametfrog* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer--;
        if (self->timer == 0) {
            Vec3f at;
            Vec3f eye;
            s16 yaw = FUN_004e81c4(&self->actor, &self->actor.home.pos);
            s16 yawDiff = self->actor.yawTowardsPlayer - yaw;

            yaw = (yawDiff > 0) ? (yaw - 0x2000) : (yaw + 0x2000);
            CopyF32(&at.x, &self->actor.world.pos.x);
            at.y = self->actor.world.pos.y;
            CopyF32(&at.z, &self->actor.world.pos.z);
            at.y += 10.0f;
            eye.x = at.x + Math_SinS(yaw) * 150.0f;
            eye.y = at.y + 20.0f;
            eye.z = at.z + Math_CosS(yaw) * 150.0f;
            Play_SetCameraAtEye(play, self->subCamId, &at, &eye);
            self->timer = 30;
            self->actionFunc = EnPametfrog_DefeatSnapper;
        }
    }
}
#endif
}
