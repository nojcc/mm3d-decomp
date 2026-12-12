/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/effects/ovl_Effect_En_Ice_Block/z_eff_en_ice_block.c.
 * EffectEnIceBlock_Init. `this` is `self`. The block lives 60 frames (mm's 40), and the object check is absent. */
#include "global.h"

extern "C" {

#define rScale regs[1]
#define rRot regs[2]
#define rRotVel regs[3]

#define PARAMS ((EffectEnIceBlockInitParams*)initParamsx)

void EffectEnIceBlock_Update(PlayState* play, u32 index, EffectSs* self); // 0x4F24B8
void EffectEnIceBlock_Draw(PlayState* play, u32 index, EffectSs* self);   // 0x4F237C

u32 EffectEnIceBlock_Init(PlayState* play, u32 index, EffectSs* self, void* initParamsx) {
    EffectEnIceBlockInitParams* params = PARAMS;

    Math_Vec3f_Copy(&self->pos, &params->pos);
    Math_Vec3f_Copy(&self->velocity, &params->velocity);
    Math_Vec3f_Copy(&self->accel, &params->accel);
    self->rScale = params->scale;
    self->rRot = Rand_ZeroOne() * 65535.0f;
    self->rRotVel = (s32)(Rand_ZeroOne() * 512.0f) + 0x400;
    self->life = 60;

    self->draw = EffectEnIceBlock_Draw;
    self->update = EffectEnIceBlock_Update;

    return 1;
}
}
