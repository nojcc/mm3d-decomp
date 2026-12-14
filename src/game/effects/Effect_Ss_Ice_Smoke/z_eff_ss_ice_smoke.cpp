/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/effects/ovl_Effect_Ss_Ice_Smoke/z_eff_ss_ice_smoke.c.
 * EffectSsIceSmoke_Update. The fade starts at life 15 (mm's 10) and the rise is 7 (mm's 10). */
#include "game/effects/Effect_Ss_Ice_Smoke/z_eff_ss_ice_smoke.h"

#define rAlpha regs[0]

extern "C" {

void EffectSsIceSmoke_Update(PlayState* play, u32 index, EffectSs* self) {
    if (self->life < 15) {
        Math_StepToS(&self->rAlpha, 0, 10);
    } else if (self->rAlpha < 100) {
        self->rAlpha += 7;
    }
}
}
