// The save data, CommonData and the save writer (docs/save.md).
#ifndef MM3D_Z3DSAVE_H
#define MM3D_Z3DSAVE_H

#include "types.h"
#include "z3Dmath.h"

#define SCENES_VISIBLE_WORDS 7

typedef struct EquipmentData {
    /* 0x00 */ uint8_t buttonItems[4][5]; // item on each button; row 0 is Link's in human form
    /* 0x14 */ uint8_t buttonSlots[4][5]; // the inventory slot each item came from
    /* 0x28 */ uint16_t swordShield;
} EquipmentData; // size = 0x2A

// mm's PermanentSceneFlags (include/z64save.h), as far as the C reads it; MM3D's entries are 0x20 bytes (mm's
// 0x1C), indexed by play->sceneNum (EnKgy's func_80B40D00).
typedef struct PermanentSceneFlags {
    /* 0x00 */ uint32_t chest;
    /* 0x04 */ uint32_t switch0;
    /* 0x08 */ uint32_t switch1;
    /* 0x0C */ uint32_t clearedRoom;
    /* 0x10 */ uint32_t collectible;
    /* 0x14 */ uint32_t unk_14; // varies by scene (mm: for dungeons, the floors visited)
    /* 0x18 */ uint32_t rooms;  // mm's rooms: a bit by room visited
    /* 0x1C */ uint32_t unk_1C; // bits tested by FUN_004e478c
} PermanentSceneFlags;          // size = 0x20

// SaveData.scheduleEvents: an event's state in the notebook (docs/ui.md "The notebook's data").
typedef struct ScheduleEventState {
    /* 0x00 */ uint8_t unk_00; // cleared by the cycle's reset
    /* 0x01 */ char unk_01[0x1];
    /* 0x02 */ uint16_t flags;      // SCHEDULE_EVENT_*
    /* 0x04 */ uint8_t unk_04[0x8]; // the numbers of its steps done, in the order they were
} ScheduleEventState;               // size = 0xC

// The notebook's alarm: play rings it on its day once the clock reaches its time.
typedef struct ScheduleAlarm {
    /* 0x0 */ uint8_t person; // SCHEDULE_ALARM_NONE when unset
    /* 0x1 */ uint8_t day;    // 1 to 3, as SaveData.day
    /* 0x2 */ uint16_t time;  // as SaveData.time, on the hour
} ScheduleAlarm;              // size = 0x4

typedef struct SaveData {
    /* 0x0000 */ uint8_t unk_0000;     // Inventory_GetBtnBItem tests it for 20
    /* 0x0001 */ uint8_t isFirstCycle; // mm's save.isFirstCycle
    /* 0x0002 */ char unk_0002[0x2];
    /* 0x0004 */ int32_t isNight;         // a word: MsgEvent_CheckDay loads it whole
    /* 0x0008 */ int32_t timeSpeedOffset; // added to R_TIME_SPEED (Environment_GetTimeSpeed)
    /* 0x000C */ int32_t day;
    /* 0x0010 */ int32_t totalDay;
    /* 0x0014 */ int32_t cutsceneIndex;    // mm's gSaveContext.save.cutsceneIndex; 0xFFF0 and up run a script
    /* 0x0018 */ uint16_t time;            // 0x4000 is 6:00, 0xC000 is 18:00
    /* 0x001A */ uint16_t jinxTimer;       // mm's gSaveContext.jinxTimer (EnElf_Init)
    /* 0x001C */ int16_t rupeeAccumulator; // mm's gSaveContext.rupeeAccumulator (Rupees_ChangeBy)
    /* 0x001E */ uint8_t playerForm;       // PLAYER_FORM_*
    /* 0x001F */ char unk_001F[0x2];
    /* 0x0021 */ uint8_t stoneSetFlag;  // the N64 game's gSaveContext.unk_1014, "stone_set_flag"
    /* 0x0022 */ uint8_t bButtonStatus; // mm's gSaveContext.bButtonStatus: BUTTON_DISABLED hides B's item
    /* 0x0023 */ uint8_t eventInf[8];   // the N64 game's gSaveContext.eventInf, "event_inf" (MsgEvent_SetEventInf)
    /* 0x002B */ char unk_002B[0xF5];
    /* 0x0120 */ uint16_t playerName[8]; // mm's saveInfo.playerData.playerName, UTF-16 here (FUN_002ed0cc)
    /* 0x0130 */ char unk_0130[0x2];
    /* 0x0132 */ int16_t healthCapacity; // 0x10 a heart
    /* 0x0134 */ int16_t health;
    /* 0x0136 */ uint8_t magicLevel; // mm's playerData.magicLevel (Item_DropCollectible)
    /* 0x0137 */ int8_t magic;       // 0x30 fills the single meter (s8 as in mm: Magic_Add loads it signed)
    /* 0x0138 */ int16_t rupees;
    /* 0x013A */ uint16_t swordHealth;        // mm's saveInfo.playerData.swordHealth
    /* 0x013C */ uint16_t tatlTimer;          // mm's saveInfo.playerData.tatlTimer (EnElf_Init)
    /* 0x013E */ uint8_t magicAcquired;       // the meter is drawn
    /* 0x013F */ uint8_t doubleMagicAcquired; // the meter is twice as long
    /* 0x0140 */ uint8_t doubleDefense;       // mm's saveInfo.playerData.doubleDefense (FUN_0021e314)
    /* 0x0141 */ char unk_0141[0x1];
    /* 0x0142 */ uint8_t owlWarpId; // mm's saveInfo.playerData.owlWarpId; 0xFF none (Sram_ActivateOwl)
    /* 0x0143 */ char unk_0143[0x1];
    /* 0x0144 */ uint16_t owlActivationFlags; // mm's saveInfo.playerData.owlActivationFlags, a bit by owl warp
    /* 0x0146 */ char unk_0146[0x4];
    /* 0x014A */ EquipmentData equipment;
    /* 0x0174 */ uint8_t items[24]; // by slot; the mask slots follow
    /* 0x018C */ uint8_t masks[24];
    /* 0x01A4 */ char unk_01A4[0xC];
    /* 0x01B0 */ uint8_t ammo[11]; // by item id (docs/hud.md)
    /* 0x01BB */ char unk_01BB[0x31];
    /* 0x01EC */ uint32_t upgrades;   // UPGRADE_WALLET_*
    /* 0x01F0 */ uint32_t questItems; // QUEST_*; bit 18: the Bombers' Notebook
    /* 0x01F4 */ uint8_t dungeonItems[10];
    /* 0x01FE */ int8_t dungeonKeys[9]; // by DUNGEON_INDEX_*; -1 none yet
    /* 0x0207 */ char unk_0207[0x1];
    /* 0x0208 */ int8_t strayFairies[10];                      // mm's inventory.strayFairies, by dungeon
    /* 0x0212 */ uint16_t dekuPlaygroundPlayerName[3][9];      // mm's saveInfo.dekuPlaygroundPlayerName, by day
    /* 0x0248 */ PermanentSceneFlags permanentSceneFlags[120]; // by scene; mm's count
    /* 0x1148 */ char unk_1148[0x60];
    /* 0x11A8 */ uint32_t dekuPlaygroundHighScores[3]; // mm's saveInfo.dekuPlaygroundHighScores, by day
    /* 0x11B4 */ uint32_t pictoFlags0;                 // PictoValidFlag 0 to 31 (Snap_CheckFlag)
    /* 0x11B8 */ uint32_t pictoFlags1;                 // PictoValidFlag 32 to 63
    /* 0x11BC */ char unk_11BC[0x2C];
    /* 0x11E8 */ uint32_t scenesVisible[SCENES_VISIBLE_WORDS]; // a scene's map in play and on the Map screen: bit
                                                               // sceneNum % 32 of word sceneNum / 32 (Tingle's maps)
    /* 0x1204 */ char unk_1204[0x4];
    /* 0x1208 */ int32_t skullTokenCount; // mm's saveInfo.skullTokenCount: Swamp's tokens high half, Oceanside's low
    /* 0x120C */ char unk_120C[0x8];
    /* 0x1214 */ uint32_t unk_EA8[2]; // mm's saveInfo.unk_EA8: [0] has a byte for each boss remains, by temple
    /* 0x121C */ char unk_121C[0xC];
    /* 0x1228 */ uint32_t highScores[7]; // mm's saveInfo.highScores; the bank's balance (EnGinkoMan_Stamp)
    /* 0x1244 */ char unk_1244[0x4];
    /* 0x1248 */ uint8_t weekEventReg[100]; // flag n is byte n / 8, bit n % 8
    /* 0x12AC */ uint8_t unk_12AC;          // MM3D's flags; func_80BE8AAC (EnBaisen) tests 0x02 to change its dialogue
    /* 0x12AD */ char unk_12AD[0x5];
    /* 0x12B2 */ uint8_t unk_12B2; // MM3D's flags; EnSyatekiMan_Town_EndGame tests 0x10
    /* 0x12B3 */ char unk_12B3[0x15];
    /* 0x12C8 */ uint8_t unk_12C8; // func_80A724B8 (EnDno) tests 0x20
    /* 0x12C9 */ char unk_12C9[0x1];
    /* 0x12CA */ uint8_t unk_12CA; // MM3D's flags; EnSyatekiMan_Town_EndGame tests 0x02
    /* 0x12CB */ uint8_t unk_12CB; // MM3D's flags; FUN_0046bedc sets 0x20
    /* 0x12CC */ uint8_t unk_12CC; // MM3D's flags; func_80BC6F14 (EnGuruguru) tests 0x20
    /* 0x12CD */ uint8_t unk_12CD; // MM3D's flags; func_80B5CD40 (EnOt) sets 0x02 after the seahorse's first talk
    /* 0x12CE */ u8 unk_12CE;      // MM3D's flags; FUN_00288528 sets 0x80
    /* 0x12CF */ u8 unk_12CF;      // EnJso_TellHint sets a bit of this, unk_12D0 or unk_12D1 for each hint but the last
    /* 0x12D0 */ u8 unk_12D0;
    /* 0x12D1 */ u8 unk_12D1; // bit 2: EnTrt_ShopkeeperGone's text id 0x84A, and EnTrt_Hello's text id 0x835
    /* 0x12D2 */ u8 unk_12D2; // bit 5: FUN_0052b980 has played its first cutscene
    /* 0x12D3 */ char unk_12D3[0x15];
    /* 0x12E8 */ uint32_t regionsVisited; // mm's saveInfo.regionsVisited, a bit for each region (FUN_00469248)
    /* 0x12EC */ char unk_12EC[0x5];
    /* 0x12F1 */ uint8_t unk_12F1; // while 0, the song list shows no notes for item 33 (FUN_005a80a0)
    /* 0x12F2 */ char unk_12F2[0x80];
    /* 0x1372 */ int8_t bombersCaughtNum; // the Bombers caught in the hide-and-seek (mm's saveInfo.bombersCaughtNum)
    /* 0x1373 */ uint8_t bombersCaughtOrder[5];   // mm's saveInfo.bombersCaughtOrder; Sram_IncrementDay clears it
    /* 0x1378 */ int8_t lotteryCodes[3][3];       // mm's saveInfo.lotteryCodes
    /* 0x1381 */ uint8_t spiderHouseMaskOrder[6]; // mm's saveInfo.spiderHouseMaskOrder: the fence's mask code
    /* 0x1387 */ int8_t bomberCode[5];            // mm's saveInfo.bomberCode
    /* 0x138C */ u8 unk_138C[0x4];                // bits for the Bombers (EnBombers_Init)
    /* 0x1390 */ int16_t horseSceneId;            // mm's saveInfo.horseData.sceneId
    /* 0x1392 */ Vec3s horsePos;                  // mm's saveInfo.horseData.pos (FUN_0039c118)
    /* 0x1398 */ int16_t horseYaw;                // mm's saveInfo.horseData.yaw
    /* 0x139A */ char unk_139A[0x146];
    /* 0x14E0 */ int8_t unk_14E0; // FUN_00370af0 takes from it, to no less than 0
    /* 0x14E1 */ char unk_14E1[0x2];
    /* 0x14E3 */ uint8_t unk_14E3; // the Ocarina screen sets bit (1 << the player's form) when it closes in play
    /* 0x14E4 */ ScheduleEventState scheduleEvents[64]; // by ScheduleEvent
    /* 0x17E4 */ char unk_17E4[0xC0];
    /* 0x18A4 */ uint16_t scheduleSteps[122]; // by ScheduleStep: SCHEDULE_STEP_*
    /* 0x1998 */ char unk_1998[0x2C];
    /* 0x19C4 */ uint16_t schedulePeople[28]; // by SchedulePerson: SCHEDULE_PERSON_*
    /* 0x19FC */ char unk_19FC[0x28];
    /* 0x1A24 */ ScheduleAlarm scheduleAlarm;
    /* 0x1A28 */ uint8_t itemGrid[4][5]; // the Items screen's cells by row and column: an inventory slot
    /* 0x1A3C */ uint8_t maskGrid[4][6]; // the Masks screen's cells by row and column
    /* 0x1A54 */ char unk_1A54[0x8];
    /* 0x1A5C */ uint16_t unk_1A5C; // a time of day FUN_001836dc counts from; mm's D_801F4E78
    /* 0x1A5E */ char unk_1A5E[0x2A];
} SaveData; // size = 0x1A88

