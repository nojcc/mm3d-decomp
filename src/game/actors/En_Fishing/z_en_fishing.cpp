/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fishing/z_en_fishing.c.
 * MM3D's: the splash is always 20 particles at scale 0.3f. mm also has a 30-particle splash at 0.5f
 * when unk_1A4 >= 45, and an empty `if (unk_1A4)` that its comment says is necessary to match.
 * func_809036BC does not match yet (NON_MATCHING). */
#include "game/actors/En_Fishing/z_en_fishing.h"

extern "C" {

#ifdef NON_MATCHING
// 57 off, two long. Copying world.pos is an ldm/stm through core registers; the game vldr's each component and
// fuses the multiply by 3 into vmla. The loop index and the play base follow into the other registers.
void func_809036BC(EnFishing* self, PlayState* play) {
    s16 i;
    f32 scale = 0.3f;
    Vec3f pos;
    Vec3f velocity;
    f32 speedXZ;
    f32 angle;

    for (i = 0; i < 20; i++) {
        speedXZ = (Rand_ZeroFloat(1.5f) + 0.5f) * scale;
        angle = Rand_ZeroFloat(6.28f);

        velocity.x = sinf(angle) * speedXZ;
        velocity.z = cosf(angle) * speedXZ;
        velocity.y = Rand_ZeroFloat(2.0f) + 2.0f;

        pos = self->actor.world.pos;
        pos.x += (velocity.x * 3.0f);
        pos.y += (velocity.y * 3.0f);
        pos.z += (velocity.z * 3.0f);

        EnFishing_SpawnDustSplash(&self->actor.projectedPos, play->specialEffects, &pos, &velocity,
                                  (Rand_ZeroFloat(0.02f) + 0.025f) * scale);
    }
}
#endif
}
