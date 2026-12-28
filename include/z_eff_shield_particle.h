// Shield particles, the sparks where a blow lands (z_eff_shield_particle.cpp). From zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, include/z64eff_shield_particle.h, as far as it is used; MM3D's layout.
#ifndef MM3D_Z_EFF_SHIELD_PARTICLE_H
#define MM3D_Z_EFF_SHIELD_PARTICLE_H

#include "global.h"
#include "unk_79cec0.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EffectShieldParticle {
    /* 0x000 */ char unk_000[0x1CC];
    /* 0x1CC */ LightNode* lightNode;
    /* 0x1D0 */ s32 lightDecay;
    /* 0x1D4 */ Unk79CEC0* unk_1D4; // MM3D's: a list of draw commands
    /* 0x1D8 */ void* unk_1D8;      // MM3D's: given back with FUN_001b6574
} EffectShieldParticle;             // size = 0x1DC

void EffectShieldParticle_Destroy(void* thisx); // 0x4999D0

#ifdef __cplusplus
}
#endif

#endif