// The final hours: from midnight of the last day, SaveData.day, until the moon falls at dawn.
#define FINAL_DAY 3
#define CLOCK_TIME_DAWN 0x4000

// SaveData.questItems: the boss remains, from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64save.h.
#define QUEST_REMAINS_ODOLWA 0
#define QUEST_REMAINS_GOHT 1
#define QUEST_REMAINS_GYORG 2
#define QUEST_REMAINS_TWINMOLD 3

// SaveData.questItems: the songs, in the song table's order from the Sonata of Awakening; the
// Song of Time is the seventh. The Goron Lullaby's intro has its own bit.
#define QUEST_SONG_FIRST 6
#define QUEST_SONG_COUNT 12
#define QUEST_SONG_LULLABY 7
#define QUEST_SONG_ELEGY 9
#define QUEST_SONG_SOARING 15
#define QUEST_SONG_LULLABY_INTRO 24
#define QUEST_PICTOGRAPH 25
#define QUEST_BOMBERS_NOTEBOOK 18
#define WEEK_EVENT_REGION_MAPS 0x23 // weekEventReg byte: bit n owns region n's map, the Map screen's loupe (docs/ui.md)
#define REGION_MAP_COUNT 6

// Where and how the player comes back into a scene (docs/save.md, "Respawn").
// mm's CycleSceneFlags (include/z64save.h): the scene flags kept until the cycle resets.
typedef struct CycleSceneFlags {
    /* 0x00 */ uint32_t chest;
    /* 0x04 */ uint32_t switch0;
    /* 0x08 */ uint32_t switch1;
    /* 0x0C */ uint32_t clearedRoom;
    /* 0x10 */ uint32_t collectible;
} CycleSceneFlags; // size = 0x14

typedef struct RespawnData {
    /* 0x00 */ float pos[3];
    /* 0x0C */ int16_t yaw;
    /* 0x0E */ int16_t playerParams; // 0x0DFF at South Clock Town's owl statue
    /* 0x10 */ uint16_t entrance;
    /* 0x12 */ uint8_t room;              // the room the scene loads first
    /* 0x13 */ uint8_t data;              // DoorAna_WaitOpen's grotto chest item and flag, for ACTOR_EN_TORCH
    /* 0x14 */ uint32_t tempSwitchFlags;  // the scene's switches[2], kept across a void respawn
    /* 0x18 */ uint32_t unk_18;           // the scene's collectible[1]
    /* 0x1C */ uint32_t tempCollectFlags; // the scene's collectible[2]
} RespawnData;                            // size = 0x20

