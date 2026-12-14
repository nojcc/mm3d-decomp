// The carpenter's apprentice stuck in the tree on the Clock Town outskirts. From zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, src/overlays/actors/ovl_En_Ani/z_en_ani.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ANI_H
#define MM3D_Z_EN_ANI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnAni;

#define ANI_LIMB_MAX 15

typedef void (*EnAniActionFunc)(struct EnAni*, PlayState*);
typedef void (*EnAniBlinkFunc)(struct EnAni*);

typedef struct EnAni {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider1;
    /* 0x250 */ ColliderCylinder collider2;
    /* 0x2A8 */ ZARInfo* zarInfo; // MM3D's: the object's archive (Actor_GetObjectZARInfo), for the skeleton
    /* 0x2AC */ SkelAnime skelAnime;
    /* 0x334 */ char unk_334[0x4];
    /* 0x338 */ SkelJoint jointTable[ANI_LIMB_MAX];
    /* 0x644 */ SkelJoint morphTable[ANI_LIMB_MAX];
    /* 0x950 */ char faceAnims[0x1F0]; // MM3D's: set up by SkelAnime_SetFaceAnimations from skelAnime
    /* 0xB40 */ Vec3s headRot;
    /* 0xB46 */ Vec3s torsoRot; // unused
    /* 0xB4C */ u16 stateFlags;
    /* 0xB4E */ s16 unk2EE; // assigned to zero in init, never used after
    /* 0xB50 */ s16 treeReachTimer;
    /* 0xB52 */ char unk_B52[0x2];
    /* 0xB54 */ EnAniBlinkFunc blinkFunc;
    /* 0xB58 */ s16 eyeState;
    /* 0xB5A */ s16 blinkTimer;
    /* 0xB5C */ EnAniActionFunc actionFunc;
} EnAni;

#define ANI_STATE_STANDING (0)
#define ANI_STATE_UNK (1 << 0)
#define ANI_STATE_WRITHING (1 << 1)
#define ANI_STATE_CLIMBING (1 << 2)
#define ANI_STATE_FALLING (1 << 3)

typedef enum AniType {
    /* 1 */ ANI_TYPE_TREE_HANGING = 1
} AniType;

#define ANI_GET_TYPE(thisx) ((thisx)->params & 0xFF)

// MM3D's animations are indices.
#define ANI_ANIM_FALL_OVER_HOLDING_FOOT ((struct AnimationHeader*)2)        // mm's gAniFallOverHoldingFootAnim
#define ANI_ANIM_LANDING_THEN_STANDING_UP ((struct AnimationHeader*)8)      // mm's gAniLandingThenStandingUpAnim
#define ANI_ANIM_HOLDING_FOOT_WRITHING_IN_PAIN ((struct AnimationHeader*)3) // mm's gAniHoldingFootWrithingInPainAnim
#define ANI_ANIM_TREE_HANG_LOSING_BALANCE ((struct AnimationHeader*)1)      // mm's gAniTreeHangLosingBalanceAnim
#define ANI_ANIM_TREE_HANGING ((struct AnimationHeader*)5)                  // mm's gAniTreeHangingAnim
#define ANI_ANIM_TREE_HANGING_REACH ((struct AnimationHeader*)6)            // mm's gAniTreeHangingReachAnim
#define ANI_ANIM_STANDING_NORMAL ((struct AnimationHeader*)11)              // mm's gAniStandingNormalAnim

#define NA_SE_IT_HAMMER_HIT 0x10001F1

#define EVENTINF_14 0x14
#define SET_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] |= (1 << ((flag) & 0xF)))
#define CLEAR_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] &= (u8) ~(1 << ((flag) & 0xF)))

extern InitChainEntry sEnAniInitChain[];        // 0x0066FE04, mm's sInitChain
extern ColliderCylinderInit sEnAniCylinderInit; // 0x0066FE0C, mm's sCylinderInit

void EnAni_LandOnFoot(EnAni* self, PlayState* play);   // 0x415C34
void EnAni_FallToGround(EnAni* self, PlayState* play); // 0x38340C
void EnAni_IdleInPain(EnAni* self, PlayState* play);   // 0x3BF578
void EnAni_WaitForEyeOpen(EnAni* self);                // 0x2BF768
void EnAni_WaitForEyeClose(EnAni* self);               // 0x410238
void EnAni_DefaultBlink(EnAni* self);                  // 0x3335A0
void EnAni_HangInTree(EnAni* self, PlayState* play);   // 0x2851CC
void EnAni_LoseBalance(EnAni* self, PlayState* play);  // 0x46E3F8
void EnAni_IdleStanding(EnAni* self, PlayState* play); // 0x57C1B0
void EnAni_Update(Actor* thisx, PlayState* play);      // 0x38F394

#ifdef __cplusplus
}
#endif

#endif
