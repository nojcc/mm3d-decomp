// Cutscene effects. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Demo_Effect/z_demo_effect.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DEMO_EFFECT_H
#define MM3D_Z_DEMO_EFFECT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DemoEffect;

typedef void (*DemoEffectActionFunc)(struct DemoEffect*, PlayState*);

#define DEMO_EFFECT_GET_TYPE(thisx) ((thisx)->params & 0xFF)

typedef enum {
    /* 0 */ DEMO_EFFECT_TIMEWARP_TIMEBLOCK_LARGE,
    /* 1 */ DEMO_EFFECT_TIMEWARP_TIMEBLOCK_SMALL,
    /* 2 */ DEMO_EFFECT_TIMEWARP_LIGHTBLOCK_LARGE,
    /* 3 */ DEMO_EFFECT_TIMEWARP_LIGHTBLOCK_VERY_LARGE,
    /* 4 */ DEMO_EFFECT_TYPE_LIGHT_BASE,
    /* 4 */ DEMO_EFFECT_TYPE_LIGHT_DARK_YELLOW = DEMO_EFFECT_TYPE_LIGHT_BASE,
    /* 5 */ DEMO_EFFECT_TYPE_LIGHT_PINK,
    /* 6 */ DEMO_EFFECT_TYPE_LIGHT_GREEN,
    /* 7 */ DEMO_EFFECT_TYPE_LIGHT_BLUE,
    /* 8 */ DEMO_EFFECT_TYPE_LIGHT_YELLOW // Unused
} DemoEffectType;

typedef struct DemoEffect {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* unk_1F8; // the timewarp's model, where mm has its curve skeleton
    /* 0x1FC */ f32 height;    // the model's height scale (FUN_0041bbb0)
    /* 0x200 */ void* unk_200; // the light's model
    /* 0x204 */ u8 initObjectSlot;
    /* 0x205 */ char unk_205[0x7];
    /* 0x20C */ s16 timer;
    /* 0x20E */ char unk_20E[0x2];
    /* 0x210 */ DemoEffectActionFunc initActionFunc;
    /* 0x214 */ ActorFunc initDrawFunc;
    /* 0x218 */ DemoEffectActionFunc actionFunc;
    /* 0x21C */ s16 alpha; // the model's alpha (FUN_0041bbb0)
} DemoEffect;

void DemoEffect_ShrinkLight(DemoEffect* self, PlayState* play); // 0x3824BC
void FUN_0058c260(DemoEffect* self, PlayState* play);           // 0x58C260, mm's DemoEffect_WaitForObject
void DemoEffect_Destroy(Actor* thisx, PlayState* play);         // 0x41BB40
void FUN_0047471c(Actor* thisx, PlayState* play);               // 0x47471C, mm's DemoEffect_Update
void FUN_00385a30(DemoEffect* self, PlayState* play);           // 0x385A30

#ifdef __cplusplus
}
#endif

#endif
