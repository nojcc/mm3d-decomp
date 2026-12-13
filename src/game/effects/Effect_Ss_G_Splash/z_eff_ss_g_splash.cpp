/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/effects/ovl_Effect_Ss_G_Splash/z_eff_ss_g_splash.c. EffectSsGSplash_Update.
 * `this` is `self`.
 * MM3D's: the second splash is spawned at the same position, and the life test is 10.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"

#define rgTexIndex regs[0]
#define rgScale regs[1]
#define rgTexIndexStep regs[2]
#define rType regs[11]

extern "C" {

void EffectSsGSplash_Update(PlayState* play, u32 index, EffectSs* self) {
    if ((self->rType == 1) && (self->life == 10)) {
        Vec3f newSplashPos;

        CopyF32(&newSplashPos.x, &self->pos.x);
        CopyF32(&newSplashPos.y, &self->pos.y);
        CopyF32(&newSplashPos.z, &self->pos.z);

        EffectSsGSplash_Spawn(play, &newSplashPos, NULL, NULL, 2, self->rgScale / 2);
    }
    self->rgTexIndex += self->rgTexIndexStep;
}
}
