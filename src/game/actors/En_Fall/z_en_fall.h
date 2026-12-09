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
    /* 0x1F8 */ s16 dayStartTime;
    /* 0x1FA */ s16 currentDay;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ f32 scale;
    /* 0x204 */ f32 eyeGlowIntensity;
    /* 0x208 */ char unk_208[0x8];
    /* 0x210 */ void (*actionFunc)(struct EnFall*, PlayState*);
} EnFall;

#define CLEAR_TAG_PARAMS(type) (type)
#define CLEAR_TAG_LARGE_EXPLOSION 1

void EnFall_OpenMouthMoon_Draw(Actor* thisx, PlayState* play);                                 // 0x3F9484
void EnFall_StoppedOpenMouthMoon_PerformCutsceneActions(struct EnFall* self, PlayState* play); // 0x25A0C4
void EnFall_MoonsTear_Draw(Actor* thisx, PlayState* play);                                     // 0x4800E8
void FUN_00416d08(struct EnFall* self, PlayState* play);          // mm's EnFall_MoonsTear_DoNothing; a bare bx lr
void EnFall_MoonsTear_Fall(struct EnFall* self, PlayState* play); // 0x416D0C
void EnFall_Moon_Draw(Actor* thisx, PlayState* play);             // 0x3CE4AC
void EnFall_Moon_AdjustScaleAndPosition(struct EnFall* self, PlayState* play); // 0x316DDC
void EnFall_Moon_PerformDefaultActions(struct EnFall* self, PlayState* play);  // 0x57A148

#ifdef __cplusplus
}
#endif

#endif
