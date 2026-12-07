// The Eeno, a snowman that throws snowballs. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Snowman/z_en_snowman.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SNOWMAN_H
#define MM3D_Z_EN_SNOWMAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSnowman;

typedef void (*EnSnowmanActionFunc)(struct EnSnowman*, PlayState*);

#define EN_SNOWMAN_GET_TYPE(thisx) ((thisx)->params)

#define EN_SNOWMAN_TYPE_LARGE 1
#define EN_SNOWMAN_TYPE_SPLIT 2

#define EN_SNOWMAN_COMBINE_STATE_ACTIVE 1
#define EN_SNOWMAN_COMBINE_STATE_NO_ABSORPTION 2

typedef struct EnSnowman {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ SkelAnime snowPileSkelAnime;
    /* 0x30C */ char unk_30C[0x4B8];
    /* 0x7C4 */ EnSnowmanActionFunc actionFunc;
    /* 0x7C8 */ char unk_7C8[0x4];
    /* 0x7CC */ u8 isHoldingSnowball;
    /* 0x7CD */ u8 combineState;
    /* 0x7CE */ char unk_7CE[0x2];
    /* 0x7D0 */ union {
        s16 timer;
        s16 snowballsToThrowBeforeIdling;
    } work;
    /* 0x7D2 */ char unk_7D2[0x2];
    /* 0x7D4 */ s16 combineTimer;
    /* 0x7D6 */ char unk_7D6[0x2];
    /* 0x7D8 */ f32 eenoScale;
    /* 0x7DC */ union {
        f32 frameToStartHoldingSnowball;
        f32 frameToThrowSnowball;
        f32 targetScaleDuringCombine;
    } fwork;
    /* 0x7E0 */ char unk_7E0[0xC];
    /* 0x7EC */ Vec3f combinePos;
    /* 0x7F8 */ Vec3f snowballPos;
    /* 0x804 */ char unk_804[0x6C];
    /* 0x870 */ ColliderCylinder collider;
} EnSnowman;

#define NA_SE_EN_YMAJIN_HOLD_SNOW 0x10005AC // MM3D's id
#define NA_SE_EN_YMAJIN_MINI_HOLD 0x10005CF // MM3D's id

extern struct AnimationHeader* gEenoLargeSnowballThrowAnim; // 0x006250F0, a handle
extern struct AnimationHeader* gEenoThrowAnim;              // 0x006250F8, a handle

void EnSnowman_ThrowSnowball(EnSnowman* self, PlayState* play);  // 0x2732DC
void EnSnowman_SetupSplitDoNothing(EnSnowman* self);             // 0x336400
void EnSnowman_ReadySnowball(EnSnowman* self, PlayState* play);  // 0x3BAE94
void EnSnowman_Melt(EnSnowman* self, PlayState* play);           // 0x55D9DC
void EnSnowman_Submerge(EnSnowman* self, PlayState* play);       // 0x55A088
void EnSnowman_DrawSnowPile(Actor* thisx, PlayState* play);      // 0x4DAB48
void EnSnowman_Combine(EnSnowman* self, PlayState* play);        // 0x335108
void EnSnowman_SetupSubmerge(EnSnowman* self, PlayState* play);  // 0x2FD350
void EnSnowman_SplitDoNothing(EnSnowman* self, PlayState* play); // 0x251184
void EnSnowman_Kill(EnSnowman* self, PlayState* play);           // 0x22A4C4

#ifdef __cplusplus
}
#endif

#endif
