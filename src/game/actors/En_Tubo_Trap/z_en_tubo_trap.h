// The flying pot. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tubo_Trap/z_en_tubo_trap.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TUBO_TRAP_H
#define MM3D_Z_EN_TUBO_TRAP_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTuboTrap;

typedef void (*EnTuboTrapActionFunc)(struct EnTuboTrap*, PlayState*);

typedef struct EnTuboTrap {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnTuboTrapActionFunc actionFunc;
    /* 0x1FC */ f32 targetHeight;
    /* 0x200 */ Vec3f originPos;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ void* model;
} EnTuboTrap;

extern s8 sTransformationHeight[];                   // 0x00686B80
extern ColliderCylinderInit sEnTuboTrapCylinderInit; // 0x00686B88, mm's sCylinderInit

#define NA_SE_EV_POT_MOVE_START 0x100031A
extern InitChainEntry sEnTuboTrapInitChain[]; // 0x00686BC0, mm's sInitChain

void EnTuboTrap_Idle(EnTuboTrap* self, PlayState* play);               // 0x5702DC
void EnTuboTrap_Levitate(EnTuboTrap* self, PlayState* play);           // 0x27F564
void EnTuboTrap_FlyAtPlayer(EnTuboTrap* self, PlayState* play);        // 0x275204
void EnTuboTrap_Init(Actor* thisx, PlayState* play);                   // 0x4636F8
void EnTuboTrap_Update(Actor* thisx, PlayState* play);                 // 0x4A6770
void EnTuboTrap_SpawnEffectsOnLand(EnTuboTrap* self, PlayState* play); // 0x2BEF20
void FUN_00463788(Actor* thisx, PlayState* play);                      // 0x463788, mm's EnTuboTrap_Destroy

#ifdef __cplusplus
}
#endif

#endif
