/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_En_Ice/z_eff_ss_en_ice.c and
 * its header. Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: a
 * flying piece lives 15 frames (mm 10) and a normal one its life times 1.5, rounded (20 to 30 frames a second), and
 * after either branch Init stores FUN_00231cb0(play, 0, 1, 48, -1) in the effect's unk_68 and 1 in its unk_6C.
 * EffectSsEnIce_UpdateFlying tests life against 14 (mm 9), tests colorFilterParams & 0xC00000 (MM3D's field is a u32;
 * mm's u16 & 0xC000), sums with FUN_001ee1dc (Math_Vec3f_Sum), and with no actor sets life to 8 after accel.y and
 * velocity.y (mm before them). */
#include "global.h"

extern "C" {

typedef enum EffectSsEnIceType {
    /* 0 */ ENICE_TYPE_FLYING,
    /* 1 */ ENICE_TYPE_NORMAL
} EffectSsEnIceType;

typedef struct EffectSsEnIceInitParams {
    /* 0x00 */ Actor* actor;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ f32 scale;
    /* 0x14 */ Vec3f velocity;
    /* 0x20 */ Vec3f accel;
    /* 0x2C */ Color_RGBA8 primColor;
    /* 0x30 */ Color_RGBA8 envColor;
    /* 0x34 */ s32 life;
    /* 0x38 */ s16 type;
} EffectSsEnIceInitParams; // size = 0x3C

#define rLifespan regs[0]
#define rYaw regs[1]
#define rPitch regs[2]
#define rRotSpeed regs[3]
#define rPrimColorR regs[4]
#define rPrimColorG regs[5]
#define rPrimColorB regs[6]
#define rPrimColorA regs[7]
#define rEnvColorR regs[8]
#define rEnvColorG regs[9]
#define rEnvColorB regs[10]
#define rAlphaMode regs[11]
#define rScale regs[12]

#define PARAMS ((EffectSsEnIceInitParams*)initParamsx)

void EffectSsEnIce_UpdateFlying(PlayState* play, u32 index, EffectSs* self); // 0x499D4C
void EffectSsEnIce_Update(PlayState* play, u32 index, EffectSs* self);       // 0x4F3984
void EffectSsEnIce_Draw(PlayState* play, u32 index, EffectSs* self);         // 0x499A84

u32 EffectSsEnIce_Init(PlayState* play, u32 index, EffectSs* self, void* initParamsx) {
    EffectSsEnIceInitParams* initParams = PARAMS;

    if (initParams->type == ENICE_TYPE_FLYING) {
        Math_Vec3f_Copy(&self->pos, &initParams->pos);

        if (initParams->actor != NULL) {
            Math_Vec3f_Diff(&self->pos, &initParams->actor->world.pos, &self->vec);
        } else {
            Math_Vec3f_Copy(&self->vec, &initParams->pos);
        }

        Math_Vec3f_Copy(&self->velocity, &gZeroVec3f);
        Math_Vec3f_Copy(&self->accel, &gZeroVec3f);
        self->life = 15;
        self->actor = initParams->actor;
        self->draw = EffectSsEnIce_Draw;
        self->update = EffectSsEnIce_UpdateFlying;
        self->rScale = initParams->scale * 100.0f;
        self->rPrimColorR = initParams->primColor.r;
        self->rPrimColorG = initParams->primColor.g;
        self->rPrimColorB = initParams->primColor.b;
        self->rPrimColorA = initParams->primColor.a;
        self->rEnvColorR = initParams->envColor.r;
        self->rEnvColorG = initParams->envColor.g;
        self->rEnvColorB = initParams->envColor.b;
        self->rAlphaMode = 1;
        self->rPitch = Rand_CenteredFloat(0x10000);
    } else if (initParams->type == ENICE_TYPE_NORMAL) {
        Math_Vec3f_Copy(&self->pos, &initParams->pos);
        Math_Vec3f_Copy(&self->vec, &initParams->pos);
        Math_Vec3f_Copy(&self->velocity, &initParams->velocity);
        Math_Vec3f_Copy(&self->accel, &initParams->accel);
        self->life = (s32)(initParams->life * 3.0f / 2 + 0.5f);
        self->draw = EffectSsEnIce_Draw;
        self->update = EffectSsEnIce_Update;
        self->rLifespan = initParams->life;
        self->rScale = initParams->scale * 100.0f;
        self->rYaw = Math_Atan2S_XY(initParams->velocity.z, initParams->velocity.x);
        self->rPitch = 0;
        self->rPrimColorR = initParams->primColor.r;
        self->rPrimColorG = initParams->primColor.g;
        self->rPrimColorB = initParams->primColor.b;
        self->rPrimColorA = initParams->primColor.a;
        self->rEnvColorR = initParams->envColor.r;
        self->rEnvColorG = initParams->envColor.g;
        self->rEnvColorB = initParams->envColor.b;
        self->rAlphaMode = 0;
    } else {
        return 0;
    }

    self->unk_68 = FUN_00231cb0(play, 0, 1, 48, -1);
    self->unk_6C = 1;
    return 1;
}

void EffectSsEnIce_UpdateFlying(PlayState* play, u32 index, EffectSs* self) {
    s16 rand;

    if ((self->actor != NULL) && (self->actor->update != NULL)) {
        if ((self->life >= 14) && (self->actor->colorFilterTimer != 0) &&
            !(self->actor->colorFilterParams & 0xC00000)) {
            FUN_001ee1dc(&self->actor->world.pos, &self->vec, &self->pos);
            self->life++;
        } else if (self->life == 14) {
            self->accel.x = Math_SinS(Math_Vec3f_Yaw(&self->actor->world.pos, &self->pos)) * (Rand_ZeroOne() + 1.0f);
            self->accel.z = Math_CosS(Math_Vec3f_Yaw(&self->actor->world.pos, &self->pos)) * (Rand_ZeroOne() + 1.0f);
            self->accel.y = -1.5f;
            self->velocity.y = 5.0f;
        }
    } else {
        self->actor = NULL;
        if (self->life >= 14) {
            rand = Rand_CenteredFloat(0xFFFF);
            self->accel.x = Math_SinS(rand) * (Rand_ZeroOne() + 1.0f);
            self->accel.z = Math_CosS(rand) * (Rand_ZeroOne() + 1.0f);
            self->accel.y = -1.5f;
            self->velocity.y = 5.0f;
            self->life = 8;
        }
    }
}
}
