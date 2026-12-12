/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_G_Spk/z_eff_ss_g_spk.c.
 * EffectSsGSpk_Update. The spark's velocity gains 2/3 of its acceleration, and its scale steps by 2/3,
 * rounded (STEP_30FPS). */
#include "global.h"

#define rTexIndex regs[8]
#define rScale regs[9]
#define rScaleStep regs[10]

// x * 2 / 3, rounded half away from zero
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

#ifdef NON_MATCHING
// 5 off, same size. The scale step multiplies by 2 into s0 and keeps 1/3 in s1; the game multiplies into s1
// and keeps 1/3 in s0.
void EffectSsGSpk_Update(PlayState* play, u32 index, EffectSs* self) {
    self->accel.x = (Rand_ZeroOne() - 0.5f) * 3.0f;
    self->accel.z = (Rand_ZeroOne() - 0.5f) * 3.0f;

    if (self->actor != NULL) {
        if ((self->actor->category == ACTORCAT_EXPLOSIVES) && (self->actor->update != NULL)) {
            self->pos.x = self->actor->world.pos.x + self->vec.x;
            self->pos.y = self->actor->world.pos.y + self->vec.y;
            self->pos.z = self->actor->world.pos.z + self->vec.z;
            if (self->actor->depthInWater >= 20.0f) {
                self->life = 0;
            }
        }
    }

    self->vec.x += self->accel.x * (2.0f / 3.0f);
    self->vec.z += self->accel.z * (2.0f / 3.0f);

    self->rTexIndex++;
    self->rTexIndex &= 3;
    self->rScale += STEP_30FPS(self->rScaleStep);
}
#endif
}