#define RESPAWN_COUNT 8
#define RESPAWN_MODE_DOWN 0
#define RESPAWN_MODE_RETURN 1
#define RESPAWN_MODE_TOP 2
#define RESPAWN_MODE_UNK_3 3
#define AMBIENCE_ID_DISABLED 0xFF

// The camera options' choices, in the order the Options screen steps through them.
#define CAMERA_INVERT_NONE 0
#define CAMERA_INVERT_Y 1
#define CAMERA_INVERT_X 2
#define CAMERA_INVERT_BOTH 3
#define VOLUME_LOWER 0
#define VOLUME_NORMAL 1
#define VOLUME_HIGHER 2

// The timers the HUD shows (Interface_StartTimer); from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64save.h,
// as far as it is used.
#define TIMER_ID_MINIGAME_1 1
#define TIMER_ID_MOON_CRASH 3
#define TIMER_ID_MINIGAME_2 4
#define TIMER_ID_MAX 7

#define TIMER_STATE_OFF 0
#define TIMER_STATE_START 1
#define TIMER_STATE_STOP 5
#define TIMER_COUNT_DOWN 0
#define TIMER_COUNT_UP 1
#define SECONDS_TO_TIMER(seconds) ((seconds) * 100)
#define TIMER_STATE_6 6

// CommonData.sunsSongState; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64save.h.
#define SUNSSONG_INACTIVE 0
#define SUNSSONG_START 1
#define SUNSSONG_SPEED_TIME 2

// mm's MagicState (gCommonData.magicState).
#define MAGIC_STATE_IDLE 0
#define MAGIC_STATE_CONSUME_SETUP 1
#define MAGIC_STATE_CONSUME 2
#define MAGIC_STATE_METER_FLASH_1 3
#define MAGIC_STATE_METER_FLASH_2 4
#define MAGIC_STATE_RESET 5
#define MAGIC_STATE_METER_FLASH_3 6
#define MAGIC_STATE_CONSUME_LENS 7
#define MAGIC_STATE_STEP_CAPACITY 8
#define MAGIC_STATE_FILL 9
#define MAGIC_STATE_CONSUME_GORON_ZORA_SETUP 10
#define MAGIC_STATE_CONSUME_GORON_ZORA 11
#define MAGIC_STATE_CONSUME_GIANTS_MASK 12

typedef struct CommonData {
    /* 0x00000 */ char unk_00000[0x8]; // start and scene
    /* 0x00008 */ SaveData save;
    /* 0x01A90 */ char unk_01A90[0x1A88];
    /* 0x03518 */ int32_t entrance;          // the scene's entrance in play; on load, where the file starts
    /* 0x0351C */ uint16_t statueEntrance;   // where a statue save loads (docs/save.md)
    /* 0x0351E */ uint8_t statueSave;        // the file was saved at a statue: its load resumes the cycle
    /* 0x0351F */ uint8_t targetHold;        // the L-Targeting option: 1 Hold, 0 Switch (docs/ui.md "Options")
    /* 0x03520 */ uint8_t motionOff;         // the Motion Controls option: 0 is on (docs/motion.md)
    /* 0x03521 */ uint8_t circlePadPro;      // the Circle Pad Pro option: 1 Use; 0 also turns the free camera off
    /* 0x03522 */ uint8_t unk_03522;         // FUN_001b2a54 sets it with unk_03523 unless the value is 3
    /* 0x03523 */ uint8_t unk_03523;         // an option byte: FUN_001b2558 tests it for 3
    /* 0x03524 */ uint8_t firstPersonInvert; // the First-Person Camera option: CAMERA_INVERT_*
    /* 0x03525 */ char unk_03525[0x1];
    /* 0x03526 */ uint16_t unk_03526; // FUN_005b9014 fills these five from the time it is (0x5B92CC to 0x5B9350)
    /* 0x03528 */ uint8_t unk_03528;
    /* 0x03529 */ uint8_t unk_03529;
    /* 0x0352A */ uint8_t unk_0352A;
    /* 0x0352B */ uint8_t unk_0352B;
    /* 0x0352C */ uint8_t swimInvert;       // the Swimming Controls option: 1 inverts up and down
    /* 0x0352D */ uint8_t freeCameraInvert; // the Free Camera option: CAMERA_INVERT_*
    /* 0x0352E */ uint8_t volume;           // the Adjust Volume option: VOLUME_*, applied by Audio_SetVolumeSetting
    /* 0x0352F */ char unk_0352F[0x11];
    /* 0x03540 */ int8_t timerStates[TIMER_ID_MAX];      // TIMER_STATE_*, by TIMER_ID_*; mm's are u16
    /* 0x03547 */ uint8_t timerDirections[TIMER_ID_MAX]; // TIMER_COUNT_*; mm's are u16
    /* 0x0354E */ char unk_0354E[0x2];
    /* 0x03550 */ int64_t timerCurTimes[TIMER_ID_MAX]; // by TIMER_ID_*
    /* 0x03588 */ int64_t timerTimeLimits[TIMER_ID_MAX];
    /* 0x035C0 */ int64_t timerStartOsTimes[TIMER_ID_MAX]; // mm's
    /* 0x035F8 */ int64_t timerStopTimes[TIMER_ID_MAX];
    /* 0x03630 */ int64_t timerPausedOsTimes[TIMER_ID_MAX]; // mm's, as is timerStopTimes
    /* 0x03668 */ int16_t timerX[TIMER_ID_MAX];
    /* 0x03676 */ int16_t timerY[TIMER_ID_MAX];
    /* 0x03684 */ int16_t magicState; // MAGIC_STATE_*; this and the next six are mm's, in mm's order
    /* 0x03686 */ int16_t isMagicRequested;
    /* 0x03688 */ int16_t magicFlag;
    /* 0x0368A */ int16_t magicCapacity;
    /* 0x0368C */ int16_t magicFillTarget;
    /* 0x0368E */ int16_t magicToConsume;
    /* 0x03690 */ int16_t magicToAdd;
    /* 0x03692 */ int16_t unk_03692;            // FUN_003be418 sets it to 320
    /* 0x03694 */ uint16_t sunsSongState;       // SUNSSONG_*: the N64 game's gSaveContext.sunsSongState
    /* 0x03696 */ uint16_t minigameStatus;      // mm's gSaveContext.minigameStatus: 1 is active (func_808305BC)
    /* 0x03698 */ uint16_t minigameScore;       // mm's gSaveContext.minigameScore
    /* 0x0369A */ uint16_t minigameHiddenScore; // mm's gSaveContext.minigameHiddenScore (EnTruMt, 0x2B29CC)
    /* 0x0369C */ int16_t powderKegTimer;       // mm's gSaveContext.powderKegTimer (EnBom_Init, EnBom_Destroy)
    /* 0x0369E */ uint16_t nextCutsceneIndex;   // the N64 game's gSaveContext.nextCutsceneIndex (DmTag)
    /* 0x036A0 */ uint16_t unk_036A0;
    /* 0x036A2 */ uint16_t unk_036A2;           // EnTest4 writes it with save.time
    /* 0x036A4 */ uint8_t masksGivenOnMoon[27]; // mm's gSaveContext.masksGivenOnMoon, 3 bytes a child
    /* 0x036BF */ char unk_036BF[0x1];
    /* 0x036C0 */ uint8_t screenScaleFlag; // mm's gSaveContext.screenScaleFlag
    /* 0x036C1 */ char unk_036C1[0x3];
    /* 0x036C4 */ float screenScale; // mm's gSaveContext.screenScale
    /* 0x036C8 */ char unk_036C8[0xFF50];
    /* 0x13618 */ int16_t fileNum; // mm's gSaveContext.fileNum: which save<n>.bin SaveFile_StartWrite writes
    /* 0x1361A */ char unk_1361A[0x2];
    /* 0x1361C */ int32_t setup;       // 1 on the title screen, 0 in play
    /* 0x13620 */ int32_t sceneLayer;  // the N64 game's gSaveContext.sceneLayer
    /* 0x13624 */ int32_t respawnFlag; // n > 0: the next scene load starts from respawn[n - 1], then it is 0
    /* 0x13628 */ RespawnData respawn[RESPAWN_COUNT];
    /* 0x13728 */ char unk_13728[0xC];
    /* 0x13734 */ uint8_t envHazardTextTriggerFlags; // mm's gSaveContext field of this name
    /* 0x13735 */ char unk_13735[0x3];
    /* 0x13738 */ uint32_t seqId;          // the N64 game's gSaveContext.seqId (a u8)
    /* 0x1373C */ uint32_t ambienceId;     // the N64 game's gSaveContext.ambienceId (a u8)
    /* 0x13740 */ uint8_t buttonStatus[9]; // by EQUIP_BUTTON_*: BUTTON_ENABLED or BUTTON_DISABLED, set every frame
    /* 0x13749 */ uint8_t hudVisibilityForceButtonAlphasByStatus; // mm's gSaveContext field of this name
    /* 0x1374A */ uint16_t nextHudVisibility;                     // set for a frame when the HUD is asked to change
    /* 0x1374C */ uint16_t hudVisibility;                         // HUD_VISIBILITY_*
    /* 0x1374E */ uint16_t hudVisibilityTimer;
    /* 0x13750 */ uint16_t unk_13750;
    /* 0x13752 */ uint16_t mapIndex;                // mm's gSaveContext.mapIndex
    /* 0x13754 */ uint16_t dungeonSceneSharedIndex; // mm's gSaveContext.dungeonSceneSharedIndex: strayFairies' index
    /* 0x13756 */ char unk_13756[0x2];
    /* 0x13758 */ uint32_t unk_13758;
    /* 0x1375C */ uint8_t cutsceneTransitionControl; // mm's gSaveContext.cutsceneTransitionControl
    /* 0x1375D */ uint8_t cutsceneTrigger;           // the N64 game's gSaveContext.cutsceneTrigger (Cutscene_IsPlaying)
    /* 0x1375E */ char unk_1375E[0x2];
    /* 0x13760 */ uint16_t unk_13760;
    /* 0x13762 */ uint8_t unk_13762;
    /* 0x13763 */ uint8_t nextTransitionType;           // the N64 game's gSaveContext.nextTransitionType (DmTag)
    /* 0x13764 */ CycleSceneFlags cycleSceneFlags[120]; // by scene; mm's gSaveContext.cycleSceneFlags
    /* 0x140C4 */ char unk_140C4[0x8];
    /* 0x140CC */ int32_t unk_140CC;
    /* 0x140D0 */ int32_t unk_140D0;
    /* 0x140D4 */ int16_t unk_140D4;
    /* 0x140D6 */ uint8_t unk_140D6;
    /* 0x140D7 */ char unk_140D7[0x1];
    /* 0x140D8 */ Vec3f unk_140D8; // a powder keg's position (EnBom_Destroy)
    /* 0x140E4 */ Vec3s unk_140E4; // its shape.rot (EnBom_Init reads it back)
    /* 0x140EA */ char unk_140EA[0x6];
    /* 0x140F0 */ uint8_t unk_140F0; // set by EnBom_Destroy, tested by EnBom_Init
    /* 0x140F1 */ char unk_140F1[0x3];
    /* 0x140F4 */ uint16_t unk_140F4; // Interface_UpdateButtonAlphasByStatus: B's alpha is 32 times this, up to 255,
    /* 0x140F6 */ uint8_t unk_140F6;  // while this isn't 0
    /* 0x140F7 */ char unk_140F7[0x1];
} CommonData; // size = 0x140F8

