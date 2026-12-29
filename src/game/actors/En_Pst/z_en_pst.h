// A postbox. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Pst/z_en_pst.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PST_H
#define MM3D_Z_EN_PST_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPst;

typedef void (*EnPstActionFunc)(struct EnPst*, PlayState*);

typedef struct EnPst {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[2];
    /* 0x2EC */ SkelJoint morphTable[2];
    /* 0x354 */ EnPstActionFunc actionFunc;
    /* 0x358 */ ColliderCylinder collider;
    /* 0x3B0 */ u8 scheduleResult;
    /* 0x3B1 */ char unk_3B1[0x3];
    /* 0x3B4 */ MsgScript* msgScript;
    /* 0x3B8 */ s32 msgScriptPos;
    /* 0x3BC */ u16 stateFlags;
    /* 0x3BE */ char unk_3BE[0x4];
    /* 0x3C2 */ s16 behaviour;
    /* 0x3C4 */ MsgScriptCallback msgScriptCallback;
    /* 0x3C8 */ char unk_3C8[0x4];
    /* 0x3CC */ s32 exchangeItemAction;
    /* 0x3D0 */ s32 isLetterToKafeiDeposited;
    /* 0x3D4 */ char unk_3D4[0x69C];
    /* 0xA70 */ f32 unk_A70; // EnPst_OverrideLimbDraw: toggles between 0 and 1 while the postbox talks
    /* 0xA74 */ f32 unk_A74; // moves by unk_A70's sign, held in [0, 80]
    /* 0xA78 */ char unk_A78[0x28];
    /* 0xAA0 */ s32 unk_AA0; // the last frame's Message_GetState
} EnPst;

typedef enum {
    /* 0 */ POSTBOX_SCH_NONE,
    /* 1 */ POSTBOX_SCH_AVAILABLE,
    /* 2 */ POSTBOX_SCH_CHECKED_BY_POSTMAN
} PostboxScheduleResult;

typedef enum PostboxParam {
    /* 0 */ POSTBOX_SOUTH_UPPER_CLOCKTOWN,
    /* 1 */ POSTBOX_NORTH_CLOCKTOWN,
    /* 2 */ POSTBOX_EAST_UPPER_CLOCKTOWN,
    /* 3 */ POSTBOX_EAST_LOWER_CLOCKTOWN,
    /* 4 */ POSTBOX_SOUTH_LOWER_CLOCKTOWN
} PostboxParam;

typedef enum {
    /* 0 */ POSTBOX_BEHAVIOUR_WAIT_FOR_ITEM,
    /* 1 */ POSTBOX_BEHAVIOUR_TAKE_ITEM
} PostboxBehaviour;

#define WEEKEVENTREG_DEPOSITED_LETTER_TO_KAFEI_SOUTH_UPPER_CLOCKTOWN PACK_WEEKEVENTREG_FLAG(27, 0x02)
#define WEEKEVENTREG_DEPOSITED_LETTER_TO_KAFEI_NORTH_CLOCKTOWN PACK_WEEKEVENTREG_FLAG(27, 0x04)
#define WEEKEVENTREG_DEPOSITED_LETTER_TO_KAFEI_EAST_UPPER_CLOCKTOWN PACK_WEEKEVENTREG_FLAG(27, 0x08)
#define WEEKEVENTREG_DEPOSITED_LETTER_TO_KAFEI_EAST_LOWER_CLOCKTOWN PACK_WEEKEVENTREG_FLAG(27, 0x10)
#define WEEKEVENTREG_DEPOSITED_LETTER_TO_KAFEI_SOUTH_LOWER_CLOCKTOWN PACK_WEEKEVENTREG_FLAG(27, 0x20)
#define WEEKEVENTREG_POSTMAN_CHECKED_SOUTH_UPPER_CLOCKTOWN PACK_WEEKEVENTREG_FLAG(27, 0x40)
#define WEEKEVENTREG_POSTMAN_CHECKED_NORTH_CLOCKTOWN PACK_WEEKEVENTREG_FLAG(27, 0x80)
#define WEEKEVENTREG_POSTMAN_CHECKED_EAST_UPPER_CLOCKTOWN PACK_WEEKEVENTREG_FLAG(28, 0x01)
#define WEEKEVENTREG_POSTMAN_CHECKED_EAST_LOWER_CLOCKTOWN PACK_WEEKEVENTREG_FLAG(28, 0x02)
#define WEEKEVENTREG_POSTMAN_CHECKED_SOUTH_LOWER_CLOCKTOWN PACK_WEEKEVENTREG_FLAG(28, 0x04)
#define WEEKEVENTREG_LETTER_TO_KAFEI_SENT_IN_TIME PACK_WEEKEVENTREG_FLAG(91, 0x04)
#define WEEKEVENTREG_LETTER_TO_KAFEI_SENT_LATE PACK_WEEKEVENTREG_FLAG(91, 0x08)

extern ScheduleScript* sEnPstScheduleScripts[]; // 0x00681BE4, mm's sScheduleScripts
extern MsgScript D_00681AA4[];                  // 0x00681AA4: one of mm's msg scripts (which one is not known)

s32 EnPst_ChooseBehaviour(Actor* thisx, PlayState* play); // 0x2968D8
void FUN_003280e8(Actor* thisx, PlayState* play);         // 0x3280E8, mm's EnPst_Destroy
extern ColliderCylinderInit D_00681B90;                   // 0x00681B90, mm's sCylinderInit
extern CollisionCheckInfoInit2 D_00681BC8;                // 0x00681BC8, mm's sColChkInfoInit
extern AnimationInfoS D_00681BD4[];                       // 0x00681BD4, mm's sAnimationInfo

void EnPst_Init(Actor* thisx, PlayState* play);                                      // 0x327F60
void EnPst_FollowSchedule(EnPst* self, PlayState* play);                             // 0x3B5240
void EnPst_Talk(EnPst* self, PlayState* play);                                       // 0x52F0A0
s32 EnPst_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x53603C

#ifdef __cplusplus
}
#endif

#endif
