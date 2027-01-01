// Mamamu Yan, the dog race owner. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Aob_01/z_en_aob_01.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_AOB_01_H
#define MM3D_Z_EN_AOB_01_H

#include "global.h"

#include "game/actors/En_Racedog/z_en_racedog.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENAOB01_FLAG_PLAYER_TOLD_TO_PICK_A_DOG (1 << 2)
#define ENAOB01_FLAG_CONVERSATION_OVER (1 << 4)
#define ENAOB01_FLAG_5 (1 << 5)

// The dog race's weekEventReg and eventInf flags; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64save.h, without the `(void)0,` they read through.
#define EVENTINF_DOG_RACE_STATE_NOT_STARTED 0
#define EVENTINF_DOG_RACE_STATE_ENDED 3
#define EVENTINF_DOG_RACE_STATE_MASK 7
#define SET_EVENTINF_DOG_RACE_STATE(state) \
    (gCommonData.save.eventInf[0] = ((gCommonData.save.eventInf[0] & (u8)~EVENTINF_DOG_RACE_STATE_MASK) | (state)))

typedef enum {
    /* 0 */ EN_AOB01_ANIM_IDLE,
    /* 1 */ EN_AOB01_ANIM_LAUGH_START,
    /* 2 */ EN_AOB01_ANIM_LAUGH_LOOP,
    /* 3 */ EN_AOB01_ANIM_SURPRISE_START,
    /* 4 */ EN_AOB01_ANIM_SURPRISE_LOOP,
    /* 5 */ EN_AOB01_ANIM_IDLE_MORPH,
    /* 6 */ EN_AOB01_ANIM_MAX
} EnAob01Animation;

struct EnAob01;

typedef void (*EnAob01ActionFunc)(struct EnAob01*, PlayState*);

typedef struct EnAob01 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnAob01ActionFunc actionFunc;
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x968];
    /* 0xBF0 */ u16 textId;
    /* 0xBF2 */ u16 stateFlags;
    /* 0xBF4 */ Vec3s trackTarget;
    /* 0xBFA */ Vec3s headRot;
    /* 0xC00 */ Vec3s torsoRot;
    /* 0xC06 */ Vec3s prevTrackTarget;
    /* 0xC0C */ Vec3s prevHeadRot;
    /* 0xC12 */ Vec3s prevTorsoRot;
    /* 0xC18 */ char unk_C18[0x100];
    /* 0xD18 */ Actor* dogToFollow;
    /* 0xD1C */ char unk_D1C[0x38];
    /* 0xD54 */ s16 csId;
    /* 0xD56 */ char unk_D56[0x2];
    /* 0xD58 */ s32 rupeesBet;
    /* 0xD5C */ char unk_D5C[0x4];
    /* 0xD60 */ s32 animIndex;
    /* 0xD64 */ s16 timer;
} EnAob01;

void EnAob01_Race_StartCutscene(EnAob01* self, PlayState* play);                    // 0x4521C4
void EnAob01_BeforeRace_Talk(EnAob01* self, PlayState* play);                       // 0x3CAA84
void EnAob01_BeforeRace_Idle(EnAob01* self, PlayState* play);                       // 0x3F4964
void EnAob01_AfterRace_AskToPlayAgain(EnAob01* self, PlayState* play);              // 0x421298
void EnAob01_BeforeRace_RespondToPlayAgainQuestion(EnAob01* self, PlayState* play); // 0x45229C
void FUN_003ca67c(Actor* thisx, PlayState* play);                                   // 0x3CA67C
void FUN_003ca4d8(EnAob01* self, PlayState* play);                        // 0x3CA4D8, mm's EnAob01_AfterRace_GiveReward
void EnAob01_AfterRace_AfterGivingReward(EnAob01* self, PlayState* play); // 0x4E1E2C

#ifdef __cplusplus
}
#endif

#endif