// Writes a built file to save<n>.bin as a job; SaveFile_UpdateWrite frees the job once done.
typedef struct SaveWriter {
    /* 0x00 */ struct Unk639D78* job;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ CommonData* buffer; // the file's 0x13618 bytes
    /* 0x0C */ char unk_0C[0x4];
    /* 0x10 */ int16_t state; // SAVE_WRITER_*
    /* 0x12 */ char unk_12[0x2];
} SaveWriter; // size = 0x14

#define SAVE_FILE_SIZE 0x13618
#define SAVE_WRITER_IDLE 0
#define SAVE_WRITER_WRITING 2

// The state of the Gorman horse race, as weekEventReg 92 holds it; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64save.h.
typedef enum WeekEventRegHorseRaceState {
    /* 0 */ WEEKEVENTREG_HORSE_RACE_STATE_END,
    /* 1 */ WEEKEVENTREG_HORSE_RACE_STATE_START,
    /* 2 */ WEEKEVENTREG_HORSE_RACE_STATE_2,
    /* 3 */ WEEKEVENTREG_HORSE_RACE_STATE_3,
    /* 4 */ WEEKEVENTREG_HORSE_RACE_STATE_4
} WeekEventRegHorseRaceState;

// The time of day (SaveData.time) and the day (SaveData.day); from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64save.h, without the
// `(void)0,` it reads the time through.
#define CURRENT_TIME (gCommonData.save.time)
#define CURRENT_DAY (gCommonData.save.day % 5)

// SaveData.highScores; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64save.h.
#define HS_BANK_RUPEES 0
#define HIGH_SCORE(type) (gCommonData.save.highScores[(type)])
#define HS_GET_BANK_RUPEES() (HIGH_SCORE(HS_BANK_RUPEES) & 0xFFFF)
#define HS_BOAT_ARCHERY 3
#define HS_HORSE_BACK_BALLOON 4
#define HS_LOTTERY_GUESS 5
#define HS_SHOOTING_GALLERY 6
#define HS_GET_BOAT_ARCHERY_HIGH_SCORE() ((HIGH_SCORE(HS_BOAT_ARCHERY) & 0xFFFF0000) >> 0x10)
#define HS_SET_BOAT_ARCHERY_HIGH_SCORE(score) \
    (HIGH_SCORE(HS_BOAT_ARCHERY) = ((HIGH_SCORE(HS_BOAT_ARCHERY) & 0xFFFF) | ((u16)(score) << 0x10)))
#define HS_GET_HORSE_BACK_BALLOON_TIME() ((s32)HIGH_SCORE(HS_HORSE_BACK_BALLOON))
#define HS_GET_TOWN_SHOOTING_GALLERY_HIGH_SCORE() ((s32)(HIGH_SCORE(HS_SHOOTING_GALLERY) & 0xFFFF))
// MM3D masks the score (0x413508) where mm casts it to u16
#define HS_SET_TOWN_SHOOTING_GALLERY_HIGH_SCORE(score) \
    (HIGH_SCORE(HS_SHOOTING_GALLERY) = (HIGH_SCORE(HS_SHOOTING_GALLERY) & 0xFFFF0000) | ((score) & 0xFFFF))
// MM3D shifts the score as it is (0x415394); mm's cast to u16 would load it again
#define HS_SET_SWAMP_SHOOTING_GALLERY_HIGH_SCORE(score) \
    (HIGH_SCORE(HS_SHOOTING_GALLERY) = (HIGH_SCORE(HS_SHOOTING_GALLERY) & 0xFFFF) | ((score) << 0x10))
#define HS_GET_SWAMP_SHOOTING_GALLERY_HIGH_SCORE() ((s32)((HIGH_SCORE(HS_SHOOTING_GALLERY) & 0xFFFF0000) >> 0x10))

