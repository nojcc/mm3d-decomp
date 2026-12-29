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
    /* 0x1 */ u8 argument; // used for various purposes, including a timer; 0 means no next message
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
    /* 0x12CB8 */ EnTest3SpeakData* speakData;
    /* 0x12CBC */ Path* currentPath;
    /* 0x12CC0 */ s32 timeSpeed;
    /* 0x12CC4 */ f32 waypointProgress;
    /* 0x12CC8 */ s8 scheduleResult; // KAFEI_SCH_*
    /* 0x12CC9 */ u8 isTimePathStarted;
    /* 0x12CCA */ s16 bellTimer;
    /* 0x12CCC */ u8 talkTimer; // mm's talkTimer (EnTest3_HandleTalk_Wait)
    /* 0x12CCD */ s8 csId;      // mm's s16
    /* 0x12CCE */ s16 subCamId; // mm's
    /* 0x12CD0 */ Player* link; // mm's link: FUN_002f3c4c returns it for Kafei
    /* 0x12CD4 */ EnTest3ActionFunc mainActionFunc;
    /* 0x12CD8 */ char unk_12CD8[0x10];
    /* 0x12CE8 */ s32 schPathRemainingTime;
    /* 0x12CEC */ s32 waypointRemainingTime;
    /* 0x12CF0 */ s32 waypointIndex;
    /* 0x12CF4 */ f32 schPathElapsedTime; // MM3D's is a float (mm's s32)
    /* 0x12CF8 */ u8 unk_12CF8;           // MM3D's: set where mm jumps the time past Sakon's hideout
    /* 0x12CF9 */ u8 unk_12CF9;           // MM3D's: cleared whenever Kafei's schedule result changes
} EnTest3;

#define KAFEI_GET_PATH_INDEX(thisx) ((thisx)->params & 0x1F)

#define KAFEI_SCH_NONE 0
#define KAFEI_SCH_RUNNING_TO_TOWN 9
#define KAFEI_SCH_HEARD_BELL_RING 10
#define KAFEI_SCH_WALKING_TO_BRIDAL_DRESS 19
#define KAFEI_SCH_ENTERING_SAKONS_HIDEOUT 20

typedef enum KafeiScheduledActionIndex {
    /* 0 */ KAFEI_SCH_ACTION_STOP_DRAWING,
    /* 1 */ KAFEI_SCH_ACTION_COMPUTE_WAYPOINT,
    /* 2 */ KAFEI_SCH_ACTION_CAN_TALK,
    /* 3 */ KAFEI_SCH_ACTION_FIND_MAIL_CARRIER,
    /* 4 */ KAFEI_SCH_ACTION_BELL_RUNG,
    /* 5 */ KAFEI_SCH_ACTION_SAKON_HIDEOUT,
    /* 6 */ KAFEI_SCH_ACTION_RUN_TO_TOWN_CS,
    /* 7 */ KAFEI_SCH_ACTION_COUPLE_CS
} KafeiScheduledActionIndex;

typedef s32 (*EnTest3ProcessScheduleFunc)(struct EnTest3* self, PlayState* play,
                                          EnTest3ScheduleResultData* schResultData, ScheduleOutput* scheduleOutput);
typedef s32 (*EnTest3HandleScheduleFunc)(struct EnTest3* self, PlayState* play);

typedef struct EnTest3ScheduledAction {
    /* 0x0 */ EnTest3ProcessScheduleFunc processSchFunc;
    /* 0x4 */ EnTest3HandleScheduleFunc handleSchFunc;
} EnTest3ScheduledAction; // size = 0x8

// mm's talk action index for the end of a conversation (EnTest3SpeakData.msgAction).
#define ENTEST3_TALK_END 4

// MM3D's index of mm's gPlayerAnim_al_yareyare in the player's animation table, and mm's
// PLAYER_ANIM_ADJUSTED_SPEED.
#define PLAYER_ANIM_AL_YAREYARE 26
#define KAFEI_SCH_INSIDE_SAKONS_HIDEOUT 7

// MM3D's Bombers' Notebook event ids for mm's events of these names.
#define BOMBERS_NOTEBOOK_EVENT_MET_KAFEI 2
#define BOMBERS_NOTEBOOK_EVENT_RECEIVED_PENDANT_OF_MEMORIES 35

