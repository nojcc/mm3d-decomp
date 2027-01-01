// The Bombers' hideout guard. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bombers2/z_en_bombers2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOMBERS2_H
#define MM3D_Z_EN_BOMBERS2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBombers2;

typedef void (*EnBombers2ActionFunc)(struct EnBombers2*, PlayState*);

typedef struct EnBombers2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[OBJECT_CS_LIMB_MAX];
    /* 0x5F8 */ SkelJoint morphTable[OBJECT_CS_LIMB_MAX];
    /* 0x96C */ ZARInfo* zarInfo;         // MM3D's: the object's archive, for the skeleton
    /* 0x970 */ FaceAnimations faceAnims; // MM3D's: set up by SkelAnime_SetFaceAnimations from skelAnime
    /* 0xB60 */ EnBombers2ActionFunc actionFunc;
    /* 0xB64 */ s16 headRotZ; // mm's names, from here to unk_296
    /* 0xB66 */ s16 headRotX;
    /* 0xB68 */ char unk_B68[0xA];
    /* 0xB72 */ s16 unk_296;
    /* 0xB74 */ char unk_B74[0x4];
    /* 0xB78 */ Vec3f walkTarget;
    /* 0xB84 */ s32 animPhase;
    /* 0xB88 */ u8 hasMovedAside;
    /* 0xB8A */ s16 animIndex;
    /* 0xB8C */ s16 csId;
    /* 0xB8E */ s16 unk_2B2;
    /* 0xB90 */ s16 unk_2B4;
    /* 0xB92 */ s16 bodyRotTargetAngle;
    /* 0xB94 */ f32 lastAnimFrame;
    /* 0xB98 */ s16 eyeIndex;
    /* 0xB9A */ s16 blinkTimer;
    /* 0xB9C */ s16 action;
    /* 0xB9E */ s16 textIdIndex;
    /* 0xBA0 */ s16 correctDigitSlots[5];
    /* 0xBAA */ s16 talkState;
    /* 0xBAC */ ColliderCylinder collider;
} EnBombers2;

// mm's EnBombers2Action (z_en_bombers2.c).
typedef enum EnBombers2Action {
    /*  0 */ ENBOMBERS2_ACTION_WAITING,
    /*  1 */ ENBOMBERS2_ACTION_TALKING,
    /*  2 */ ENBOMBERS2_ACTION_WALKING
} EnBombers2Action;

// mm's EnBombers2Animation (z_en_bombers2.c).
typedef enum EnBombers2Animation {
    /* -1 */ ENBOMBERS2_ANIM_NONE = -1,
    /*  0 */ ENBOMBERS2_ANIM_IDLE,
    /*  1 */ ENBOMBERS2_ANIM_TALK_HANDS_ON_HIPS,
    /*  2 */ ENBOMBERS2_ANIM_WALK,
    /*  3 */ ENBOMBERS2_ANIM_SURPRISE,
    /*  4 */ ENBOMBERS2_ANIM_TAUNT,
    /*  5 */ ENBOMBERS2_ANIM_ARM_SWIPE,
    /*  6 */ ENBOMBERS2_ANIM_SALUTE,
    /*  7 */ ENBOMBERS2_ANIM_MAX
} EnBombers2Animation;

#define WEEKEVENTREG_ENTERED_BOMBERS_CODE PACK_WEEKEVENTREG_FLAG(73, 0x80)
#define WEEKEVENTREG_TALKED_TO_BOMBERS_GUARD PACK_WEEKEVENTREG_FLAG(86, 0x02)

extern u8 sEnBombers2Anims[];                        // 0x006241A4, mm's sAnimations, indices
extern u8 sEnBombers2AnimModes[];                    // 0x00671864, mm's sAnimationModes
extern u16 sEnBombers2TextIds[];                     // 0x0067186C, mm's sTextIds
extern ColliderCylinderInit sEnBombers2CylinderInit; // 0x0067187C, mm's sCylinderInit

void EnBombers2_ChangeAnim(EnBombers2* self, s32 animIndex, f32 playSpeed); // 0x2F7114
void EnBombers2_SetupAwaitTalk(EnBombers2* self);                           // 0x30BF40
void EnBombers2_Talking(EnBombers2* self, PlayState* play);                 // 0x568F44
void EnBombers2_AwaitTalk(EnBombers2* self, PlayState* play);               // 0x56F0A0
void EnBombers2_Init(Actor* thisx, PlayState* play);                        // 0x423434

s32 FUN_00423660(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x423660
void FUN_00479b90(Actor* thisx, PlayState* play);                     // 0x479B90

#ifdef __cplusplus
}
#endif

#endif
