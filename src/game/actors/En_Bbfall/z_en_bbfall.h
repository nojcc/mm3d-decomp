// The red Bubble, which rises out of lava. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bbfall/z_en_bbfall.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BBFALL_H
#define MM3D_Z_EN_BBFALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBbfall;

typedef void (*EnBbfallActionFunc)(struct EnBbfall*, PlayState*);

typedef struct EnBbfall {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[7];
    /* 0x3F0 */ SkelJoint morphTable[7];
    /* 0x55C */ EnBbfallActionFunc actionFunc;
    /* 0x560 */ u8 flameOpacity;
    /* 0x561 */ u8 isBgCheckCollisionEnabled;
    /* 0x562 */ s8 bodyPartDrawStatus;
    /* 0x563 */ u8 drawDmgEffType;
    /* 0x564 */ s16 timer;
    /* 0x566 */ char unk_566[0x2];
    /* 0x568 */ f32 flameScaleY;
    /* 0x56C */ f32 flameScaleX;
    /* 0x570 */ f32 drawDmgEffAlpha;
    /* 0x574 */ char unk_574[0x8];
    /* 0x57C */ Vec3f flamePos[6];
    /* 0x5C4 */ Vec3f bodyPartsPos[5];
    /* 0x600 */ Vec3f bodyPartsVelocity[5];
    /* 0x63C */ char unk_63C[0x68];
    /* 0x6A4 */ ColliderJntSph collider;
    /* 0x6C4 */ ColliderJntSphElement colliderElements[3];
    /* 0x7B4 */ struct ModelPair* pair; // MM3D's
    /* 0x7B8 */ void* unk_7B8;          // MM3D's: a model of FUN_001f1398's manager
    /* 0x7BC */ void* models[4];        // MM3D's
} EnBbfall;

#define NA_SE_EN_BUBLEFALL_APPEAR 0x1000685
#define NA_SE_EN_BUBLEFALL_FIRE 0x1000537 // SFX_FLAG folded in, as mm's call subtracts it

// mm's body part draw status
#define BBFALL_BODY_PART_DRAW_STATUS_DEAD 1

#define BUBBLE_ANIM_ATTACK 1 // mm's gBubbleAttackAnim, an index

extern CollisionCheckInfoInit sEnBbfallColChkInfoInit; // 0x00670DF8

void EnBbfall_Emerge(EnBbfall* self, PlayState* play);        // 0x270134
void EnBbfall_Fly(EnBbfall* self, PlayState* play);           // 0x55F5EC
void EnBbfall_SetupWaitForPlayer(EnBbfall* self);             // 0x30BA08
void EnBbfall_WaitForPlayer(EnBbfall* self, PlayState* play); // 0x56D2EC
void EnBbfall_Down(EnBbfall* self, PlayState* play);          // 0x24C6B4
void EnBbfall_Damage(EnBbfall* self, PlayState* play);        // 0x278B8C
void EnBbfall_Dead(EnBbfall* self, PlayState* play);          // 0x554D30
void EnBbfall_Frozen(EnBbfall* self, PlayState* play);        // 0x56544C

#ifdef __cplusplus
}
#endif

#endif
