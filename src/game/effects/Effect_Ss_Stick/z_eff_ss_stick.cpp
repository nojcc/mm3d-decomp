/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_Stick/z_eff_ss_stick.c and its
 * header. EffectSsStick_Init is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "copy_vec3f.h"
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the stick is a model of its own (0x3F3894). 12 words off: the register the two vectors are copied through
// (0x3F37FC).
typedef struct EffectSsStickInitParams {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ s16 yaw;
} EffectSsStickInitParams;

#define rObjectSlot regs[0]
#define rYaw regs[1]

#define PARAMS ((EffectSsStickInitParams*)initParamsx)

void FUN_004ca6fc(PlayState* play, u32 index, EffectSs* self); // 0x4CA6FC, mm's EffectSsStick_Draw
void FUN_004ca88c(PlayState* play, u32 index, EffectSs* self); // 0x4CA88C, mm's EffectSsStick_Update

u32 EffectSsStick_Init(PlayState* play, u32 index, EffectSs* self, void* initParamsx) {
    EffectSsStickInitParams* initParams = PARAMS;

    self->rObjectSlot = Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP);
    CopyVec3f(&self->pos, &initParams->pos);
    CopyVec3f(&self->vec, &self->pos);
    self->rYaw = initParams->yaw;
    self->velocity.x = Math_SinS(initParams->yaw) * 6.0f;
    self->velocity.z = Math_CosS(initParams->yaw) * 6.0f;
    self->velocity.y = 26.0f;
    self->accel.y = -4.0f;
    self->life = 30;
    self->draw = FUN_004ca6fc;
    self->update = FUN_004ca88c;
    self->unk_68 = FUN_00231cb0(play, 0, 1, 53, -1);
    self->unk_6C = 1;
    return 1;
}
#endif
}