// SaveData.weekEventReg's flags, packed as (byte << 8) | mask, and the player's form; from zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, include/z64save.h, without the `(void)0,` they read through.
#define PACK_WEEKEVENTREG_FLAG(index, mask) (((index) << 8) | (mask))
#define WEEKEVENTREG(index) (gCommonData.save.weekEventReg[(index)])
#define GET_WEEKEVENTREG(index) (WEEKEVENTREG(index))
#define CHECK_WEEKEVENTREG(flag) (WEEKEVENTREG((flag) >> 8) & ((flag) & 0xFF))
#define SET_WEEKEVENTREG(flag) (WEEKEVENTREG((flag) >> 8) = GET_WEEKEVENTREG((flag) >> 8) | ((flag) & 0xFF))
#define CLEAR_WEEKEVENTREG(flag) (WEEKEVENTREG((flag) >> 8) = GET_WEEKEVENTREG((flag) >> 8) & (u8) ~((flag) & 0xFF))
#define CHECK_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] & (1 << ((flag) & 0xF)))
#define WEEKEVENTREG_59_04 PACK_WEEKEVENTREG_FLAG(59, 0x04)
#define WEEKEVENTREG_RECEIVED_TOWN_SHOOTING_GALLERY_QUIVER_UPGRADE PACK_WEEKEVENTREG_FLAG(59, 0x20)
#define WEEKEVENTREG_60_02 PACK_WEEKEVENTREG_FLAG(60, 0x02)
#define WEEKEVENTREG_38_40 PACK_WEEKEVENTREG_FLAG(38, 0x40)
#define WEEKEVENTREG_37_08 PACK_WEEKEVENTREG_FLAG(37, 0x08)
#define WEEKEVENTREG_37_10 PACK_WEEKEVENTREG_FLAG(37, 0x10)
#define WEEKEVENTREG_09_80 PACK_WEEKEVENTREG_FLAG(9, 0x80)
#define WEEKEVENTREG_COUPLES_MASK_CUTSCENE_FINISHED PACK_WEEKEVENTREG_FLAG(51, 0x40)
#define WEEKEVENTREG_08_80 PACK_WEEKEVENTREG_FLAG(8, 0x80)
#define WEEKEVENTREG_08_01 PACK_WEEKEVENTREG_FLAG(8, 0x01)
#define WEEKEVENTREG_RECEIVED_DOGGY_RACETRACK_HEART_PIECE PACK_WEEKEVENTREG_FLAG(8, 0x20)
#define WEEKEVENTREG_31_80 PACK_WEEKEVENTREG_FLAG(31, 0x80)
#define WEEKEVENTREG_22_10 PACK_WEEKEVENTREG_FLAG(22, 0x10)
#define WEEKEVENTREG_22_20 PACK_WEEKEVENTREG_FLAG(22, 0x20)
#define WEEKEVENTREG_CALMED_GORON_ELDERS_SON PACK_WEEKEVENTREG_FLAG(22, 0x04)
#define WEEKEVENTREG_22_40 PACK_WEEKEVENTREG_FLAG(22, 0x40)
#define WEEKEVENTREG_RECEIVED_HONEY_AND_DARLING_HEART_PIECE PACK_WEEKEVENTREG_FLAG(22, 0x80)
#define WEEKEVENTREG_KAFEI_ENTRUSTED_LINK PACK_WEEKEVENTREG_FLAG(51, 0x08)
#define WEEKEVENTREG_HIT_LAUNDRY_POOL_BELL PACK_WEEKEVENTREG_FLAG(51, 0x04)
#define WEEKEVENTREG_12_01 PACK_WEEKEVENTREG_FLAG(12, 0x01)
#define WEEKEVENTREG_12_02 PACK_WEEKEVENTREG_FLAG(12, 0x02)
#define WEEKEVENTREG_SAVED_KOUME PACK_WEEKEVENTREG_FLAG(12, 0x08)
#define WEEKEVENTREG_CLEARED_WOODFALL_TEMPLE PACK_WEEKEVENTREG_FLAG(20, 0x02)
#define WEEKEVENTREG_RECEIVED_GREAT_SPIN_ATTACK PACK_WEEKEVENTREG_FLAG(23, 0x02)
#define WEEKEVENTREG_RECEIVED_KOTAKE_BOTTLE PACK_WEEKEVENTREG_FLAG(12, 0x10)
#define WEEKEVENTREG_TALKED_KOUME_INJURED PACK_WEEKEVENTREG_FLAG(16, 0x10)
#define WEEKEVENTREG_TALKED_KOUME_KIOSK_EMPTY PACK_WEEKEVENTREG_FLAG(17, 0x01)
#define WEEKEVENTREG_RECEIVED_RED_POTION_FOR_KOUME PACK_WEEKEVENTREG_FLAG(84, 0x40)
#define WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_WOODS PACK_WEEKEVENTREG_FLAG(85, 0x10)
#define WEEKEVENTREG_13_04 PACK_WEEKEVENTREG_FLAG(13, 0x04)
#define WEEKEVENTREG_13_08 PACK_WEEKEVENTREG_FLAG(13, 0x08)
#define WEEKEVENTREG_13_10 PACK_WEEKEVENTREG_FLAG(13, 0x10)
#define WEEKEVENTREG_TALKED_ZORA_SHOPKEEPER_AS_HUMAN PACK_WEEKEVENTREG_FLAG(57, 0x10)
#define WEEKEVENTREG_TALKED_ZORA_SHOPKEEPER_AS_DEKU PACK_WEEKEVENTREG_FLAG(57, 0x20)
#define WEEKEVENTREG_TALKED_ZORA_SHOPKEEPER_AS_GORON PACK_WEEKEVENTREG_FLAG(57, 0x40)
#define WEEKEVENTREG_TALKED_ZORA_SHOPKEEPER_AS_ZORA PACK_WEEKEVENTREG_FLAG(57, 0x80)
#define WEEKEVENTREG_TALKED_GORON_SHOPKEEPER_AS_NON_GORON PACK_WEEKEVENTREG_FLAG(58, 0x04)
#define WEEKEVENTREG_TALKED_GORON_SHOPKEEPER_AS_GORON PACK_WEEKEVENTREG_FLAG(58, 0x08)
#define WEEKEVENTREG_TALKED_GORON_SHOPKEEPER_SPRING_AS_NON_GORON PACK_WEEKEVENTREG_FLAG(58, 0x10)
#define WEEKEVENTREG_TALKED_GORON_SHOPKEEPER_SPRING_AS_GORON PACK_WEEKEVENTREG_FLAG(58, 0x20)
#define WEEKEVENTREG_14_01 PACK_WEEKEVENTREG_FLAG(14, 0x01)
#define WEEKEVENTREG_IKANA_SPRING_RESTORED PACK_WEEKEVENTREG_FLAG(14, 0x04)
#define WEEKEVENTREG_19_04 PACK_WEEKEVENTREG_FLAG(19, 0x04)
#define WEEKEVENTREG_19_08 PACK_WEEKEVENTREG_FLAG(19, 0x08)
#define WEEKEVENTREG_19_10 PACK_WEEKEVENTREG_FLAG(19, 0x10)
#define WEEKEVENTREG_19_20 PACK_WEEKEVENTREG_FLAG(19, 0x20)
#define WEEKEVENTREG_19_40 PACK_WEEKEVENTREG_FLAG(19, 0x40)
#define WEEKEVENTREG_20_20 PACK_WEEKEVENTREG_FLAG(20, 0x20)
#define WEEKEVENTREG_20_40 PACK_WEEKEVENTREG_FLAG(20, 0x40)
#define WEEKEVENTREG_23_04 PACK_WEEKEVENTREG_FLAG(23, 0x04)
#define WEEKEVENTREG_23_08 PACK_WEEKEVENTREG_FLAG(23, 0x08)
#define WEEKEVENTREG_23_10 PACK_WEEKEVENTREG_FLAG(23, 0x10)
#define WEEKEVENTREG_23_80 PACK_WEEKEVENTREG_FLAG(23, 0x80)
#define WEEKEVENTREG_24_04 PACK_WEEKEVENTREG_FLAG(24, 0x04)
#define WEEKEVENTREG_24_10 PACK_WEEKEVENTREG_FLAG(24, 0x10)
#define WEEKEVENTREG_24_20 PACK_WEEKEVENTREG_FLAG(24, 0x20)
#define WEEKEVENTREG_25_01 PACK_WEEKEVENTREG_FLAG(25, 0x01)
#define WEEKEVENTREG_25_02 PACK_WEEKEVENTREG_FLAG(25, 0x02)
#define WEEKEVENTREG_25_04 PACK_WEEKEVENTREG_FLAG(25, 0x04)
#define WEEKEVENTREG_TALKED_FISHERMAN_AS_ZORA PACK_WEEKEVENTREG_FLAG(25, 0x80)
#define WEEKEVENTREG_TALKED_FISHERMAN_AS_HUMAN PACK_WEEKEVENTREG_FLAG(26, 0x01)
#define WEEKEVENTREG_26_02 PACK_WEEKEVENTREG_FLAG(26, 0x02) // MM3D's: EnTsn_Fisherman_Idle's hookshot text (0x1075)
#define WEEKEVENTREG_RECEIVED_SEAHORSE PACK_WEEKEVENTREG_FLAG(26, 0x08)
#define WEEKEVENTREG_35_10 PACK_WEEKEVENTREG_FLAG(35, 0x10)
#define WEEKEVENTREG_28_40 PACK_WEEKEVENTREG_FLAG(28, 0x40)
#define WEEKEVENTREG_28_80 PACK_WEEKEVENTREG_FLAG(28, 0x80)
#define WEEKEVENTREG_29_20 PACK_WEEKEVENTREG_FLAG(29, 0x20)
#define WEEKEVENTREG_29_80 PACK_WEEKEVENTREG_FLAG(29, 0x80)
#define WEEKEVENTREG_30_02 PACK_WEEKEVENTREG_FLAG(30, 0x02)
#define WEEKEVENTREG_38_08 PACK_WEEKEVENTREG_FLAG(38, 0x08)
#define WEEKEVENTREG_31_10 PACK_WEEKEVENTREG_FLAG(31, 0x10)
#define WEEKEVENTREG_41_20 PACK_WEEKEVENTREG_FLAG(41, 0x20)
#define WEEKEVENTREG_HELPED_GORMAN_DAY_1 PACK_WEEKEVENTREG_FLAG(50, 0x01)
#define WEEKEVENTREG_PROMISED_MIDNIGHT_MEETING PACK_WEEKEVENTREG_FLAG(50, 0x08)
#define WEEKEVENTREG_HELPED_GORMAN_DAY_2 PACK_WEEKEVENTREG_FLAG(51, 0x80)
#define WEEKEVENTREG_ESCORTED_CREMIA PACK_WEEKEVENTREG_FLAG(52, 0x01)
#define WEEKEVENTREG_52_02 PACK_WEEKEVENTREG_FLAG(52, 0x02)
#define WEEKEVENTREG_RECEIVED_BUSINESS_SCRUB_HEART_PIECE PACK_WEEKEVENTREG_FLAG(53, 0x02)
#define WEEKEVENTREG_52_40 PACK_WEEKEVENTREG_FLAG(52, 0x40)
#define WEEKEVENTREG_52_80 PACK_WEEKEVENTREG_FLAG(52, 0x80)
#define WEEKEVENTREG_GAVE_KOTAKE_MUSHROOM PACK_WEEKEVENTREG_FLAG(53, 0x08)
#define WEEKEVENTREG_RECEIVED_FREE_BLUE_POTION PACK_WEEKEVENTREG_FLAG(53, 0x10)
#define WEEKEVENTREG_PLAYED_WIND_FISH_AS_HUMAN PACK_WEEKEVENTREG_FLAG(56, 0x10)
#define WEEKEVENTREG_PLAYED_WIND_FISH_AS_DEKU PACK_WEEKEVENTREG_FLAG(56, 0x20)
#define WEEKEVENTREG_PLAYED_WIND_FISH_AS_ZORA PACK_WEEKEVENTREG_FLAG(56, 0x40)
#define WEEKEVENTREG_PLAYED_WIND_FISH_AS_GORON PACK_WEEKEVENTREG_FLAG(56, 0x80)
#define WEEKEVENTREG_RECEIVED_MARINE_RESEARCH_LAB_FISH_HEART_PIECE PACK_WEEKEVENTREG_FLAG(56, 0x02)
#define WEEKEVENTREG_CAN_USE_CURIOSITY_SHOP_PEEPHOLE PACK_WEEKEVENTREG_FLAG(64, 0x20)
#define WEEKEVENTREG_51_10 PACK_WEEKEVENTREG_FLAG(51, 0x10)
#define WEEKEVENTREG_ESCAPED_SAKONS_HIDEOUT PACK_WEEKEVENTREG_FLAG(51, 0x20)
#define WEEKEVENTREG_13_01 PACK_WEEKEVENTREG_FLAG(13, 0x01)
#define WEEKEVENTREG_20_80 PACK_WEEKEVENTREG_FLAG(20, 0x80)
#define WEEKEVENTREG_21_01 PACK_WEEKEVENTREG_FLAG(21, 0x01)
#define WEEKEVENTREG_24_80 PACK_WEEKEVENTREG_FLAG(24, 0x80)
#define WEEKEVENTREG_75_02 PACK_WEEKEVENTREG_FLAG(75, 0x02)
#define WEEKEVENTREG_83_02 PACK_WEEKEVENTREG_FLAG(83, 0x02)
#define WEEKEVENTREG_83_10 PACK_WEEKEVENTREG_FLAG(83, 0x10)
#define WEEKEVENTREG_73_10 PACK_WEEKEVENTREG_FLAG(73, 0x10)
#define WEEKEVENTREG_73_20 PACK_WEEKEVENTREG_FLAG(73, 0x20)
#define WEEKEVENTREG_85_02 PACK_WEEKEVENTREG_FLAG(85, 0x02)
#define CLEAR_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] &= (u8) ~(1 << ((flag) & 0xF)))
#define EVENTINF_17 0x17 // mm's
#define EVENTINF_35 0x35
#define EVENTINF_36 0x36
#define EVENTINF_37 0x37
#define EVENTINF_40 0x40
#define EVENTINF_41 0x41
#define MINIGAME_STATE_COUNTDOWN_SETUP_3 1
#define PICTO_BOX_STATE_SETUP_PHOTO 2
#define SET_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] |= (1 << ((flag) & 0xF)))
#define WEEKEVENTREG_23_20 PACK_WEEKEVENTREG_FLAG(23, 0x20)
#define WEEKEVENTREG_85_40 PACK_WEEKEVENTREG_FLAG(85, 0x40)
#define WEEKEVENTREG_83_20 PACK_WEEKEVENTREG_FLAG(83, 0x20)
#define WEEKEVENTREG_83_40 PACK_WEEKEVENTREG_FLAG(83, 0x40)
#define WEEKEVENTREG_83_80 PACK_WEEKEVENTREG_FLAG(83, 0x80)
#define WEEKEVENTREG_78_01 PACK_WEEKEVENTREG_FLAG(78, 0x01)
#define WEEKEVENTREG_84_01 PACK_WEEKEVENTREG_FLAG(84, 0x01)
#define WEEKEVENTREG_84_02 PACK_WEEKEVENTREG_FLAG(84, 0x02)
#define WEEKEVENTREG_84_04 PACK_WEEKEVENTREG_FLAG(84, 0x04)
#define WEEKEVENTREG_84_08 PACK_WEEKEVENTREG_FLAG(84, 0x08)
#define WEEKEVENTREG_61_04 PACK_WEEKEVENTREG_FLAG(61, 0x04)
#define WEEKEVENTREG_61_40 PACK_WEEKEVENTREG_FLAG(61, 0x40)
#define WEEKEVENTREG_40_01 PACK_WEEKEVENTREG_FLAG(40, 0x01)
#define WEEKEVENTREG_40_02 PACK_WEEKEVENTREG_FLAG(40, 0x02)
#define WEEKEVENTREG_40_04 PACK_WEEKEVENTREG_FLAG(40, 0x04)
#define WEEKEVENTREG_40_40 PACK_WEEKEVENTREG_FLAG(40, 0x40)
#define WEEKEVENTREG_40_80 PACK_WEEKEVENTREG_FLAG(40, 0x80)
#define WEEKEVENTREG_41_01 PACK_WEEKEVENTREG_FLAG(41, 0x01)
#define WEEKEVENTREG_41_02 PACK_WEEKEVENTREG_FLAG(41, 0x02)
#define WEEKEVENTREG_41_04 PACK_WEEKEVENTREG_FLAG(41, 0x04)
#define WEEKEVENTREG_RECEIVED_GORON_RACE_BOTTLE PACK_WEEKEVENTREG_FLAG(41, 0x08)
#define WEEKEVENTREG_62_02 PACK_WEEKEVENTREG_FLAG(62, 0x02)
#define WEEKEVENTREG_75_40 PACK_WEEKEVENTREG_FLAG(75, 0x40)
#define WEEKEVENTREG_TALKED_MAYOR_NIGHT_3 PACK_WEEKEVENTREG_FLAG(60, 0x40)
#define WEEKEVENTREG_76_01 PACK_WEEKEVENTREG_FLAG(76, 0x01)
#define WEEKEVENTREG_76_02 PACK_WEEKEVENTREG_FLAG(76, 0x02)
#define WEEKEVENTREG_76_04 PACK_WEEKEVENTREG_FLAG(76, 0x04)
#define WEEKEVENTREG_76_08 PACK_WEEKEVENTREG_FLAG(76, 0x08)
#define WEEKEVENTREG_76_10 PACK_WEEKEVENTREG_FLAG(76, 0x10)
#define WEEKEVENTREG_20_04 PACK_WEEKEVENTREG_FLAG(20, 0x04)
#define WEEKEVENTREG_20_08 PACK_WEEKEVENTREG_FLAG(20, 0x08)
#define WEEKEVENTREG_20_10 PACK_WEEKEVENTREG_FLAG(20, 0x10)
#define WEEKEVENTREG_91_10 PACK_WEEKEVENTREG_FLAG(91, 0x10)
#define WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_3 PACK_WEEKEVENTREG_FLAG(14, 0x40)
#define WEEKEVENTREG_81_10 PACK_WEEKEVENTREG_FLAG(81, 0x10)
#define WEEKEVENTREG_81_20 PACK_WEEKEVENTREG_FLAG(81, 0x20)
#define WEEKEVENTREG_81_40 PACK_WEEKEVENTREG_FLAG(81, 0x40)
#define WEEKEVENTREG_81_80 PACK_WEEKEVENTREG_FLAG(81, 0x80)
#define WEEKEVENTREG_82_01 PACK_WEEKEVENTREG_FLAG(82, 0x01)
#define WEEKEVENTREG_82_02 PACK_WEEKEVENTREG_FLAG(82, 0x02)
#define WEEKEVENTREG_62_10 PACK_WEEKEVENTREG_FLAG(62, 0x10)
#define WEEKEVENTREG_KICKOUT_WAIT PACK_WEEKEVENTREG_FLAG(63, 0x01)
#define WEEKEVENTREG_86_01 PACK_WEEKEVENTREG_FLAG(86, 0x01)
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
#define WEEKEVENTREG_55_02 PACK_WEEKEVENTREG_FLAG(55, 0x02)
#define WEEKEVENTREG_85_80 PACK_WEEKEVENTREG_FLAG(85, 0x80)
#define WEEKEVENTREG_89_08 PACK_WEEKEVENTREG_FLAG(89, 0x08)
#define WEEKEVENTREG_89_40 PACK_WEEKEVENTREG_FLAG(89, 0x40)
#define WEEKEVENTREG_90_01 PACK_WEEKEVENTREG_FLAG(90, 0x01)
#define WEEKEVENTREG_POSTMAN_RECEIVED_LETTER_TO_KAFEI PACK_WEEKEVENTREG_FLAG(90, 0x08)
#define WEEKEVENTREG_60_04 PACK_WEEKEVENTREG_FLAG(60, 0x04)
#define EVENTINF_GET_7_E0 ((gCommonData.save.eventInf[7] & 0xE0) >> 5)
#define EVENTINF_SET_7_E0(day, temp)                   \
    (temp) = gCommonData.save.eventInf[7] & (u8)~0xE0; \
    (temp) |= (u8)((day) << 5);                        \
    gCommonData.save.eventInf[7] = (temp)
