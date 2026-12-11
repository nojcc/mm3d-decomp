// OoT's adult Ruto (unused). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ru/z_en_ru.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RU_H
#define MM3D_Z_EN_RU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRu;

typedef void (*EnRuActionFunc)(struct EnRu*, PlayState*);

#define RU2_LIMB_MAX 21 // MM3D's count; mm's is 23

#define RU_GET_PATH_INDEX(thisx) (((thisx)->params & 0x7E00) >> 9)
#define RU_PATH_INDEX_NONE 0x3F

// MM3D's offsets.
typedef struct EnRu {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnRuActionFunc actionFunc;
    /* 0x1FC */ ZARInfo* zarInfo; // MM3D's: the object's archive (Actor_GetObjectZARInfo), for the skeleton
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x4];
    /* 0x28C */ ColliderCylinder collider;
    /* 0x2E4 */ char unk_2E4[0x4];
    /* 0x2E8 */ Path* path; // path is prepared in EnRu_Init, but unused after
    /* 0x2EC */ char unk_2EC[0x20];
    /* 0x30C */ SkelJoint jointTable[RU2_LIMB_MAX];
    /* 0x750 */ SkelJoint morphTable[RU2_LIMB_MAX];
} EnRu;

// mm's AnimationInfoS as MM3D lays out En_Ru's: the animation is an index and the mode comes second.
typedef struct EnRuAnimationInfo {
    /* 0x0 */ u16 animation;
    /* 0x2 */ u8 mode;
    /* 0x4 */ f32 playSpeed;
    /* 0x8 */ s16 startFrame;
    /* 0xA */ s16 frameCount;
    /* 0xC */ s16 morphFrames;
} EnRuAnimationInfo; // size = 0x10

#define ADULT_RUTO_ANIM_NONE -1
#define ADULT_RUTO_ANIM_IDLE 0
#define ADULT_RUTO_ANIM_MAX 8

// mm's file-level data in z_en_ru.c; not from C yet.
extern EnRuAnimationInfo sEnRuAnimationInfo[ADULT_RUTO_ANIM_MAX]; // 0x00687798
extern ColliderCylinderInit sEnRuCylinderInit;                    // 0x00687754
extern CollisionCheckInfoInit2 sEnRuColChkInfoInit;               // 0x0068778C
extern DamageTable sEnRuDamageTable;                              // 0x0079BAE0

void EnRu_Init(Actor* thisx, PlayState* play);    // 0x2E9670
void EnRu_DoNothing(EnRu* self, PlayState* play); // 0x52A880

#ifdef __cplusplus
}
#endif

#endif