extern EnTest3SpeakData sEnTest3SpeakData[];    // 0x006855CC, mm's sSpeakData
extern EnTest3SpeakData* sNpcSpeakData[];       // 0x00685830, EnTest3_ProcessSchedule_CanTalk's
extern ScheduleScript sEnTest3ScheduleScript[]; // 0x0068560C, mm's sScheduleScript

// The sword trails' initial values, as far as they are read: the game stores the PlayState in them.
typedef struct Unk00685994 {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ PlayState* play;
} Unk00685994;

extern Unk00685994 D_00685994;         // mm's sBlureInit
extern PlayerAgeProperties D_00685854; // mm's sAgeProperties
extern char D_00685604[];              // mm's sTireMarkInit

void EnTest3_Action_FollowSchedule(EnTest3* self, PlayState* play); // 0x2D1148
void EnTest3_Action_Unused(EnTest3* self, PlayState* play);         // 0x58AFE0
s16 Camera_SetStateFlag(Camera* camera, s16 flags);                 // 0x182410
void FUN_0015b6d0(Camera* camera, Actor* actor);                    // 0x15B6D0
void EnTest3_Action_HandleTalk(EnTest3* self, PlayState* play);     // 0x586228
void EnTest3_Action_GivePendant(EnTest3* self, PlayState* play);    // 0x46E854
// MM3D's takes the schedule's output, or NULL.
s32 EnTest3_MoveTowardNextPoint(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                ScheduleOutput* scheduleOutput); // 0x3B9094
// sScheduledActions' functions.
s32 EnTest3_ProcessSchedule_StopDrawing(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                        ScheduleOutput* scheduleOutput); // 0x4B0AF4
s32 EnTest3_HandleSchedule_StopDrawing(EnTest3* self, PlayState* play);  // 0x4D35BC
s32 EnTest3_ProcessSchedule_ComputeWaypoint(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                            ScheduleOutput* scheduleOutput); // 0x4B0AFC
s32 EnTest3_HandleSchedule_MoveToWaypoint(EnTest3* self, PlayState* play);   // 0x4D35CC
s32 EnTest3_ProcessSchedule_CanTalk(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                    ScheduleOutput* scheduleOutput); // 0x4EF134
s32 EnTest3_HandleSchedule_CanTalk(EnTest3* self, PlayState* play);  // 0x4FFB68
s32 EnTest3_ProcessSchedule_FindMailCarrier(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                            ScheduleOutput* scheduleOutput);  // 0x4E7F80
s32 EnTest3_HandleSchedule_TurnToMailCarrier(EnTest3* self, PlayState* play); // 0x4F82F0
s32 EnTest3_ProcessSchedule_BellRung(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                     ScheduleOutput* scheduleOutput); // 0x5084E4
s32 EnTest3_HandleSchedule_BellRung(EnTest3* self, PlayState* play);  // 0x50D344
s32 EnTest3_ProcessSchedule_SakonHideout(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                         ScheduleOutput* scheduleOutput); // 0x503AAC
s32 EnTest3_HandleSchedule_SakonHideout(EnTest3* self, PlayState* play);  // 0x50B4E8
s32 EnTest3_ProcessSchedule_RunToTownCs(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                        ScheduleOutput* scheduleOutput); // 0x512BF8
s32 EnTest3_HandleSchedule_RunToTownCs(EnTest3* self, PlayState* play);  // 0x514BEC
s32 EnTest3_ProcessSchedule_CouplesMaskCs(EnTest3* self, PlayState* play, EnTest3ScheduleResultData* schResultData,
                                          ScheduleOutput* scheduleOutput); // 0x50B3F0
s32 EnTest3_HandleSchedule_CouplesMaskCs(EnTest3* self, PlayState* play);  // 0x50F5A4

static inline s32 EnTest3_SetMainAction(EnTest3* self, EnTest3ActionFunc actionFunc) {
    if (actionFunc == self->mainActionFunc) {
        return false;
    } else {
        self->mainActionFunc = actionFunc;
        self->bellTimer = 0;
        self->scheduleResult = KAFEI_SCH_NONE;
        return true;
    }
}

#ifdef __cplusplus
}
#endif

#endif