#define WEEKEVENTREG_KICKOUT_TIME_PASSED PACK_WEEKEVENTREG_FLAG(63, 0x02)
#define WEEKEVENTREG_62_20 PACK_WEEKEVENTREG_FLAG(62, 0x20)
#define WEEKEVENTREG_62_40 PACK_WEEKEVENTREG_FLAG(62, 0x40)
#define WEEKEVENTREG_63_08 PACK_WEEKEVENTREG_FLAG(63, 0x08)
#define WEEKEVENTREG_63_10 PACK_WEEKEVENTREG_FLAG(63, 0x10)
#define WEEKEVENTREG_RESOLVED_MAYOR_MEETING PACK_WEEKEVENTREG_FLAG(63, 0x80)
#define WEEKEVENTREG_64_02 PACK_WEEKEVENTREG_FLAG(64, 0x02)
#define WEEKEVENTREG_64_04 PACK_WEEKEVENTREG_FLAG(64, 0x04)
#define WEEKEVENTREG_64_40 PACK_WEEKEVENTREG_FLAG(64, 0x40)
#define WEEKEVENTREG_84_10 PACK_WEEKEVENTREG_FLAG(84, 0x10)
#define WEEKEVENTREG_74_20 PACK_WEEKEVENTREG_FLAG(74, 0x20)
#define WEEKEVENTREG_74_40 PACK_WEEKEVENTREG_FLAG(74, 0x40)
#define WEEKEVENTREG_74_80 PACK_WEEKEVENTREG_FLAG(74, 0x80)
#define WEEKEVENTREG_77_80 PACK_WEEKEVENTREG_FLAG(77, 0x80)
#define WEEKEVENTREG_RECEIVED_POSTMAN_COUNTING_GAME_HEART_PIECE PACK_WEEKEVENTREG_FLAG(77, 0x01)
#define WEEKEVENTREG_81_01 PACK_WEEKEVENTREG_FLAG(81, 0x01)
#define WEEKEVENTREG_81_04 PACK_WEEKEVENTREG_FLAG(81, 0x04)
#define WEEKEVENTREG_84_20 PACK_WEEKEVENTREG_FLAG(84, 0x20)
#define WEEKEVENTREG_DEFENDED_AGAINST_ALIENS PACK_WEEKEVENTREG_FLAG(22, 0x01)
#define WEEKEVENTREG_89_20 PACK_WEEKEVENTREG_FLAG(89, 0x20)
#define WEEKEVENTREG_90_02 PACK_WEEKEVENTREG_FLAG(90, 0x02)
#define WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE PACK_WEEKEVENTREG_FLAG(55, 0x80)
#define WEEKEVENTREG_CLEARED_STONE_TOWER_TEMPLE PACK_WEEKEVENTREG_FLAG(52, 0x20)
#define WEEKEVENTREG_RECEIVED_ROOM_KEY PACK_WEEKEVENTREG_FLAG(75, 0x10)
#define WEEKEVENTREG_75_20 PACK_WEEKEVENTREG_FLAG(75, 0x20)
#define WEEKEVENTREG_61_02 PACK_WEEKEVENTREG_FLAG(61, 0x02)
#define WEEKEVENTREG_58_80 PACK_WEEKEVENTREG_FLAG(58, 0x80)
#define WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE PACK_WEEKEVENTREG_FLAG(33, 0x80)
#define WEEKEVENTREG_33_10 PACK_WEEKEVENTREG_FLAG(33, 0x10)
#define WEEKEVENTREG_33_20 PACK_WEEKEVENTREG_FLAG(33, 0x20)
#define WEEKEVENTREG_33_40 PACK_WEEKEVENTREG_FLAG(33, 0x40)
#define WEEKEVENTREG_ENTERED_WOODFALL_TEMPLE_PRISON PACK_WEEKEVENTREG_FLAG(7, 0x80)
#define WEEKEVENTREG_12_40 PACK_WEEKEVENTREG_FLAG(12, 0x40)
#define WEEKEVENTREG_17_04 PACK_WEEKEVENTREG_FLAG(17, 0x04)
#define WEEKEVENTREG_RECEIVED_LAND_TITLE_DEED PACK_WEEKEVENTREG_FLAG(17, 0x80)
#define WEEKEVENTREG_83_04 PACK_WEEKEVENTREG_FLAG(83, 0x04)
#define WEEKEVENTREG_84_80 PACK_WEEKEVENTREG_FLAG(84, 0x80)
#define WEEKEVENTREG_65_80 PACK_WEEKEVENTREG_FLAG(65, 0x80)
#define WEEKEVENTREG_65_40 PACK_WEEKEVENTREG_FLAG(65, 0x40)
#define WEEKEVENTREG_65_20 PACK_WEEKEVENTREG_FLAG(65, 0x20)
#define WEEKEVENTREG_PROMISED_TO_HELP_WITH_ALIENS PACK_WEEKEVENTREG_FLAG(21, 0x20)
#define WEEKEVENTREG_59_01 PACK_WEEKEVENTREG_FLAG(59, 0x01)
#define WEEKEVENTREG_59_02 PACK_WEEKEVENTREG_FLAG(59, 0x02)
#define WEEKEVENTREG_CLOCK_TOWER_OPENED PACK_WEEKEVENTREG_FLAG(8, 0x40)
#define WEEKEVENTREG_82_04 PACK_WEEKEVENTREG_FLAG(82, 0x04)
#define WEEKEVENTREG_81_02 PACK_WEEKEVENTREG_FLAG(81, 0x02)
#define WEEKEVENTREG_93_02 PACK_WEEKEVENTREG_FLAG(93, 0x02)
// EnJgameTsn_GiveReward sets this once the jumping game's heart piece has been given.
#define WEEKEVENTREG_RECEIVED_FISHERMANS_JUMPING_GAME_HEART_PIECE PACK_WEEKEVENTREG_FLAG(82, 0x10)
#define WEEKEVENTREG_OCEANSIDE_SPIDER_HOUSE_COLLECTED_REWARD PACK_WEEKEVENTREG_FLAG(13, 0x80)
#define WEEKEVENTREG_TALKED_SWAMP_SPIDER_HOUSE_MAN PACK_WEEKEVENTREG_FLAG(34, 0x08)
#define WEEKEVENTREG_RECEIVED_MASK_OF_TRUTH PACK_WEEKEVENTREG_FLAG(34, 0x40)
#define WEEKEVENTREG_34_02 PACK_WEEKEVENTREG_FLAG(34, 0x02)
#define WEEKEVENTREG_34_10 PACK_WEEKEVENTREG_FLAG(34, 0x10)
#define WEEKEVENTREG_34_20 PACK_WEEKEVENTREG_FLAG(34, 0x20)
#define WEEKEVENTREG_90_40 PACK_WEEKEVENTREG_FLAG(90, 0x40)
#define WEEKEVENTREG_100_02 PACK_WEEKEVENTREG_FLAG(100, 0x02)
#define WEEKEVENTREG_79_01 PACK_WEEKEVENTREG_FLAG(79, 0x01)
#define WEEKEVENTREG_79_04 PACK_WEEKEVENTREG_FLAG(79, 0x04)
#define WEEKEVENTREG_79_20 PACK_WEEKEVENTREG_FLAG(79, 0x20)
#define WEEKEVENTREG_SAKON_DEAD PACK_WEEKEVENTREG_FLAG(79, 0x40)
#define WEEKEVENTREG_RECOVERED_STOLEN_BOMB_BAG PACK_WEEKEVENTREG_FLAG(33, 0x08)
#define WEEKEVENTREG_73_01 PACK_WEEKEVENTREG_FLAG(73, 0x01)
#define WEEKEVENTREG_73_02 PACK_WEEKEVENTREG_FLAG(73, 0x02)
#define WEEKEVENTREG_73_04 PACK_WEEKEVENTREG_FLAG(73, 0x04)
#define GET_PLAYER_FORM (gCommonData.save.playerForm)
#define CUR_FORM ((gCommonData.save.playerForm == PLAYER_FORM_HUMAN) ? 0 : gCommonData.save.playerForm)
// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64save.h, with MM3D's buttons (EQUIP_BUTTON_*).
#define BUTTON_ITEM_EQUIP(form, button) (gCommonData.save.equipment.buttonItems[form][button])
#define C_SLOT_EQUIP(form, button) (gCommonData.save.equipment.buttonSlots[form][button])
#define GET_CUR_FORM_BTN_ITEM(btn) \
    ((u8)((btn) == EQUIP_BUTTON_B ? BUTTON_ITEM_EQUIP(CUR_FORM, btn) : BUTTON_ITEM_EQUIP(0, btn)))
