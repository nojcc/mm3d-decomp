// The Goron race manager. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mt_tag/z_en_mt_tag.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MT_TAG_H
#define MM3D_Z_EN_MT_TAG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMttag;

typedef void (*EnMttagActionFunc)(struct EnMttag*, PlayState*);

typedef struct EnMttag {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnMttagActionFunc actionFunc;
    /* 0x1FC */ Actor* raceGorons[4]; // EnRg
    /* 0x20C */ u16 raceInitialized;
    /* 0x20E */ s16 timer;
    /* 0x210 */ char unk_210[0x8];
    /* 0x218 */ s32 shouldRestartRace;
} EnMttag;

void FUN_002b9aa0(EnMttag* self, PlayState* play);                      // 0x2B9AA0, mm's EnMttag_WaitForIntroCutscene
void EnMttag_WaitForIntroCutsceneToEnd(EnMttag* self, PlayState* play); // 0x2B9A64
void EnMttag_RaceStart(EnMttag* self, PlayState* play);                 // 0x52E8D4
void EnMttag_HandleCantWinChoice(EnMttag* self, PlayState* play);       // 0x52E1A8
void EnMttag_ExitRace(PlayState* play, s32 transitionType, s32 nextTransitionType); // 0x520BCC
void EnMttag_PotentiallyRestartRace(EnMttag* self, PlayState* play);                // 0x52EB28
void EnMttag_Race(EnMttag* self, PlayState* play);                                  // 0x52E2FC

// The Goron race's weekEventReg and eventInf flags; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64save.h.
#define WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE PACK_WEEKEVENTREG_FLAG(33, 0x80)
#define EVENTINF_10 0x10
#define EVENTINF_11 0x11
#define EVENTINF_12 0x12
#define EVENTINF_13 0x13
#define CHECK_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] & (1 << ((flag) & 0xF)))
#define SET_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] |= (1 << ((flag) & 0xF)))
#define CLEAR_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] &= (u8) ~(1 << ((flag) & 0xF)))

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1: z_en_mt_tag.h, include/z64actor.h, include/z64interface.h and
// include/z64environment.h; the sequence id is MM3D's (FUN_0015d050).
#define ACTOR_EN_RG 0x206
#define GORON_RACE_CHEAT_NO_CHEATING 0
#define GORON_RACE_CHEAT_FALSE_START 1
#define GORON_RACE_CHEAT_TRYING_TO_REACH_GOAL_FROM_BEHIND 2
#define MINIGAME_STATE_COUNTDOWN_SETUP_3 1
#define MINIGAME_STATE_COUNTDOWN_GO 8
#define TIMESEQ_REQUEST 0xFE
#define NA_BGM_GORON_RACE_ASYNC 0x1000026 // mm's NA_BGM_GORON_RACE | SEQ_FLAG_ASYNC, as MM3D's FUN_0015d050 takes it

#ifdef __cplusplus
}
#endif

#endif
