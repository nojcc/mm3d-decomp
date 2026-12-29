// Goht's boulders and stalactites. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hakurock/z_en_hakurock.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HAKUROCK_H
#define MM3D_Z_EN_HAKUROCK_H

#include "global.h"
#include "game/actors/Boss_Hakugin/z_boss_hakugin.h"

#ifdef __cplusplus
extern "C" {
#endif

#define EN_HAKUROCK_GET_TYPE(thisx) ((thisx)->params)

typedef enum EnHakurockType {
    /* 0x0 */ EN_HAKUROCK_TYPE_NONE,
    /* 0x1 */ EN_HAKUROCK_TYPE_BOULDER,
    /* 0x2 */ EN_HAKUROCK_TYPE_FALLING_STALACTITE,
    /* 0x3 */ EN_HAKUROCK_TYPE_STUCK_STALACTITE,
    /* 0x4 */ EN_HAKUROCK_TYPE_LARGE_STALACTITE
} EnHakurockType;

typedef enum EnHakurockEffectType {
    /* 0x0 */ EN_HAKUROCK_EFFECT_TYPE_BOULDER_DESTROYED,
    /* 0x1 */ EN_HAKUROCK_EFFECT_TYPE_FALLING_STALACTITE_DESTROYED,
    /* 0x2 */ EN_HAKUROCK_EFFECT_TYPE_STALACTITE_STUCK,
    /* 0x3 */ EN_HAKUROCK_EFFECT_TYPE_STALACTITE_DESTROYED
} EnHakurockEffectType;

struct EnHakurock;

typedef void (*EnHakurockActionFunc)(struct EnHakurock*, PlayState*);

typedef struct EnHakurock {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnHakurockActionFunc actionFunc;
    /* 0x1FC */ s32 timer;
    /* 0x200 */ ColliderCylinder collider;
    /* 0x258 */ s16 unk_258;  // MM3D's: a hit takes 1, and at 0 the stalactite breaks
    /* 0x25A */ s16 unk_25A;  // MM3D's: frames before it can be hit again; whether it is signed isn't shown
    /* 0x25C */ void* model;  // MM3D's
    /* 0x260 */ void* model2; // MM3D's: a second one, of model index 1
} EnHakurock;

// mm's EnHakurock_SpawnEffect takes (this, type); MM3D's also takes play.
void EnHakurock_SpawnEffect(EnHakurock* self, s32 type, PlayState* play);    // 0x4ACA24
void EnHakurock_SetupWaitForSignal(EnHakurock* self);                        // 0x30C24C
void EnHakurock_WaitForSignal(EnHakurock* self, PlayState* play);            // 0x56F93C
void EnHakurock_Boulder_Move(EnHakurock* self, PlayState* play);             // 0x305404
void EnHakurock_Stalactite_StuckInGround(EnHakurock* self, PlayState* play); // 0x37D2B0
void EnHakurock_Stalactite_Fall(EnHakurock* self, PlayState* play);          // 0x37D1B4
// mm's EnHakurock_AddRockEffect takes (parent, pos, type); MM3D's takes three more.
void EnHakurock_AddRockEffect(BossHakugin* parent, Vec3f* pos, s32 type, s32 arg3, f32 arg4, s32 arg5); // 0x4FEAD0

#ifdef __cplusplus
}
#endif

#endif
