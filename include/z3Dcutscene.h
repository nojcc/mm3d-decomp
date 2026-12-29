// Cutscenes: their scripts, commands and camera (docs/cutscene.md).
#ifndef MM3D_Z3DCUTSCENE_H
#define MM3D_Z3DCUTSCENE_H

#include "types.h"
#include "z3Dmath.h"

// What an actor does in a cutscene (command "dousa"); from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64cutscene.h. Cutscene_ActorTranslateAndYawSmooth reads startFrame, endFrame, startPos
// and endPos at the N64 game's offsets.
typedef struct CsCmdActorCue {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 startFrame;
    /* 0x04 */ u16 endFrame;
    /* 0x06 */ Vec3us rot;
    /* 0x0C */ Vec3i startPos;
    /* 0x18 */ Vec3i endPos;
    /* 0x24 */ Vec3f normal;
} CsCmdActorCue; // size = 0x30

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64cutscene.h.
typedef enum CutsceneState {
    /* 0 */ CS_STATE_IDLE,
    /* 1 */ CS_STATE_START,
    /* 2 */ CS_STATE_RUN,
    /* 3 */ CS_STATE_STOP,
    /* 4 */ CS_STATE_RUN_UNSTOPPABLE
} CutsceneState;

typedef struct CsScriptEntry {
    /* 0x0 */ void* script;     // FUN_0014ef68 reads its +0x2C
    /* 0x4 */ u16 nextEntrance; // mm's
    /* 0x6 */ s8 spawn;
    /* 0x7 */ char unk_07[0x1];
} CsScriptEntry; // size = 0x8

typedef struct CutsceneContext {
    /* 0x000 */ u8 scriptListCount;
    /* 0x001 */ char unk_001[0x1F];
    /* 0x020 */ uint16_t curFrame;
    /* 0x022 */ char unk_022[0x1E];
    /* 0x040 */ CsCmdActorCue* playerCue;
    /* 0x044 */ CsCmdActorCue* actorCues[10]; // one per cue channel; the count is the N64 game's
    /* 0x06C */ char unk_06C[0x30];
    /* 0x09C */ struct CsColorTarget* unk_09C; // FUN_0059dc18 sets the color at its +0x170
    /* 0x0A0 */ char unk_0A0[0x1C0];
    /* 0x260 */ void* script;
    /* 0x264 */ uint8_t state; // CutsceneState: CS_STATE_RUN (2) while a script runs
    /* 0x265 */ char unk_265[0x1];
    /* 0x266 */ uint8_t unk_266; // MM3D's: FUN_00515af4 tests it while no cutscene runs
    /* 0x267 */ char unk_267[0x1];
    /* 0x268 */ uint16_t scriptIndex; // the N64 game's csCtx.scriptIndex (EnHg_Wait)
    /* 0x26A */ char unk_26A[0x2];
    /* 0x26C */ float timer; // stepped to 1.0f by 0.1f while a cutscene starts (Cutscene_StepTimer)
    /* 0x270 */ CsScriptEntry* scriptList;
} CutsceneContext;

// A cutscene script (.jdb), stored in its scene's _info.zsi. Its commands follow the header.
typedef struct CutsceneScript {
    /* 0x00 */ char magic[4]; // "\0BDJ"
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ char name[0x20];
    /* 0x2C */ char unk_2C[0x4];
    /* 0x30 */ uint8_t commandCount[4]; // s32, read a byte at a time: scripts may be unaligned
    /* 0x34 */ uint8_t endFrame[2];     // u16, read the same way
    /* 0x36 */ char unk_36[0x2];
} CutsceneScript; // size = 0x38

// Every command starts with this; its entries follow.
typedef struct CsCmdHeader {
    /* 0x0 */ uint8_t id[4];    // u32
    /* 0x4 */ uint8_t count[4]; // s32 entries; CS_CMD_CAMERA: bytes of data
} CsCmdHeader;                  // size = 0x8

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64cutscene.h.
typedef enum {
    /* 1 */ CS_DESTINATION_DEFAULT = 1,
    /* 2 */ CS_DESTINATION_BOSS_WARP
} CsDestinationType;

// mm's is 8 bytes: it has an unused endFrame at 0x4.
typedef struct CsCmdDestination {
    /* 0x0 */ u16 type; // CsDestinationType; MM3D also takes 3 and 4 as the default does
    /* 0x2 */ u16 startFrame;
} CsCmdDestination;

typedef struct CsCmdText {
    /* 0x0 */ uint16_t textId; // CS_TEXT_NONE: no text
    /* 0x2 */ uint16_t startFrame;
    /* 0x4 */ uint16_t endFrame; // held here while the box is open
    /* 0x6 */ uint16_t type;
    /* 0x8 */ uint16_t altTextId1; // follows the first answer of a choice, or replaces textId (types 4 and 5)
    /* 0xA */ uint16_t altTextId2; // follows any other answer
} CsCmdText;                       // size = 0xC

