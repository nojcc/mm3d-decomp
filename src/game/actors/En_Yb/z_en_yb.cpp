/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Yb/z_en_yb.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Yb/z_en_yb.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: this + 0x800 for shadowPos.y is formed in r1 where the game keeps this + 0xA00 in r0. MM3D compares
// the floor's height above the old position.
void EnYb_ActorShadowFunc(Actor* thisx, Lights* mapper, PlayState* play) {
    Vec3f oldPos;
    EnYb* self = (EnYb*)thisx;

    if (self->alpha > 0) {
        if (self->animIndex == 2) {
            f32 tempScale = (((27.0f - self->shadowPos.y) + self->actor.world.pos.y) * ((1 / 2.25f) * 0.001f)) + 0.01f;
            self->actor.scale.x = tempScale;
        }
        Math_Vec3f_Copy(&oldPos, &self->actor.world.pos);
        Math_Vec3f_Copy(&self->actor.world.pos, &self->shadowPos);
        func_800B4AEC(play, &self->actor, 50.0f);

        if (self->actor.floorHeight > oldPos.y) {
            self->actor.world.pos.y = self->actor.floorHeight;
        } else {
            self->actor.world.pos.y = oldPos.y;
        }

        ActorShadow_DrawCircle(&self->actor, mapper, play);
        Math_Vec3f_Copy(&self->actor.world.pos, &oldPos);
        self->actor.scale.x = 0.01f;
    }
}
#endif
}
