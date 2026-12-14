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

typedef struct DemoEffect {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC];
    /* 0x204 */ u8 initObjectSlot;
    /* 0x205 */ char unk_205[0x7];
    /* 0x20C */ s16 timer;
    /* 0x20E */ char unk_20E[0x2];
    /* 0x210 */ DemoEffectActionFunc initActionFunc;
    /* 0x214 */ ActorFunc initDrawFunc;
    /* 0x218 */ DemoEffectActionFunc actionFunc;
} DemoEffect;

void DemoEffect_ShrinkLight(DemoEffect* self, PlayState* play); // 0x3824BC
void FUN_0058c260(DemoEffect* self, PlayState* play);           // 0x58C260, mm's DemoEffect_WaitForObject

#ifdef __cplusplus
}
#endif

#endif
