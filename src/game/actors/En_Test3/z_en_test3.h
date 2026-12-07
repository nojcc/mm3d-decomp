// Kafei. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Test3/z_en_test3.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TEST3_H
#define MM3D_Z_EN_TEST3_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTest3;

typedef void (*EnTest3ActionFunc)(struct EnTest3*, PlayState*);

typedef struct EnTest3SpeakData {
    /* 0x0 */ s8 msgAction;
    /* 0x1 */ s8 unk_1;
    /* 0x2 */ u16 textId;
} EnTest3SpeakData; // size = 0x4

typedef struct {
    /* 0x0 */ s8 schActionIndex; // KafeiScheduledActionIndex
    /* 0x1 */ s8 pathIndexAndDirection : 4;
    /* 0x1 */ s8 speakDataIndex : 4;
} EnTest3ScheduleResultData; // size = 0x2

// Kafei, a player of his own; MM3D's offsets.
typedef struct EnTest3 {
    /* 0x00000 */ Player player;
    /* 0x12060 */ char unk_12060[0xC58];
    /* 0x12CB8 */ EnTest3SpeakData* speakData;
    /* 0x12CBC */ char unk_12CBC[0xC];
    /* 0x12CC8 */ s8 scheduleResult; // KAFEI_SCH_*
    /* 0x12CC9 */ char unk_12CC9[0x1];
    /* 0x12CCA */ s16 bellTimer;
    /* 0x12CCC */ char unk_12CCC[0x1];
    /* 0x12CCD */ s8 csId; // mm's s16
    /* 0x12CCE */ char unk_12CCE[0x6];
    /* 0x12CD4 */ EnTest3ActionFunc mainActionFunc;
} EnTest3;

#define KAFEI_SCH_NONE 0

// mm's talk action index for the end of a conversation (EnTest3SpeakData.msgAction).
#define ENTEST3_TALK_END 4

// MM3D's index of mm's gPlayerAnim_al_yareyare in the player's animation table, and mm's
// PLAYER_ANIM_ADJUSTED_SPEED.
#define PLAYER_ANIM_AL_YAREYARE 26
#define PLAYER_ANIM_ADJUSTED_SPEED (2.0f / 3.0f)
#define KAFEI_SCH_INSIDE_SAKONS_HIDEOUT 7

// MM3D's Bombers' Notebook event ids for mm's events of these names.
#define BOMBERS_NOTEBOOK_EVENT_MET_KAFEI 2
#define BOMBERS_NOTEBOOK_EVENT_RECEIVED_PENDANT_OF_MEMORIES 35

extern EnTest3SpeakData sEnTest3SpeakData[]; // 0x006855CC, mm's sSpeakData
extern EnTest3SpeakData* sNpcSpeakData[];    // 0x00685830, EnTest3_ProcessSchedule_CanTalk's

void EnTest3_Action_HandleTalk(EnTest3* self, PlayState* play);  // 0x586228
void EnTest3_Action_GivePendant(EnTest3* self, PlayState* play); // 0x46E854
// MM3D's takes a fourth argument.
s32 EnTest3_MoveTowardNextPoint(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                s32 arg3); // 0x3B9094

#ifdef __cplusplus
}
#endif

#endif
