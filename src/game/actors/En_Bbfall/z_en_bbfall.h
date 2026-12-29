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
    /* 0x562 */ char unk_562[0x2];
    /* 0x564 */ s16 timer;
    /* 0x566 */ char unk_566[0x2];
    /* 0x568 */ f32 flameScaleY;
    /* 0x56C */ f32 flameScaleX;
    /* 0x570 */ char unk_570[0xC];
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
#define NA_SE_EN_BUBLE_DOWN 0x1000535

#define BUBBLE_BODYPART_MAX 5

#define BUBBLE_ANIM_FLYING ((struct AnimationHeader*)0) // mm's gBubbleFlyingAnim, an index
#define BUBBLE_ANIM_ATTACK ((struct AnimationHeader*)1) // mm's gBubbleAttackAnim, an index
#define BUBBLE_ANIM_DAMAGE ((struct AnimationHeader*)2) // an index

// MM3D's conversion of a step per frame at 20 frames a second to one at 30, rounded away from zero.
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern CollisionCheckInfoInit sEnBbfallColChkInfoInit; // 0x00670DF8

void EnBbfall_Emerge(EnBbfall* self, PlayState* play);        // 0x270134
void EnBbfall_Fly(EnBbfall* self, PlayState* play);           // 0x55F5EC
void EnBbfall_SetupWaitForPlayer(EnBbfall* self);             // 0x30BA08
void EnBbfall_WaitForPlayer(EnBbfall* self, PlayState* play); // 0x56D2EC
void EnBbfall_Down(EnBbfall* self, PlayState* play);          // 0x24C6B4
void EnBbfall_Damage(EnBbfall* self, PlayState* play);        // 0x278B8C
void EnBbfall_Dead(EnBbfall* self, PlayState* play);          // 0x554D30

#ifdef __cplusplus
}
#endif

#endif
