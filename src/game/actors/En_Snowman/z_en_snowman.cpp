/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Snowman/z_en_snowman.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; the offset is multiplied by
 * the sine and cosine rather than they by it, and mm's sDust statics are sEnSnowmanDust here so that their names are
 * unique. */
#include "game/actors/En_Snowman/z_en_snowman.h"

extern "C" {

extern Vec3f sEnSnowmanDustVelocity;
static Color_RGBA8 sEnSnowmanDustPrimColor = { 250, 250, 250, 255 };

static Color_RGBA8 sEnSnowmanDustEnvColor = { 180, 180, 180, 255 };

void EnSnowman_SpawnCircularDustEffect(EnSnowman* self, PlayState* play) {
    s16 angle = 0;
    Vec3f pos;
    f32 offset;
    s32 i;

    pos.y = (Rand_ZeroFloat(10.0f) * self->eenoScale) + self->actor.world.pos.y;
    for (i = 0; i < 16; i++) {
        offset = (Rand_ZeroFloat(10.0f) + 20.0f) * self->eenoScale;
        pos.x = (offset * Math_SinS(angle)) + self->actor.world.pos.x;
        pos.z = (offset * Math_CosS(angle)) + self->actor.world.pos.z;
        func_800B0DE0(play, &pos, &sEnSnowmanDustVelocity, &gZeroVec3f, &sEnSnowmanDustPrimColor,
                      &sEnSnowmanDustEnvColor, self->eenoScale * 400.0f, 10);
        angle += 0x1000;
    }
}
}
