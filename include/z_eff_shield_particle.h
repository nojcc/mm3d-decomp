// Shield particles, the sparks where a blow lands (z_eff_shield_particle.cpp). From zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, include/z64eff_shield_particle.h, as far as it is used; MM3D's layout.
#ifndef MM3D_Z_EFF_SHIELD_PARTICLE_H
#define MM3D_Z_EFF_SHIELD_PARTICLE_H

#include "global.h"
#include "unk_79cec0.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EffectShieldParticleElement {
    /* 0x00 */ f32 initialSpeed;
    /* 0x04 */ f32 endXChange;
    /* 0x08 */ f32 endX;
    /* 0x0C */ f32 startXChange;
    /* 0x10 */ f32 startX;
    /* 0x14 */ s16 yaw;
    /* 0x16 */ s16 pitch;
} EffectShieldParticleElement; // size = 0x18

// mm's, with MM3D's LightPoint and params from +0x30.
typedef struct EffectShieldParticleInit {
    /* 0x00 */ u8 numElements;
    /* 0x02 */ Vec3s position;
    /* 0x08 */ Color_RGBA8 primColorStart;
    /* 0x0C */ Color_RGBA8 envColorStart;
    /* 0x10 */ Color_RGBA8 primColorMid;
    /* 0x14 */ Color_RGBA8 envColorMid;
    /* 0x18 */ Color_RGBA8 primColorEnd;
    /* 0x1C */ Color_RGBA8 envColorEnd;
    /* 0x20 */ f32 deceleration;
    /* 0x24 */ f32 maxInitialSpeed;
    /* 0x28 */ f32 lengthCutoff;
    /* 0x2C */ u8 duration;
    /* 0x30 */ LightPoint lightPoint;
    /* 0x44 */ s32 lightDecay;
} EffectShieldParticleInit; // size = 0x48

typedef struct EffectShieldParticle {
    /* 0x000 */ EffectShieldParticleElement elements[16];
    /* 0x180 */ u8 numElements;
    /* 0x182 */ Vec3s position;
    /* 0x188 */ Color_RGBA8 primColorStart;
    /* 0x18C */ Color_RGBA8 envColorStart;
    /* 0x190 */ Color_RGBA8 primColorMid;
    /* 0x194 */ Color_RGBA8 envColorMid;
    /* 0x198 */ Color_RGBA8 primColorEnd;
    /* 0x19C */ Color_RGBA8 envColorEnd;
    /* 0x1A0 */ f32 deceleration;
    /* 0x1A4 */ char unk_1A4[0x4];
    /* 0x1A8 */ f32 maxInitialSpeed;
    /* 0x1AC */ f32 lengthCutoff;
    /* 0x1B0 */ u8 duration;
    /* 0x1B1 */ u8 timer;
    /* 0x1B4 */ LightInfo lightInfo;
    /* 0x1CC */ LightNode* lightNode;
    /* 0x1D0 */ s32 lightDecay;
    /* 0x1D4 */ Unk79CEC0* unk_1D4; // MM3D's: a list of draw commands
    /* 0x1D8 */ void* unk_1D8;      // MM3D's: given back with FUN_001b6574
} EffectShieldParticle;             // size = 0x1DC

void EffectShieldParticle_Init(void* thisx, void* initParamsx); // 0x4997C4
s32 EffectShieldParticle_Update(void* thisx);                   // 0x4C9744
void EffectShieldParticle_Destroy(void* thisx);                 // 0x4999D0

extern struct Unk1F202C* D_0066C34C;   // the texture sampler, handed to FUN_001f1e90
extern const Unk79CEC0Desc D_0066C350; // the draw list's description

void* FUN_001fd604(u32 arg0, Unk79CEC0* list, s32 arg2, s32 arg3); // 0x1FD604

#ifdef __cplusplus
}
#endif

#endif
