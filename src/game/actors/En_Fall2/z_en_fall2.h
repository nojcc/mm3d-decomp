// The moon's tear light pillar. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fall2/z_en_fall2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FALL2_H
#define MM3D_Z_EN_FALL2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFall2;

typedef void (*EnFall2ActionFunc)(struct EnFall2*, PlayState*);

typedef struct EnFall2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Model* model;
    /* 0x1FC */ f32 alphaLevel;
    /* 0x200 */ s16 cueId;
    /* 0x202 */ u16 cueType;
    /* 0x204 */ EnFall2ActionFunc actionFunc;
} EnFall2;

#define NA_SE_EV_MOON_LIGHT_PILLAR 0x1000344 // SFX_FLAG folded in, as mm's NA_SE_EV_MOON_LIGHT_PILLAR - SFX_FLAG

void EnFall2_HandleCutscene(EnFall2* self, PlayState* play); // 0x522C18
void EnFall2_Draw(Actor* thisx, PlayState* play);            // 0x3F9528
// MM3D's: a second form of Cutscene_ActorTranslateAndYaw (0x296A54), not byte-identical to it.
void FUN_003f1b20(Actor* actor, PlayState* play, s32 cueChannel); // 0x3F1B20

#ifdef __cplusplus
}
#endif

#endif
