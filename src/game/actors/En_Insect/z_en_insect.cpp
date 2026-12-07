/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Insect/z_en_insect.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's steps, 2/3 of
 * mm's for 30 frames a second: EnInsect_Drown turns by 333 and 133 (mm's 500 and 200) and shrinks by
 * 0.00005f * 2 / 3, computing the new scale first. */
#include "game/actors/En_Insect/z_en_insect.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off: rot.y's sum lands in r2 rather than r1, and the clamp's bit pattern is loaded before its store.
void EnInsect_Drown(EnInsect* self, PlayState* play) {
    f32 scale = self->actor.scale.x - 0.00005f * (2.0f / 3);

    self->actor.shape.rot.x -= 333;
    self->actor.shape.rot.y += 133;
    Actor_SetScale(&self->actor, CLAMP_MIN(scale, 0.001f));

    if ((self->actor.depthInWater > 5.0f) && (self->actor.depthInWater < 30.0f) && (Rand_ZeroOne() < 0.3f)) {
        EffectSsBubble_Spawn(play, &self->actor.world.pos, -5.0f, 5.0f, 5.0f, (Rand_ZeroOne() * 0.04f) + 0.02f);
    }

    if (self->actionTimer <= 0) {
        Actor_Kill(&self->actor);
    }
}
#endif
}