#define CS_CMD_TEXT 10
#define CS_CMD_CAMERA 90

// Command 90's camera (docs/cutscene.md "The camera's shots"): CutsceneCamera_UpdateSplines
// (0x1AD620) steps an interpolator for the eye and one for at through the command's points, a
// group of points (a shot) at a time.
typedef struct {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ int16_t curFrame;
    /* 0x26 */ int16_t waypoint;   // in the group
    /* 0x28 */ int16_t groupCount; // the group's points
    /* 0x2A */ int16_t numEntries;
    /* 0x2C */ uint8_t group; // the group's first point
    /* 0x2D */ uint8_t type;  // the group's interpolation; CS_CAM_GROUP_PENDING until it is read
    /* 0x2E */ char unk_2E[0x9A];
} CutsceneCameraInterp; // size = 0xC8 (mm's is 0x30)

#define CS_CAM_INTERP_NONE 0
#define CS_CAM_GROUP_PENDING 8

typedef struct {
    /* 0x0 */ s8 interpType; // MM3D reads it signed (mm: u8)
    /* 0x1 */ u8 weight;
    /* 0x2 */ s16 duration;
    /* 0x4 */ Vec3s pos;
    /* 0xA */ s16 relativeTo;
} CsCmdCamPoint; // size = 0xC

typedef struct {
    /* 0x000 */ int16_t splineIndex;
    /* 0x002 */ int16_t cmdIndex; // the next spline's offset in the command's data
    /* 0x004 */ int16_t splineNeedsInit;
    /* 0x006 */ int16_t state;
    /* 0x008 */ int16_t nextSplineTimer;
    /* 0x00A */ int16_t updateSplineTimer;
    /* 0x00C */ int16_t duration;
    /* 0x00E */ char unk_00E[0x2];
    /* 0x010 */ CutsceneCameraInterp eyeInterp;
    /* 0x0D8 */ CutsceneCameraInterp atInterp;
    /* 0x1A0 */ char unk_1A0[0xC];
    /* 0x1AC */ struct Camera* camera;
    /* 0x1B0 */ char unk_1B0[0x10];
} CutsceneCamera; // size = 0x1C0 (at least)

extern CutsceneCamera sCutsceneCameraInfo; // 0x0078A8A4
// Actor cue lists: 100..149, 200 (the player), 201 and 450..599.
#define CS_CMD_ACTOR_CUE_FIRST 100
#define CS_CMD_ACTOR_CUE_100 100
#define CS_CMD_ACTOR_CUE_113 113
#define CS_CMD_ACTOR_CUE_131 131
#define CS_CMD_ACTOR_CUE_512 0x200
#define CS_CMD_ACTOR_CUE_COUNT 50
#define CS_CMD_PLAYER_CUE 200
#define CS_CMD_ACTOR_CUE_201 201
#define CS_CMD_ACTOR_CUE_EXTRA_FIRST 450
#define CS_CMD_ACTOR_CUE_457 457
#define CS_CMD_ACTOR_CUE_463 463
#define CS_CMD_ACTOR_CUE_469 469
#define CS_CMD_ACTOR_CUE_103 103
#define CS_CMD_ACTOR_CUE_104 104
#define CS_CMD_ACTOR_CUE_106 106
#define CS_CMD_ACTOR_CUE_132 132
#define CS_CMD_ACTOR_CUE_115 115
#define CS_CMD_ACTOR_CUE_120 120
#define CS_CMD_ACTOR_CUE_450 450
#define CS_CMD_ACTOR_CUE_116 116
#define CS_CMD_ACTOR_CUE_124 124
#define CS_CMD_ACTOR_CUE_503 503
#define CS_CMD_ACTOR_CUE_475 475
#define CS_CMD_ACTOR_CUE_504 504
#define CS_CMD_ACTOR_CUE_480 480
#define CS_CMD_ACTOR_CUE_502 502
#define CS_CMD_ACTOR_CUE_133 133
#define CS_CMD_ACTOR_CUE_565 565
#define CS_CMD_ACTOR_CUE_527 527
#define CS_CMD_ACTOR_CUE_532 532
#define CS_CMD_ACTOR_CUE_511 511
#define CS_CMD_ACTOR_CUE_515 515
#define CS_CMD_ACTOR_CUE_556 556
#define CS_CMD_ACTOR_CUE_564 564
#define CS_CMD_ACTOR_CUE_567 567
#define CS_CMD_ACTOR_CUE_569 569
#define CS_CMD_ACTOR_CUE_EXTRA_COUNT 150
#define CS_CMD_ACTOR_CUE_483 483
#define CS_CMD_ACTOR_CUE_500 500
#define CS_CMD_ACTOR_CUE_501 501
#define CS_CMD_ACTOR_CUE_517 517
// Lists of 12-byte entries; every other list holds 8-byte entries.
#define CS_CMD_TRANSITION_GENERAL 155
#define CS_CMD_FADE_OUT_SEQ 156
#define CS_CMD_TIME 157
#define CS_CMD_RUMBLE 400
#define CS_CMD_601 601
#define CS_CMD_604 604
#define CS_CMD_END -1
#define CS_CMD_ACTOR_CUE_562 0x232
#define CS_START_1 1
#define CS_ENTRY_SIZE 8
#define CS_ENTRY_SIZE_WIDE 12

