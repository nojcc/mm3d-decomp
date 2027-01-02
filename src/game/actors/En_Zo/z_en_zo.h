// A Zora (unused in mm). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Zo/z_en_zo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZO_H
#define MM3D_Z_EN_ZO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnZo;

typedef void (*EnZoActionFunc)(struct EnZo*, PlayState*);

// mm's ZoraLimb as far as it is used, with MM3D's numbers (FUN_005361dc).
#define ZORA_LIMB_TORSO 8
#define ZORA_LIMB_HEAD 9
#define ZORA_LIMB_LEFT_UPPER_ARM 13
#define ZORA_LIMB_RIGHT_UPPER_ARM 17
#define ZORA_LIMB_MAX 21 // MM3D's count; mm's is 20

#define ENZO_GET_PATH_INDEX(thisx) (((thisx)->params & 0x7E00) >> 9)
#define ENZO_PATH_INDEX_NONE 0x3F

// MM3D's offsets.
typedef struct EnZo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnZoActionFunc actionFunc;
    /* 0x1FC */ ZARInfo* zarInfo; // MM3D's: the object's archive (Actor_GetObjectZARInfo), for the skeleton
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ ColliderCylinder collider;
    /* 0x2E4 */ char unk_2E4[0x4];
    /* 0x2E8 */ Path* path;
    /* 0x2EC */ s16 waypoint;
    /* 0x2EE */ char unk_2EE[0x1E];
    /* 0x30C */ SkelJoint jointTable[ZORA_LIMB_MAX];
    /* 0x750 */ SkelJoint morphTable[ZORA_LIMB_MAX];
    /* 0xB94 */ char unk_B94[0x6];
    /* 0xB9A */ Vec3s headRot;
    /* 0xBA0 */ Vec3s upperBodyRot;
    /* 0xBA6 */ char unk_BA6[0x12];
    /* 0xBB8 */ s16 fidgetTableY[ZORA_LIMB_MAX];
    /* 0xBE2 */ s16 fidgetTableZ[ZORA_LIMB_MAX];
    /* 0xC0C */ char unk_C0C[0xC0];
} EnZo; // size = 0xCCC

// mm's AnimationInfoS as MM3D lays out En_Zo's: the animation is an index and the mode comes second.
typedef struct EnZoAnimationInfo {
    /* 0x0 */ u16 animation;
    /* 0x2 */ u8 mode;
    /* 0x4 */ f32 playSpeed;
    /* 0x8 */ s16 startFrame;
    /* 0xA */ s16 frameCount;
    /* 0xC */ s16 morphFrames;
} EnZoAnimationInfo; // size = 0x10

typedef enum EnZoAnimation {
    /* -1 */ ENZO_ANIM_NONE = -1,
    /*  0 */ ENZO_ANIM_IDLE,
    /*  1 */ ENZO_ANIM_MORPH,
    /*  2 */ ENZO_ANIM_SURFACING,
    /*  3 */ ENZO_ANIM_HANDS_ON_HIP_TAPPING_FOOT,
    /*  4 */ ENZO_ANIM_ARMS_OPEN,
    /*  5 */ ENZO_ANIM_THROW_RUPEE,
    /*  6 */ ENZO_ANIM_WALK,
    /*  7 */ ENZO_ANIM_MAX
} EnZoAnimation;

// mm's file-level data in z_en_zo.c; not from C yet.
extern EnZoAnimationInfo sEnZoAnimationInfo[ENZO_ANIM_MAX]; // 0x00687798
extern ColliderCylinderInit sEnZoCylinderInit;              // 0x00687754
extern CollisionCheckInfoInit2 sEnZoColChkInfoInit;         // 0x0068778C
extern DamageTable sEnZoDamageTable;                        // 0x0079BAE0

void EnZo_Init(Actor* thisx, PlayState* play);    // 0x2E9670
void EnZo_Walk(EnZo* self, PlayState* play);      // 0x52A880
void FUN_002e980c(Actor* thisx, PlayState* play); // 0x2E980C, mm's EnZo_Destroy
// 0x5361DC, mm's EnZo_OverrideLimbDraw
s32 FUN_005361dc(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx);

#ifdef __cplusplus
}
#endif

#endif
