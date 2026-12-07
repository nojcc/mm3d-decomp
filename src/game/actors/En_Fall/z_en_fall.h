// The Moon and its effects. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fall/z_en_fall.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FALL_H
#define MM3D_Z_EN_FALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

// MM3D's offsets.
typedef struct EnFall {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC];
    /* 0x204 */ f32 eyeGlowIntensity;
} EnFall;

void EnFall_OpenMouthMoon_Draw(Actor* thisx, PlayState* play);                                 // 0x3F9484
void EnFall_StoppedOpenMouthMoon_PerformCutsceneActions(struct EnFall* self, PlayState* play); // 0x25A0C4

#ifdef __cplusplus
}
#endif

#endif