#define CS_TEXT_NONE 0xFFFF
#define CS_TEXT_TYPE_DEFAULT 0
#define CS_TEXT_TYPE_OCARINA_ACTION 2
#define CS_TEXT_TYPE_3 3 // a choice whose first answer shows altTextId1 and asks again
#define CS_TEXT_TYPE_BOSSES_REMAINS 4
#define CS_TEXT_TYPE_ALL_NORMAL_MASKS 5

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64cutscene.h: an actor's or a scene's
// cutscene, an index into the scene's CutsceneEntry list.
typedef enum CutsceneId {
    /* -1 */ CS_ID_NONE = -1,
    /* 0x7C */ CS_ID_GLOBAL_TALK = 0x7C,
    /* 0x7D */ CS_ID_GLOBAL_DOOR
} CutsceneId;

// A scene's cutscene entry; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64cutscene.h.
typedef struct CutsceneEntry {
    /* 0x0 */ s16 priority; // Lower means higher priority. -1 means it ignores priority
    /* 0x2 */ s16 length;
    /* 0x4 */ s16 csCamId; // a CsCameraEntry index, or a CS_CAM_ID_GLOBAL_* setting below 0
    /* 0x6 */ s16 scriptIndex;
    /* 0x8 */ s16 additionalCsId;
    /* 0xA */ u8 endSfx;
    /* 0xB */ u8 customValue;
    /* 0xC */ s16 hudVisibility;
    /* 0xE */ u8 endCam;
    /* 0xF */ u8 letterboxSize;
} CutsceneEntry; // size = 0x10

// The cutscene that is playing; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/code/z_eventmgr.c.
typedef struct CutsceneManager {
    /* 0x00 */ s16 csId;
    /* 0x02 */ s16 length;
    /* 0x04 */ s16 endCsId;
    /* 0x06 */ s16 subCamId;
    /* 0x08 */ struct Actor* targetActor;
    /* 0x0C */ s32 startMethod;
    /* 0x10 */ struct PlayState* play;
    /* 0x14 */ s16 retCamId;
    /* 0x16 */ s16 isCameraStored;
} CutsceneManager; // size = 0x18

// The scene's cutscene count and list (mm's sSceneCutsceneCount and sSceneCutsceneList).
typedef struct SceneCutsceneInfo {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ CutsceneEntry* list;
} SceneCutsceneInfo;

// The global camera settings a cutscene entry's csCamId can name; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64cutscene.h, as far as it is used.
#define CS_CAM_ID_GLOBAL_WARP_PAD_ENTRANCE -16
#define CS_CAM_ID_GLOBAL_MASK_TRANSFORMATION -11
#define CS_CAM_ID_GLOBAL_REVIVE -9
#define CS_CAM_ID_GLOBAL_DEATH -8
#define CS_CAM_ID_GLOBAL_WARP_PAD_MOON -7
#define CS_CAM_ID_GLOBAL_SONG_WARP -6
#define CS_CAM_ID_GLOBAL_ITEM_SHOW -5
#define CS_CAM_ID_GLOBAL_ITEM_BOTTLE -4
#define CS_CAM_ID_GLOBAL_ITEM_OCARINA -3
#define CS_CAM_ID_GLOBAL_ITEM_GET -2

// The cutscenes the player's own actions start (PlayState.playerCsIds); from zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, include/z64cutscene.h.
typedef enum PlayerCsId {
    /*  0 */ PLAYER_CS_ID_ITEM_OCARINA,
    /*  1 */ PLAYER_CS_ID_ITEM_GET,
    /*  2 */ PLAYER_CS_ID_ITEM_BOTTLE,
    /*  3 */ PLAYER_CS_ID_ITEM_SHOW,
    /*  4 */ PLAYER_CS_ID_WARP_PAD_MOON,
    /*  5 */ PLAYER_CS_ID_MASK_TRANSFORMATION,
    /*  6 */ PLAYER_CS_ID_DEATH,
    /*  7 */ PLAYER_CS_ID_REVIVE,
    /*  8 */ PLAYER_CS_ID_SONG_WARP,
    /*  9 */ PLAYER_CS_ID_WARP_PAD_ENTRANCE,
    /* 10 */ PLAYER_CS_ID_MAX
} PlayerCsId;

// The cue type each actor-cue channel takes (z_demo.c's sCueTypeList). MM3D's has 16 channels; mm's has 10.
extern "C" u16 sCueTypeList[16]; // 0x0078AA58

#endif
