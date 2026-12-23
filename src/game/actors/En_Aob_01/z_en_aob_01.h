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
#define WEEKEVENTREG_KICKOUT_WAIT PACK_WEEKEVENTREG_FLAG(63, 0x01)
#define WEEKEVENTREG_KICKOUT_TIME_PASSED PACK_WEEKEVENTREG_FLAG(63, 0x02)
#define EVENTINF_DOG_RACE_STATE_NOT_STARTED 0
#define EVENTINF_DOG_RACE_STATE_ENDED 3
#define EVENTINF_DOG_RACE_STATE_MASK 7
#define SET_EVENTINF_DOG_RACE_STATE(state) \
    (gCommonData.save.eventInf[0] = ((gCommonData.save.eventInf[0] & (u8)~EVENTINF_DOG_RACE_STATE_MASK) | (state)))

struct EnAob01;

typedef void (*EnAob01ActionFunc)(struct EnAob01*, PlayState*);

typedef struct EnAob01 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnAob01ActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x9F4];
    /* 0xBF0 */ u16 textId;
    /* 0xBF2 */ u16 stateFlags;
    /* 0xBF4 */ char unk_BF4[0x124];
    /* 0xD18 */ Actor* dogToFollow;
    /* 0xD1C */ char unk_D1C[0x38];
    /* 0xD54 */ s16 csId;
    /* 0xD56 */ char unk_D56[0xE];
    /* 0xD64 */ s16 timer;
} EnAob01;

void EnAob01_Race_StartCutscene(EnAob01* self, PlayState* play);                    // 0x4521C4
void EnAob01_BeforeRace_Talk(EnAob01* self, PlayState* play);                       // 0x3CAA84
void EnAob01_BeforeRace_Idle(EnAob01* self, PlayState* play);                       // 0x3F4964
void EnAob01_AfterRace_AskToPlayAgain(EnAob01* self, PlayState* play);              // 0x421298
void EnAob01_BeforeRace_RespondToPlayAgainQuestion(EnAob01* self, PlayState* play); // 0x45229C
void FUN_003ca67c(Actor* thisx, PlayState* play);                                   // 0x3CA67C
void EnAob01_AfterRace_AfterGivingReward(EnAob01* self, PlayState* play);           // 0x4E1E2C

#ifdef __cplusplus
}
#endif

#endif
