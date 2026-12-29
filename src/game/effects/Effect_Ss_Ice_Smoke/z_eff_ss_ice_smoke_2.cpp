/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_Ice_Smoke/z_eff_ss_ice_smoke.c.
 * EffectSsIceSmoke_Init, the init of the effect table's entry 0x24 (0x66DC04). `this` is `self`. MM3D's: life is 75
 * (0x476EF8; mm's 50), regs[5] says whether the scale was negative (0x476ED4, 0x476EEC), and the smoke of a negative
 * scale has a model of its own, animated in a loop (0x476F2C to 0x476F74); the other gets the texture coordinates
 * D_00623C2C (0x476F14). */
#include "game/effects/Effect_Ss_Ice_Smoke/z_eff_ss_ice_smoke.h"

#define rAlpha regs[0]
#define rScale regs[1]
#define rScrollX regs[2]
#define rScrollY regs[3]

extern "C" {

u32 EffectSsIceSmoke_Init(PlayState* play, u32 index, EffectSs* self, void* initParamsx) {
    EffectSsIceSmokeInitParams* initParams = (EffectSsIceSmokeInitParams*)initParamsx;

    Math_Vec3f_Copy(&self->pos, &initParams->pos);
    Math_Vec3f_Copy(&self->velocity, &initParams->velocity);
    Math_Vec3f_Copy(&self->accel, &initParams->accel);
    self->rAlpha = 0;
    self->rScale = ABS_ALT(initParams->scale);
    if (initParams->scale < 0) {
        self->rScrollX = 1;
        self->rScrollY = 2;
        self->regs[5] = 1;
    } else {
        self->rScrollX = 3;
        self->rScrollY = 15;
        self->regs[5] = 0;
    }
    self->life = 75;
    self->draw = FUN_004b5c40;
    self->update = EffectSsIceSmoke_Update;

    if (self->regs[5] == 1) {
        self->unk_68 = FUN_00231cb0(play, 0, 1, 157, 70);
        self->unk_68->materialAnim->SetLoop(1);
        self->unk_68->materialAnim->SetSpeed(1.0f);
    } else {
        FUN_0021a1d4(*self->unk_64, D_00623C2C);
    }

    return 1;
}
}
