// Honey & Darling. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fu/z_en_fu.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FU_H
#define MM3D_Z_EN_FU_H

#include "global.h"
#include "game/actors/Bg_Fu_Mizu/z_bg_fu_mizu.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFu;

typedef void (*EnFuActionFunc)(struct EnFu*, PlayState*);

typedef struct EnFuUnkStruct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ Vec3f unk_08;
    /* 0x14 */ Vec3f unk_14;
    /* 0x20 */ Vec3f unk_20;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ char unk_2E[0x8];
    /* 0x36 */ u8 unk_36;
    /* 0x37 */ u8 unk_37;
} EnFuUnkStruct; // size = 0x38

// MM3D's animations are indices into the object's archive; mm's names where the table entry is mm's.
#define gHoneyAndDarlingCupCheeksLoopAnim ((struct AnimationHeader*)0)
#define gHoneyAndDarlingHugLoopAnim ((struct AnimationHeader*)1)
#define gHoneyAndDarlingGameDanceLoopAnim ((struct AnimationHeader*)2)
#define gHoneyAndDarlingHoldHandsLoopAnim ((struct AnimationHeader*)3)
#define gHoneyAndDarlingIdleAnim ((struct AnimationHeader*)4)
#define gHoneyAndDarlingSurpiseAnim ((struct AnimationHeader*)5)
#define HONEY_DARLING_OBJ_ANIM_6 ((struct AnimationHeader*)6)
#define HONEY_DARLING_OBJ_ANIM_7 ((struct AnimationHeader*)7)

// mm's sAnimationInfo indices, and MM3D's four more entries.
typedef enum HoneyAndDarlingAnimation {
    /*  0 */ HONEY_DARLING_ANIM_IDLE,
    /*  1 */ HONEY_DARLING_ANIM_CUP_CHEEKS,
    /*  2 */ HONEY_DARLING_ANIM_HUG,
    /*  3 */ HONEY_DARLING_ANIM_GAME_DANCE,
    /*  4 */ HONEY_DARLING_ANIM_HOLD_HANDS_MORPH,
    /*  5 */ HONEY_DARLING_ANIM_HOLD_HANDS,
    /*  6 */ HONEY_DARLING_ANIM_SURPRISE,
    /*  7 */ HONEY_DARLING_ANIM_7,
    /*  8 */ HONEY_DARLING_ANIM_8,
    /*  9 */ HONEY_DARLING_ANIM_9,
    /* 10 */ HONEY_DARLING_ANIM_10,
    /* 11 */ HONEY_DARLING_ANIM_MAX
} HoneyAndDarlingAnimation;

// MM3D's skeleton has 27 limbs; the heads are limbs 17 and 25 (mm's 9 and 20).
#define HONEY_AND_DARLING_LIMB_MAX 27
#define HONEY_AND_DARLING_LIMB_MAN_HEAD 17
#define HONEY_AND_DARLING_LIMB_WOMAN_HEAD 25
// MM3D's skeleton's limbs that turn with half the heads' pitch (EnFu_OverrideLimbDraw).
#define HONEY_AND_DARLING_LIMB_10 10
#define HONEY_AND_DARLING_LIMB_18 18

#define ENFU_GET_PATH_INDEX(thisx) (((thisx)->params >> 8) & 0xFF)

// MM3D's skeleton and the byte each animation change sets, addressed together from the skeleton (as EnJs's).
typedef struct EnFuSkeleton {
    /* 0x00 */ SkelAnime skelAnime;
    /* 0x88 */ char unk_88[0x1];
    /* 0x89 */ u8 unk_89; // whether the animation table's first entry is animation 2 (MM3D only)
} EnFuSkeleton;

typedef struct EnFu {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ ColliderCylinder collider;
    /* 0x0250 */ EnFuSkeleton skeleton;
    /* 0x02DC */ void* models[10]; // MM3D's: one model of object 135 for each of the ten unk_2D8 effects
    /* 0x0304 */ EnFuActionFunc actionFunc;
    /* 0x0308 */ SkelJoint jointTable[HONEY_AND_DARLING_LIMB_MAX];
    /* 0x0884 */ SkelJoint morphTable[HONEY_AND_DARLING_LIMB_MAX];
    /* 0x0E00 */ BgFuMizu* unk_2D4; // mm's names, after their offsets there; likewise below
    /* 0x0E04 */ EnFuUnkStruct unk_2D8[10];
    /* 0x1034 */ Vec3f unk_508;
    /* 0x1040 */ Vec3f unk_514;
    /* 0x104C */ s32 unk_520;
    /* 0x1050 */ s16 unk_524[3];
    /* 0x1056 */ s16 unk_52A[3];
    /* 0x105C */ Vec3s* pathPoints;
    /* 0x1060 */ s16 unk_53C;
    /* 0x1062 */ s16 unk_53E;
    /* 0x1064 */ s16 unk_540;
    /* 0x1066 */ s16 unk_542;
    /* 0x1068 */ s16 unk_544;
    /* 0x106A */ s16 unk_546;
    /* 0x106C */ s16 unk_548;
    /* 0x106E */ s16 unk_54A;
    /* 0x1070 */ s16 unk_54C;
    /* 0x1072 */ s16 unk_54E;
    /* 0x1074 */ s16 unk_550;
    /* 0x1076 */ u16 unk_552;
} EnFu;

// The spinning platform the Honey & Darling game runs on (mm's ovl_Bg_Fu_Kaiten), as far as EnFu reads it.
typedef struct BgFuKaiten {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ f32 elevation;
    /* 0x214 */ f32 bounceHeight;
    /* 0x218 */ s16 rotationSpeed;
    /* 0x21A */ s16 bounceSpeed;
    /* 0x21C */ s16 bounce;
} BgFuKaiten;

#define CAM_SET_HONEY_AND_DARLING_2 75

void EnFu_Init(Actor* thisx, PlayState* play);                                      // 0x2DD718
void EnFu_Destroy(Actor* thisx, PlayState* play);                                   // 0x2DDA2C
void func_809622FC(EnFu* self);                                                     // 0x320B60
void func_80962340(EnFu* self, PlayState* play);                                    // 0x24330C
void func_809628BC(EnFu* self);                                                     // 0x3CE864
void FUN_002b5054(EnFu* self, PlayState* play);                                     // 0x2B5054
void func_809628D0(EnFu* self, PlayState* play);                                    // 0x2B50B4
s32 EnFu_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x2DDA8C
void EnFu_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx);    // 0x2DDBF8
void func_8096326C(EnFu* self, PlayState* play);                                    // 0x399154
void func_80963350(EnFu* self, PlayState* play);                                    // 0x2DDCE0
void func_809616E0(EnFu* self, PlayState* play);                                    // 0x45843C
void func_80962F4C(EnFu* self, PlayState* play);                                    // 0x242F64
void func_80962BCC(EnFu* self, PlayState* play);                                    // 0x425D84
void func_80962D60(EnFu* self, PlayState* play);                                    // 0x49CBB0
void func_80963630(EnFu* self, PlayState* play);                                    // 0x3CE664

#ifdef __cplusplus
}
#endif

#endif
