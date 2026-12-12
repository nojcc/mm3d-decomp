/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/effects/ovl_Effect_Ss_En_Fire/z_eff_ss_en_fire.c and its header.
 * EffectSsEnFire_Init. `this` is `self`. The fire lives 30 frames, mm's 20 times 1.5. The body-part
 * test compares against 0; mm writes `<= BODYPART_NONE`. */
#include "global.h"

extern "C" {

#define ENFIRE_PARAM_USE_SCALE (1 << 15)

#define rScaleMax regs[0]
#define rScale regs[1]
#define rLifespan regs[2]
#define rUnused regs[3]
#define rPitch regs[4]
#define rYaw regs[5]
#define rReg6 regs[6]
#define rBodyPart regs[7]
#define rFlags regs[8]
#define rScroll regs[9]

#define PARAMS ((EffectSsEnFireInitParams*)initParamsx)

void EffectSsEnFire_Draw(PlayState* play, u32 index, EffectSs* self);   // 0x4E1A58
void EffectSsEnFire_Update(PlayState* play, u32 index, EffectSs* self); // 0x4E1BB8

u32 EffectSsEnFire_Init(PlayState* play, u32 index, EffectSs* self, void* initParamsx) {
    EffectSsEnFireInitParams* initParams = PARAMS;

    Math_Vec3f_Copy(&self->pos, &initParams->pos);
    Math_Vec3f_Copy(&self->velocity, &gZeroVec3f);
    Math_Vec3f_Copy(&self->accel, &gZeroVec3f);
    self->life = 30;
    self->rLifespan = self->life;
    self->actor = initParams->actor;
    self->rScroll = Rand_ZeroOne() * 20.0f;
    self->draw = EffectSsEnFire_Draw;
    self->update = EffectSsEnFire_Update;
    self->rUnused = -15;

    if (initParams->bodyPart < 0) {
        self->rYaw = Math_Vec3f_Yaw(&initParams->actor->world.pos, &initParams->pos) - initParams->actor->shape.rot.y;
        self->rPitch =
            Math_Vec3f_Pitch(&initParams->actor->world.pos, &initParams->pos) - initParams->actor->shape.rot.x;
        self->vec.z = Math_Vec3f_DistXYZ(&initParams->pos, &initParams->actor->world.pos);
    }

    self->rScaleMax = initParams->scale;

    if (initParams->params & ENFIRE_PARAM_USE_SCALE) {
        self->rScale = initParams->scale;
    } else {
        self->rScale = 0;
    }

    self->rReg6 = initParams->params & 0x7FFF;
    self->rBodyPart = initParams->bodyPart;
    self->rFlags = initParams->flags;

    return 1;
}
}