#define GET_CUR_FORM_BTN_SLOT(btn) ((u8)((btn) == EQUIP_BUTTON_B ? C_SLOT_EQUIP(CUR_FORM, btn) : C_SLOT_EQUIP(0, btn)))
#define C_BTN_ITEM(btn)                                   \
    ((gCommonData.buttonStatus[(btn)] != BUTTON_DISABLED) \
         ? BUTTON_ITEM_EQUIP(0, (btn))                    \
         : ((gCommonData.hudVisibility == HUD_VISIBILITY_A_B_C) ? BUTTON_ITEM_EQUIP(0, (btn)) : ITEM_NONE))
#define SET_CUR_FORM_BTN_ITEM(btn, item)             \
    if ((btn) == EQUIP_BUTTON_B) {                   \
        BUTTON_ITEM_EQUIP(CUR_FORM, (btn)) = (item); \
    } else {                                         \
        BUTTON_ITEM_EQUIP(0, (btn)) = (item);        \
    }                                                \
    (void)0
#define SET_CUR_FORM_BTN_SLOT(btn, item)        \
    if ((btn) == EQUIP_BUTTON_B) {              \
        C_SLOT_EQUIP(CUR_FORM, (btn)) = (item); \
    } else {                                    \
        C_SLOT_EQUIP(0, (btn)) = (item);        \
    }                                           \
    (void)0
// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64save.h.
#define CHECK_QUEST_ITEM(item) (gCommonData.save.questItems & gBitFlags[item])
#define REMOVE_QUEST_ITEM(item) (gCommonData.save.questItems = (gCommonData.save.questItems & (-1 - gBitFlags[item])))
#define QUEST_HEART_PIECE_COUNT 0x1C
#define EQ_MAX_QUEST_HEART_PIECE_COUNT ((gCommonData.save.questItems & 0xF0000000) == (4 << QUEST_HEART_PIECE_COUNT))
#define INV_CONTENT(item) (gCommonData.save.items[gItemSlots[item]]) // mm's; MM3D calls func_001F3D5C

extern CommonData gCommonData; // 0x007751D8

#define WEEKEVENTREG_GATEKEEPER_OPENED_GORON_SHRINE PACK_WEEKEVENTREG_FLAG(88, 0x40)
#define WEEKEVENTREG_ATTENDED_MAYOR_MEETING PACK_WEEKEVENTREG_FLAG(60, 0x08)
#define WEEKEVENTREG_RECEIVED_PRIORITY_MAIL PACK_WEEKEVENTREG_FLAG(80, 0x10)
#define WEEKEVENTREG_88_08 PACK_WEEKEVENTREG_FLAG(88, 0x08)
#define WEEKEVENTREG_LISTENED_ANJU_POSTMAN_CONVERSATION PACK_WEEKEVENTREG_FLAG(86, 0x08)

#endif
