// A monkey. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mnk/z_en_mnk.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MNK_H
#define MM3D_Z_EN_MNK_H

#include "global.h"

#ifdef __cplusplus
typedef enum {
    /* 7 */ MONKEY_TIEDUP_ANIM_WAIT = 7, // mm's names
    /* 8 */ MONKEY_TIEDUP_ANIM_CONFUSED
} MonkeyTiedUpAnim;

extern "C" {
#endif

struct EnMnk;

typedef void (*EnMnkActionFunc)(struct EnMnk*, PlayState*);

typedef enum {
    /* 0 */ MONKEY_HANGING_ANIM_FREEZE,
    /* 1 */ MONKEY_HANGING_ANIM_RISE,
    /* 2 */ MONKEY_HANGING_ANIM_STRUGGLE
} MonkeyHangingAnim;

#define MONKEY_FLAGS_1 (1 << 0)
#define MONKEY_FLAGS_4 (1 << 2)
#define MONKEY_FLAGS_8 (1 << 3)
#define MONKEY_FLAGS_2 (1 << 1)
#define MONKEY_FLAGS_20 (1 << 5)
#define MONKEY_FLAGS_40 (1 << 6)
#define MONKEY_FLAGS_80 (1 << 7)
#define MONKEY_FLAGS_200 (1 << 9)
#define MONKEY_FLAGS_800 (1 << 11)
#define MONKEY_FLAGS_10 (1 << 4)

#define MONKEY_GET_TYPE(thisx) (((thisx)->params & 0x780) >> 7)
#define MONKEY_OUTSIDEWOODS 1 // mm's MonkeyType values
#define MONKEY_OUTSIDECHAMBER 3

typedef struct EnMnk {
    /* 0x000 */ Actor actor; // mm's picto.actor
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ char unk_28C[0x6E8];
    /* 0x974 */ SkelAnime propSkelAnime;
    /* 0xA00 */ char unk_A00[0x1A0];
    /* 0xBA0 */ ColliderCylinder collider; // mm's name
    /* 0xBF8 */ char unk_BF8[0x30];
    /* 0xC28 */ Path* path;      // mm's name
    /* 0xC2C */ s16 csIdList[6]; // mm's name
    /* 0xC38 */ s16 csId;        // mm's name
    /* 0xC3A */ s16 animIndex;
    /* 0xC3C */ s32 destPointIndex; // mm's name
    /* 0xC40 */ s32 pathIndex;      // mm's name
    /* 0xC44 */ s32 unk_3C8;        // mm's name
    /* 0xC48 */ s16 unk_3CC;        // mm's name
    /* 0xC4A */ s16 unk_3CE;        // mm's name
    /* 0xC4C */ union {
        s16 cueId;   // mm's name (tied monkey)
        s16 unk_3D0; // mm's name (hanging monkey)
    };
    /* 0xC4E */ char unk_C4E[0x2];
    /* 0xC50 */ u32 unk_3D4;              // mm's name
    /* 0xC54 */ f32 approachPlayerRadius; // mm's name
    /* 0xC58 */ s16 blinkFrame;           // mm's name
    /* 0xC5A */ s16 blinkTimer;           // mm's name
    /* 0xC5C */ s32 unk_3E0;              // mm's name
    /* 0xC60 */ u16 flags;                // mm's name
    /* 0xC62 */ char unk_C62[0x2];
    /* 0xC64 */ EnMnkActionFunc actionFunc;
} EnMnk;

#define MONKEY_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

s32 FUN_002c09e8(EnMnk* self, u16 flags);                          // 0x2C09E8, mm's EnMnk_FollowPath
void EnMnk_Monkey_WaitToFollowPath(EnMnk* self, PlayState* play);  // 0x3EB340
void EnMnk_Monkey_FollowPathAndWait(EnMnk* self, PlayState* play); // 0x4462BC

extern u8 sMonkeyAnimations[]; // 0x67D75A: the animations by index, an index each

void FUN_00388b80(EnMnk* self, PlayState* play);                  // 0x388B80, mm's EnMnk_Monkey_MoveRelativeToPlayer
void FUN_0046e92c(EnMnk* self, PlayState* play);                  // 0x46E92C, mm's EnMnk_Monkey_WaitToRun
void FUN_00417f5c(EnMnk* self, PlayState* play);                  // 0x417F5C, mm's EnMnk_Monkey_WaitForPlayerApproach
void FUN_003ec1b8(EnMnk* self, PlayState* play);                  // 0x3EC1B8, mm's EnMnk_Monkey_WaitToTalkAfterApproach
void EnMnk_Monkey_ApproachPlayer(EnMnk* self, PlayState* play);   // 0x385A74
void EnMnk_Monkey_UnapproachPlayer(EnMnk* self, PlayState* play); // 0x3C121C
void EnMnk_Monkey_ChangeAnim(EnMnk* self, s32 animIndex, u8 animMode, f32 morphFrames); // 0x3EDA48
void func_80AB61E8(EnMnk* self, PlayState* play);                                       // 0x3EBD28
void func_80AB60FC(EnMnk* self, PlayState* play);                                       // 0x446ABC
void FUN_00417b9c(EnMnk* self, PlayState* play);  // 0x417B9C, mm's EnMnk_Monkey_TalkAfterApproach
void func_80AB63CC(EnMnk* self, PlayState* play); // 0x4469CC
void func_80AB64B8(EnMnk* self, PlayState* play); // 0x3EBC28
void EnMnk_MonkeyTiedUp_ReactToWrongInstrument(EnMnk* self, PlayState* play); // 0x447348
void FUN_00447108(EnMnk* self, PlayState* play); // 0x447108: mm's EnMnk_MonkeyTiedUp_WaitForInstrument
void FUN_004b103c(EnMnk* self, s32 animIndex, u8 animMode, f32 morphFrames); // mm's EnMnk_MonkeyTiedUp_ChangeAnim
void EnMnk_Monkey_TalkAfterSaved(EnMnk* self, PlayState* play);              // 0x445A6C
void func_80AB9084(EnMnk* self, PlayState* play);                            // 0x5767E4
void FUN_003ebea0(EnMnk* self, PlayState* play);                             // 0x3EBEA0
void EnMnk_MonkeyHanging_Dunk2(EnMnk* self, PlayState* play);                // 0x3E0DA0
void EnMnk_MonkeyHanging_Dunk(EnMnk* self, PlayState* play);                 // 0x3EB8F8
void EnMnk_MonkeyHanging_PauseDuringDunk2(EnMnk* self, PlayState* play);     // 0x43E2AC
void EnMnk_MonkeyHanging_PauseDuringDunk(EnMnk* self, PlayState* play);      // 0x446758
void EnMnk_MonkeyHanging_RaiseFromDunk2(EnMnk* self, PlayState* play);       // 0x37406C
void EnMnk_MonkeyHanging_RaiseFromDunk(EnMnk* self, PlayState* play);        // 0x384F70
void FUN_003b7a80(EnMnk* self, PlayState* play); // 0x3B7A80, mm's EnMnk_MonkeyHanging_WaitForTextboxAfterDunk
void FUN_00446650(EnMnk* self, PlayState* play); // 0x446650, mm's EnMnk_MonkeyHanging_WaitAfterDunk
void EnMnk_Monkey_WaitToRunAndWaitAtEachPoint(EnMnk* self, PlayState* play); // 0x4C4E5C
void FUN_00491e70(EnMnk* self, PlayState* play); // 0x491E70, mm's EnMnk_Monkey_RunAndWaitAtEachPoint
void EnMnk_Monkey_WaitToTalkAfterSaved(EnMnk* self, PlayState* play); // 0x342858
// mm's EnMnk_MonkeyHanging_ChangeAnim
void FUN_004b0f90(EnMnk* self, s32 animIndex, u8 animMode, f32 morphFrames); // 0x4B0F90

static inline void EnMnk_PlayWalkSfx(EnMnk* self) {
    if (FUN_0022dc60(&self->skelAnime, 1.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_VO_WALK);
        Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_WALK);
    }
}

#ifdef __cplusplus
}
#endif

#endif
