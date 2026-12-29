// A gong. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Dora/z_obj_dora.h.
#ifndef MM3D_Z_OBJ_DORA_H
#define MM3D_Z_OBJ_DORA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjDora;

typedef void (*ObjDoraActionFunc)(struct ObjDora*, PlayState*);

typedef enum {
    /* 0x0 */ DORA_HIT_NONE,
    /* 0x1 */ DORA_HIT_LIGHT,
    /* 0x2 */ DORA_HIT_STRONG
} ObjDoraHitStrength;

typedef struct ObjDora {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderTris colliderTris;
    /* 0x218 */ ColliderTrisElement colliderTrisElements[6];
    /* 0x440 */ ObjDoraActionFunc actionFunc;
    /* 0x444 */ Vec3f gongForce;
    /* 0x450 */ Vec2s gongAngle;
    /* 0x454 */ s16 lastGongHitType;
    /* 0x456 */ Vec2s gongRotation;
    /* 0x45A */ s16 rupeeDropTimer;
    /* 0x45C */ s16 collisionCooldownTimer;
    /* 0x45E */ s16 unk3AA;       // mm's name, after its offset there
    /* 0x460 */ void* unk_460[2]; // two models func_003B9C2C makes (0x3B2DAC, 0x3B2DC0)
} ObjDora;                        // size = 0x468, by the actor's profile (0x68A470)

void ObjDora_MoveGong(ObjDora* self, PlayState* play); // 0x2B9CB4
void ObjDora_Wait(ObjDora* self, PlayState* play);     // 0x2B9DD4

#ifdef __cplusplus
}
#endif

#endif
