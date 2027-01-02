// The play state, transitions and fades (docs/frame.md).
#ifndef MM3D_Z3DPLAY_H
#define MM3D_Z3DPLAY_H

#include "types.h"
#include "z3Dinput.h"
#include "z3Dsave.h"
#include "z3Dcutscene.h"
#include "z3Dactor.h"
#include "z3Dcamera.h"
#include "z3Dmessage.h"
#include "z3Dbgcheck.h"
#include "z3Dcollision.h"
#include "z3Dlight.h"
#include "z3Dscene.h"
#include "unk_157d20.h"
#include "unk_198690.h"
#include "zar_info.h"

// An entrance is scene << 9 | spawn << 4 | layer; a statue's entrance has layer 0.
#define ENTRANCE_LAYER_MASK 0xF

// PlayState.transitionTrigger's request for a scene transition; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64transition.h.
#define TRANS_TRIGGER_OFF 0
#define TRANS_TRIGGER_START 20
#define TRANS_MODE_OFF 0 // PlayState.transitionMode
#define TRANS_TYPE_FADE_BLACK 2
#define TRANS_TYPE_FADE_BLACK_FAST 4 // mm's
#define TRANS_TYPE_FADE_WHITE 3
#define TRANS_TYPE_FADE_WHITE_FAST 5
#define TRANS_TYPE_FADE_BLACK_SLOW 6
#define TRANS_TYPE_FADE_WHITE_SLOW 7
#define TRANS_TYPE_CIRCLE 21
#define TRANS_TYPE_38 38
#define ROOM_ENV_HOT 3          // PlayState.roomEnvironmentType; mm's RoomEnvironmentType
#define LENS_MODE_SHOW_ACTORS 0 // PlayState.lensMode: the room's lens-hidden actors show without the Lens
#define TRANS_TYPE_86 86
#define TRANS_TYPE_64 64
#define TRANS_TYPE_70 70
#define TRANS_TYPE_80 80

// An entrance: the scene's entrance group and the spawn in it; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64scene.h, with the scenes MM3D's C names.
#define ENTR_SCENE_CUTSCENE 0x0E
#define ENTR_SCENE_TREASURE_CHEST_SHOP 0x14
#define ENTR_SCENE_CURIOSITY_SHOP 0x07
#define ENTR_SCENE_STOCK_POT_INN 0x5E
#define ENTR_SCENE_NORTH_CLOCK_TOWN 0x6B
#define ENTR_SCENE_GORON_RACETRACK 0x68
#define ENTR_SCENE_IKANA_CANYON 0x10
#define ENTR_SCENE_TERMINA_FIELD 0x2A
#define ENTR_SCENE_GREAT_BAY_COAST 0x34
#define ENTR_SCENE_ZORA_CAPE 0x35
#define ENTR_SCENE_SNOWHEAD 0x59
#define ENTR_SCENE_MOUNTAIN_VILLAGE_WINTER 0x4D
#define ENTR_SCENE_MOUNTAIN_VILLAGE_SPRING 0x57
#define ENTR_SCENE_SOUTH_CLOCK_TOWN 0x6C
#define ENTR_SCENE_MILK_ROAD 0x1F
#define ENTR_SCENE_ROMANI_RANCH 0x32
#define ENTR_SCENE_WOODFALL 0x43
#define ENTR_SCENE_SOUTHERN_SWAMP_POISONED 0x42
#define ENTR_SCENE_SOUTHERN_SWAMP_CLEARED 0x06
#define ENTR_SCENE_STONE_TOWER 0x55
#define ENTR_SCENE_STONE_TOWER_INVERTED 0x56
#define ENTR_SCENE_TOURIST_INFORMATION 0x54
#define ENTR_SCENE_GROTTOS 0x0A
#define ENTR_SCENE_FAIRY_FOUNTAIN 0x23
#define ENTR_SCENE_DEKU_PALACE 0x28
#define ENTR_SCENE_GORON_VILLAGE_WINTER 0x4A
#define ENTRANCE(scene, spawn) ((((ENTR_SCENE_##scene) & 0x7F) << 9) | (((spawn) & 0x1F) << 4))

// A screen fill faded in or out (docs/frame.md "Fades"), OoT3D's layout.
typedef struct {
    /* 0x0 */ uint8_t type;
    /* 0x1 */ uint8_t isDone;
    /* 0x2 */ uint8_t direction;
    /* 0x3 */ char unk_3;
    /* 0x4 */ uint8_t a; // the fill's colour, alpha first; TransitionFade_Draw skips a fill with alpha 0
    /* 0x5 */ uint8_t b;
    /* 0x6 */ uint8_t g;
    /* 0x7 */ uint8_t r;
    /* 0x8 */ uint16_t timer;
    /* 0xA */ char unk_A[0x2];
} TransitionFade; // size = 0xC

// The scene transition (docs/frame.md "Fades"): its instance, a TransitionFade while `draw` is
// TransitionFade_Draw.
typedef struct {
    /* 0x000 */ union {
        TransitionFade fade;
        char data[0x234];
    } instanceData;
    /* 0x234 */ void* draw; // void (*)(void* instance)
} TransitionContext;        // size = 0x238 (at least)

// The state every game mode starts with; the N64 game's GameState, as far as known. MM3D passes &play->state where the
// N64 game does (Actor_TalkOfferAccepted).
typedef struct ActorEntry {
    /* 0x0 */ s16 id;
    /* 0x2 */ Vec3s pos;
    /* 0x8 */ Vec3s rot;
    /* 0xE */ s16 params;
} ActorEntry; // size = 0x10

typedef struct EntranceEntry {
    /* 0x0 */ u8 spawn;
    /* 0x1 */ u8 room;
} EntranceEntry;

typedef struct GameState {
    /* 0x00 */ TouchInput touch; // FUN_00143ab8 reads what is held and let go (0x143AD4, 0x143AE4)
    /* 0x28 */ Input input[1];   // the pad's; mm has four
} GameState;                     // size = 0x94 (at least)

// Whether nothing is held on the pad or was just let go. The game keeps no copy; the touch listeners at 0x614C70,
// 0x5F8AF0 and 0x61473C each match only with it.
static inline bool IsPadIdle(GameState* gameState) {
    return gameState->input[0].buttonsHeld == 0 && gameState->input[0].buttonsReleased == 0;
}

// A loaded object; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64object.h, MM3D's size.
typedef struct ObjectEntry {
    /* 0x00 */ s16 id; // negative while it loads
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ void* segment;
    /* 0x08 */ u32 size;                  // the file's, nonzero once the object is loaded (FUN_0048e800)
    /* 0x0C */ struct Unk63A094* request; // the read, until it is done (include/grezzo/class_00639d78.h)
    /* 0x10 */ ZARInfo zarInfo;           // at 0x10 of oot3d's ObjectStatus too
} ObjectEntry;                            // size = 0xAC

#define OBJECT_SLOT_MAX 36 // MM3D's: FUN_0048e800 takes no slot from 36 on

// The loaded objects, as far as Object_GetSlot reads them; MM3D has no spaceStart and spaceEnd ahead of numEntries.
typedef struct ObjectContext {
    /* 0x0 */ u8 numEntries;
    /* 0x1 */ char unk_1[0x3];
    /* 0x4 */ ObjectEntry slots[1]; // the array runs on; MM3D's slot count is not known
} ObjectContext;

// zeldaret/mm's z_obj_hunsui.c: which of the two fountain kinds have a spawned ObjHunsui. MM3D keeps it in
// PlayState (D_80B9DED8).
typedef struct ObjHansuiBssStruct {
    /* 0x0 */ u8 unk_00;
    /* 0x1 */ u8 unk_01;
    /* 0x2 */ u8 unk_02;
} ObjHansuiBssStruct; // size = 0x3

// zeldaret/mm's z_en_dg.h: a racetrack dog's colour, index and text. MM3D keeps EnDg's file-level
// sSelectedRacetrackDogInfo in PlayState.
typedef struct RacetrackDogInfo {
    /* 0x0 */ s16 color;  // The dog's color, which is used as an index into sBaseSpeeds
    /* 0x2 */ s16 index;  // The dog's index within sDogInfo
    /* 0x4 */ s16 textId; // The ID of the text to display when the dog is picked up
} RacetrackDogInfo;

// A transition actor (door) of the scene; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64scene.h.
typedef struct TransitionActorEntry {
    /* 0x00 */ struct {
        s8 room; // Room to switch to
        s8 bgCamIndex;
    } sides[2]; // 0 = front, 1 = back
    /* 0x04 */ s16 id;
    /* 0x06 */ Vec3s pos;
    /* 0x0C */ u16 rotY; // unsigned: Actor_SpawnTransitionActors loads it so (0x236E74)
    /* 0x0E */ u16 params;
} TransitionActorEntry; // size = 0x10

// mm's too.
typedef struct TransitionActorList {
    /* 0x0 */ u8 count;
    /* 0x4 */ TransitionActorEntry* list;
} TransitionActorList; // size = 0x8

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Invadepoh/z_en_invadepoh.c.
// FUN_00501f54 runs PlayState's and FUN_00501df4 draws them.
typedef struct EnInvadepohEffect {
    /* 0x0 */ s8 type;
    /* 0x1 */ s8 timer;
    /* 0x2 */ u8 alpha;
    /* 0x4 */ Vec3f pos;
} EnInvadepohEffect; // size = 0x10

typedef struct SoundSource {
    /* 0x00 */ u8 countdown;
    /* 0x01 */ u8 playSfxEachFrame;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ u32 sfxId;
    /* 0x08 */ Vec3f projectedPos;
} SoundSource; // size = 0x14

#define SOUND_SOURCE_COUNT 16

// What PlayUnk100's unk_180 points at, as far as FUN_0017f7f0 and FUN_0017f7e4 write it.
typedef struct Unk17F7F0Node {
    /* 0x00 */ char unk_00[0x80];
    /* 0x80 */ Vec3f unk_80;
    /* 0x8C */ f32 unk_8C;
} Unk17F7F0Node;

// Three floats that FUN_001bafe4 and FUN_001baffc set.
typedef struct PlayUnk100Value {
    /* 0x0 */ float unk_0;
    /* 0x4 */ float unk_4;
    /* 0x8 */ float unk_8;
} PlayUnk100Value; // size = 0xC

// What PlayState.unk_0100 points at, as far as the C reads it.
typedef struct PlayUnk100 {
    /* 0x000 */ char unk_000[0x15C];
    /* 0x15C */ s16 unk_15C;
    /* 0x15E */ s16 unk_15E;
    /* 0x160 */ char unk_160[0x4];
    /* 0x164 */ void* unk_164;
    /* 0x168 */ PlayUnk100Value unk_168;
    /* 0x174 */ PlayUnk100Value unk_174;
    /* 0x180 */ Unk17F7F0Node* unk_180;
    /* 0x184 */ uint8_t unk_184; // bit 1: FUN_001bafcc sets or clears it (Cutscene_ProcessCommands)
    /* 0x185 */ char unk_185[0x1];
    /* 0x186 */ uint8_t unk_186;
} PlayUnk100;

#ifdef __cplusplus
extern "C" {
#endif
void FUN_001bafcc(PlayUnk100* self, int32_t set);      // 0x1BAFCC
void FUN_001bafe4(PlayUnk100* self, float a, float b); // 0x1BAFE4
void FUN_001baffc(PlayUnk100* self, float a, float b); // 0x1BAFFC
void FUN_00609e30(PlayUnk100* self);                   // 0x609E30
#ifdef __cplusplus
}
#endif

// A scene's actor cutscene camera entry; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64scene.h.
typedef struct ActorCsCamInfo {
    /* 0x0 */ s16 setting; // CAM_SET_*
    /* 0x2 */ s16 count;
    /* 0x4 */ Vec3s* actorCsCamFuncData; // s16 data grouped in threes
} ActorCsCamInfo;                        // size = 0x8

#define FLOOR_INDEX_MAX 4 // mm's (include/z64map.h)

// mm's TatlCallState (include/z64interface.h); MM3D adds 0x34.
#define TATL_STATE_2A 0x2A
#define TATL_STATE_2B 0x2B
#define TATL_STATE_2C 0x2C

// The HUD (mm's InterfaceContext), at PlayState+0x8428: the fields the C reads.
typedef struct InterfaceContext {
    /* 0x000 */ char unk_000[0x220];
    /* 0x220 */ u16 unk_220;              // FUN_0021fda4 sets it to 1 with the word at +0x224
    /* 0x222 */ uint16_t aButtonDoAction; // DO_ACTION_*: the A button's word (docs/hud.md)
    /* 0x224 */ u16 unk_224;              // FUN_0021fda4 sets it
    /* 0x226 */ char unk_226[0x2];
    /* 0x228 */ f32 unk_228;                          // FUN_0021fda4 clears it
    /* 0x22C */ uint16_t bButtonPlayerDoActionActive; // mm's interfaceCtx field (Inventory_GetBtnBItem)
    /* 0x22E */ s16 bButtonPlayerDoAction;            // mm's interfaceCtx field: B's word while it is active
    /* 0x230 */ u16 tatlCalling; // mm's interfaceCtx.tatlCalling; MM3D keeps the TATL_STATE_* here (0x21F61C)
    /* 0x232 */ s16 bButtonInterfaceDoActionActive; // mm's interfaceCtx field (EnTrt_EndInteraction)
    /* 0x234 */ s16 bButtonInterfaceDoAction;       // mm's interfaceCtx field
    /* 0x236 */ char unk_236[0xA];
    /* 0x240 */ int16_t minigamePoints; // mm's interfaceCtx.minigamePoints (EffectSsExtra_Update)
    /* 0x242 */ char unk_242[0x2];
    /* 0x244 */ uint16_t minigameAmmo; // mm's interfaceCtx.minigameAmmo (func_808305BC)
    /* 0x246 */ char unk_246[0x4];
    /* 0x24A */ int16_t aButtonAlpha; // PlayActionIcon_Update fades the A button toward it; not run
    /* 0x24C */ int16_t bAlpha;       // mm's interfaceCtx.bAlpha (Interface_UpdateButtonAlphas)
    /* 0x24E */ int16_t cLeftAlpha;   // mm's interfaceCtx.cLeftAlpha
    /* 0x250 */ int16_t cDownAlpha;   // mm's interfaceCtx.cDownAlpha
    /* 0x252 */ int16_t cRightAlpha;  // mm's interfaceCtx.cRightAlpha
    /* 0x254 */ int16_t unk_254;      // MM3D's: dimmed with the button alphas, as are the two after it
    /* 0x256 */ int16_t unk_256;
    /* 0x258 */ int16_t unk_258;
    /* 0x25A */ char unk_25A[0x6];
    /* 0x260 */ s16 dungeonSceneIndex; // mm's interfaceCtx.dungeonSceneIndex (Map_InitRoomData)
    /* 0x262 */ s16 mapRoomNum;        // mm's interfaceCtx.mapRoomNum
    /* 0x264 */ char unk_264[0x2];
    /* 0x266 */ s8 minigameState; // mm's interfaceCtx.minigameState: MINIGAME_STATE_*
    /* 0x267 */ char unk_267[0x5];
    /* 0x26C */ u8 unk_26C; // EnMttag's Init sets it
    /* 0x26D */ char unk_26D[0x1];
    /* 0x26E */ u16 perfectLettersOn; // mm's interfaceCtx.perfectLettersOn
} InterfaceContext;                   // size = 0x270 (at least)

// One of the room's models, as FUN_004dd538 adds it.
typedef struct Unk4DD538Entry {
    /* 0x00 */ struct Unk63BA7C* node;
    /* 0x04 */ void* model;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ char unk_0C[0x38];
} Unk4DD538Entry; // size = 0x44

// mm's EffFootmark; MM3D's matrix is an MtxF of 0x30 bytes, so the fields after it are 0x10 lower.
typedef struct EffFootmark {
    /* 0x00 */ MtxF mf;
    /* 0x30 */ struct Actor* actor;
    /* 0x34 */ Vec3f pos;
    /* 0x40 */ u8 flags; // FOOTMARK_FLAG_*
    /* 0x41 */ u8 id;
    /* 0x42 */ u8 red;
    /* 0x43 */ u8 blue;
    /* 0x44 */ u8 green;
    /* 0x46 */ u16 alpha;
    /* 0x48 */ u16 alphaChange;
    /* 0x4A */ u16 size;
    /* 0x4C */ u16 fadeOutDelay;
    /* 0x4E */ u16 age;
} EffFootmark; // size = 0x50

typedef struct PlayState {
    /* 0x0000 */ GameState state;
    /* 0x0094 */ char unk_0094[0x6C];
    /* 0x0100 */ struct PlayUnk100* unk_0100; // the screen at 0x63A8AC sets its unk_186 while it is up
    /* 0x0104 */ char unk_0104[0x34];
    /* 0x0138 */ uint32_t frames; // the game state's ticks (counted by 0x106740), from 0 again in a new scene
    /* 0x013C */ char unk_013C[0x1];
    /* 0x013D */ uint8_t unk_13D; // 4 in play: the screens check it before treating the game state as play
    /* 0x013E */ char unk_013E[0xA];
    /* 0x0148 */ int16_t sceneNum;
    /* 0x014A */ u8 sceneConfig; // mm's play->sceneConfig (Scene_UpdateRoomAnims)
    /* 0x014B */ char unk_014B[0x9];
    /* 0x0154 */ void* sceneSegment; // mm's sceneSegment: the scene info file (FUN_0014f3e4)
    /* 0x0158 */ void* unk_0158;     // the scene archive (FUN_0014f3fc)
    /* 0x015C */ char unk_015C[0x9C];
    /* 0x01F8 */ View view; // the eye is where the frame is drawn from (docs/actors.md)
    /* 0x02A0 */ char unk_02A0[0x134];
    /* 0x03D4 */ MtxF billboardMtxF;
    /* 0x0404 */ char unk_404[0x4];
    /* 0x0408 */ Camera mainCamera;
    /* 0x05A0 */ Camera subCameras[CAMERA_COUNT - 1];
    /* 0x0A68 */ Camera* cameraPtrs[CAMERA_COUNT]; // the main camera first
    /* 0x0A78 */ int16_t activeCamId;              // the index of the camera the view follows
    /* 0x0A7A */ char unk_0A7A[0x2];
    /* 0x0A7C */ u8 unk_0A7C; // Play_Main sets it once the objects are loaded
    /* 0x0A7D */ char unk_0A7D[0x3];
    /* 0x0A80 */ u32 unk_0A80; // FUN_0048ae98 sets it and unk_0A84 from a scene command
    /* 0x0A84 */ u8 unk_0A84;
    /* 0x0A85 */ char unk_0A85[0x3];
    /* 0x0A88 */ LightContext lightCtx; // FUN_001e77c4's second argument
    /* 0x0AAC */ uint16_t unk_0AAC;     // the screen at 0x63A8AC sets it to 1 in its build
    /* 0x0AAE */ char unk_0AAE[0x2];
    /* 0x0AB0 */ CollisionContext colCtx; // Camera_GetFloorYLayer
    /* 0x20B0 */ ActorContext actorCtx;
    /* 0x238C */ char unk_238C[0x8];
    /* 0x2394 */ struct EnTorch2* elegyShells[5]; // mm's actorCtx.elegyShells, one for each PLAYER_FORM_*
    /* 0x23A8 */ u8 isOverrideInputOn;            // mm's actorCtx.isOverrideInputOn
    /* 0x23A9 */ char unk_23A9[0x3];
    /* 0x23AC */ Input overrideInput; // mm's actorCtx.overrideInput
    /* 0x2418 */ char unk_2418[0x10];
    /* 0x2428 */ CutsceneContext csCtx;
    /* 0x269C */ char unk_269C[0x4];
    /* 0x26A0 */ SoundSource soundSources[SOUND_SOURCE_COUNT];
    /* 0x27E0 */ EffFootmark footprintInfo[64];          // mm's
    /* 0x3BE0 */ struct UnkFootmarkModel* footmarkModel; // MM3D's: FUN_001fd604's drawer
    /* 0x3BE4 */ class Unk79CEC0* footmarkList;          // MM3D's
    /* 0x3BE8 */ struct Unk1F202C* footmarkSampler;      // MM3D's
    /* 0x3BEC */ SaveWriter saveWriter;                  // a statue's save (docs/save.md)
    /* 0x3C00 */ char unk_3C00[0x10];
    /* 0x3C10 */ Unk198690 skyboxCtx; // mm's skyboxCtx: FUN_0014de64 (0x14DE64) loads rom:/kankyo/sky.gar.lzs into it
    /* 0x8020 */ MessageContext msgCtx;
    /* 0x8428 */ InterfaceContext interfaceCtx;
    /* 0x8698 */ char unk_8698[0x10];
    /* 0x86A8 */ u8 unk_86A8; // a message variable's value (FUN_0061312c)
    /* 0x86A9 */ char unk_86A9[0x3];
    /* 0x86AC */ u16 gameOverState; // mm's gameOverCtx.state, where EnItem00_Update reads it (read, not run)
    /* 0x86AE */ char unk_86AE[0x2];
    /* 0x86B0 */ char unk_86B0[0x4]; // where mm's envCtx starts (FUN_00138420 passes it on)
    /* 0x86B4 */ Vec3f sunPos;       // mm's envCtx.sunPos (ShotSun_UpdateHyliaSun)
    /* 0x86C0 */ char unk_86C0[0x6];
    /* 0x86C6 */ u8 skyboxDisabled; // mm's envCtx.skyboxDisabled
    /* 0x86C7 */ u8 sunDisabled;    // mm's envCtx.sunDisabled
    /* 0x86C8 */ u8 unk_86C8;       // MM3D's: set with the two before it and unk_8916 by a scene command
    /* 0x86C9 */ char unk_86C9[0x1];
    /* 0x86CA */ u8 skyboxConfig;           // mm's envCtx.skyboxConfig
    /* 0x86CB */ u8 changeSkyboxNextConfig; // mm's envCtx.changeSkyboxNextConfig
    /* 0x86CC */ char unk_86CC[0xB];
    /* 0x86D7 */ u8 unk_86D7[3]; // FUN_003c1da4's colour, 0 to 255
    /* 0x86DA */ char unk_86DA[0x2A];
    /* 0x8704 */ uint8_t lightMode;             // mm's envCtx.lightMode (Environment_ChangeLightSetting)
    /* 0x8705 */ uint8_t lightConfig;           // mm's envCtx.lightConfig
    /* 0x8706 */ uint8_t changeLightNextConfig; // mm's envCtx.changeLightNextConfig (func_80966BF4)
    /* 0x8707 */ uint8_t changeLightEnabled;    // mm's envCtx.changeLightEnabled
    /* 0x8708 */ uint16_t changeLightTimer;     // mm's envCtx.changeLightTimer
    /* 0x870A */ uint16_t changeDuration;       // mm's envCtx.changeDuration
    /* 0x870C */ char unk_870C[0xB4];
    /* 0x87C0 */ int16_t adjAmbientColor[3]; // mm's envCtx.adjLightSettings.ambientColor
    /* 0x87C6 */ int16_t unk_87C6[3];        // MM3D's: func_809638F8 (EnFu) fades it with the other two
    /* 0x87CC */ int16_t adjLight1Color[3];  // mm's envCtx.adjLightSettings.light1Color
    /* 0x87D2 */ int16_t adjLight2Color[3];  // mm's envCtx.adjLightSettings.light2Color
    /* 0x87D8 */ int16_t adjFogColor[3];     // mm's envCtx.adjLightSettings.fogColor
    /* 0x87DE */ int16_t adjFogNear;         // mm's envCtx.adjLightSettings.fogNear
    /* 0x87E0 */ int16_t adjZFar;            // mm's envCtx.adjLightSettings.zFar
    /* 0x87E2 */ char unk_87E2[0x6];
    /* 0x87E8 */ Vec3s windDirection; // mm's envCtx.windDirection (EnHata_Update)
    /* 0x87EE */ char unk_87EE[0x2];
    /* 0x87F0 */ f32 windSpeed;                // mm's envCtx.windSpeed (EnHata_Update)
    /* 0x87F4 */ u8 numLightSettings;          // mm's envCtx.numLightSettings
    /* 0x87F8 */ void* lightSettingsList;      // mm's envCtx.lightSettingsList
    /* 0x87FC */ u8 lightBlendEnabled;         // mm's envCtx.lightBlendEnabled
    /* 0x87FD */ uint8_t lightSetting;         // mm's envCtx.lightSetting
    /* 0x87FE */ uint8_t prevLightSetting;     // mm's envCtx.prevLightSetting
    /* 0x87FF */ uint8_t lightSettingOverride; // mm's envCtx.lightSettingOverride
    /* 0x8800 */ uint8_t ambientColor[3];      // mm's envCtx.lightSettings.ambientColor
    /* 0x8803 */ uint8_t unk_8803[3];          // MM3D's: Environment_LerpAmbientColor lerps it into unk_87C6
    /* 0x8806 */ char unk_8806[0x3];
    /* 0x8809 */ uint8_t light1Color[3]; // mm's envCtx.lightSettings.light1Color
    /* 0x880C */ char unk_880C[0x3];
    /* 0x880F */ uint8_t light2Color[3]; // mm's envCtx.lightSettings.light2Color
    /* 0x8812 */ uint8_t fogColor[3];    // mm's envCtx.lightSettings.fogColor
    /* 0x8815 */ char unk_8815[0x1];
    /* 0x8816 */ u16 fogNear; // mm's envCtx.lightSettings.fogNear
    /* 0x8818 */ f32 zFar;    // mm's envCtx.lightSettings.zFar, a float here
    /* 0x881C */ char unk_881C[0x4];
    /* 0x8820 */ u16 lightBlendRateOverride; // mm's envCtx.lightBlendRateOverride
    /* 0x8822 */ char unk_8822[0x2];
    /* 0x8824 */ f32 lightBlend;             // mm's envCtx.lightBlend
    /* 0x8828 */ uint8_t lightBlendOverride; // mm's envCtx.lightBlendOverride
    /* 0x8829 */ char unk_8829[0x1];
    /* 0x882A */ s8 unk_882A;           // mm's envCtx.stormState: a bit of the room behavior command (FUN_0043aa2c)
    /* 0x882B */ u8 lightningState;     // mm's envCtx.lightningState
    /* 0x882C */ u8 timeSeqState;       // mm's envCtx.timeSeqState: TIMESEQ_*
    /* 0x882D */ u8 fillScreen;         // mm's envCtx.fillScreen
    /* 0x882E */ u8 screenFillColor[4]; // mm's envCtx.screenFillColor
    /* 0x8832 */ u8 sandstormState;     // mm's envCtx.sandstormState
    /* 0x8833 */ char unk_8833[0x7];
    /* 0x883A */ u8 unk_883A; // func_80966F74 clears it where mm clears its rain
    /* 0x883B */ u8 unk_883B; // FUN_004da8cc removes its actor while it is set
    /* 0x883C */ u8 unk_883C; // moves to unk_883D by 2 every 16 frames (FUN_00311348)
    /* 0x883D */ u8 unk_883D;
    /* 0x883E */ u8 unk_883E; // FUN_004da8f4 clears it before FUN_001736ac
    /* 0x883F */ char unk_883F[0xD7];
    /* 0x8916 */ u8 unk_8916; // MM3D's: a byte of the skybox command (FUN_004e65a8)
    /* 0x8917 */ char unk_8917[0x22];
    /* 0x8939 */ u8 unk_8939; // MM3D's: EnTest7_WarpCsPart5 clears it after Play_DisableMotionBlur
    /* 0x893A */ char unk_893A[0x3EE];
    /* 0x8D28 */ char animTaskQueue[0x710]; // mm's animTaskQueue: a word, a count and 50 AnimTasks (FUN_00232168)
    /* 0x9438 */ ObjectContext objectCtx;   // SubS_GetObjectSlot passes it to Object_GetSlot
    /* 0x94E8 */ char unk_94E8[0x2D78];
    /* 0xC260 */ int8_t roomNum; // the room in play
    /* 0xC261 */ char unk_C261[0x1];
    /* 0xC262 */ u8 roomEnvironmentType; // mm's roomCtx.curRoom.environmentType
    /* 0xC263 */ u8 roomType;            // mm's roomCtx.curRoom.type: ROOM_TYPE_* (EnKusa_Update)
    /* 0xC264 */ s8 echo;                // mm's roomCtx.curRoom.echo
    /* 0xC265 */ u8 lensMode;            // mm's roomCtx.curRoom.lensMode: LENS_MODE_*
    /* 0xC266 */ u8 unk_C266;            // the room behavior command's top byte (FUN_0043aa2c)
    /* 0xC267 */ u8 unk_C267;            // how many of unk_C274 are filled (FUN_004dd538)
    /* 0xC268 */ u16 unk_C268;
    /* 0xC26A */ char unk_C26A[0x2];
    /* 0xC26C */ u8* unk_C26C; // its first byte: FUN_001b2c0c tests it against 1 (mm's ROOM_SHAPE_TYPE_IMAGE?)
    /* 0xC270 */ char unk_C270[0x4];
    /* 0xC274 */ Unk4DD538Entry unk_C274[1]; // the room's models; how many there are is not known
    /* 0xC2B8 */ char unk_C2B8[0x4];
    /* 0xC2BC */ u16 unk_C2BC; // MM3D's: with unk_C2BE, the halfwords of the echo command (FUN_0046921c)
    /* 0xC2BE */ u16 unk_C2BE;
    /* 0xC2C0 */ char unk_C2C0[0x4];
    /* 0xC2C4 */ int8_t prevRoomNum; // mm's roomCtx.prevRoom.num, the room left last
    /* 0xC2C5 */ char unk_C2C5[0x63];
    /* 0xC328 */ struct Model* roomModels[2]; // FUN_00169b44 deletes them (0x169B88)
    /* 0xC330 */ s32 roomCtxStatus;           // mm's roomCtx.status: 0 once a room change has finished
    /* 0xC334 */ char unk_C334[0xF0];
    /* 0xC424 */ TransitionActorList transitionActors;
    /* 0xC42C */ void (*playerInit)(struct Player* player, struct PlayState* play, void* skeleton); // mm's
    /* 0xC430 */ char unk_C430[0xC];
    /* 0xC43C */ s32 (*grabPlayer)(struct PlayState* play, struct Player* player, s32 arg2); // MM3D's third argument
    /* 0xC440 */ s32 (*tryPlayerCsAction)(struct PlayState* play, struct Player* player, s32 csAction); // Player's
    /* 0xC444 */ void (*func_18780)(struct Player* player, struct PlayState* play, f32 arg2); // MM3D's third argument
    /* 0xC448 */ s32 (*damagePlayer)(struct PlayState* play, s32 damage);
    /* 0xC44C */ char unk_C44C[0x10];
    /* 0xC45C */ void (*setPlayerTalkAnim)(struct PlayState* play, s32 anim, s32 mode); // anim: an index
    /* 0xC460 */ int16_t playerCsIds[PLAYER_CS_ID_MAX]; // CutsceneEntry indices, by PlayerCsId
    /* 0xC474 */ f32 viewProjectionMtxF[4][4]; // mm's viewProjectionMtxF, 4x4 here (FUN_0019048c reads all of it)
    /* 0xC4B4 */ void* unk_C4B4;               // FUN_0021a184 gives it to the rooms' materials
    /* 0xC4B8 */ char unk_C4B8[0x4];
    /* 0xC4BC */ u32 gameplayFrames; // EnBaguo_EmergeFromUnderground's % 8
    /* 0xC4C0 */ char unk_C4C0[0x8];
    /* 0xC4C8 */ u8 soaringCsOrSoTCsPlaying; // mm's: the Song of Soaring or Song of Time cutscene is playing
    /* 0xC4C9 */ u8 haltAllActors;
    /* 0xC4CA */ u8 unk_C4CA; // FUN_001c030c gives half of it to 0x193DD4
    /* 0xC4CB */ char unk_C4CB[0x1];
    /* 0xC4CC */ s16 numSetupActors; // mm's
    /* 0xC4CE */ char unk_C4CE[0x2];
    /* 0xC4D0 */ u8 roomListCount; // mm's roomList.count
    /* 0xC4D4 */ void* roomList;   // mm's roomList.romFiles
    /* 0xC4D8 */ struct ActorEntry* linkActorEntry;
    /* 0xC4DC */ char unk_C4DC[0x4];
    /* 0xC4E0 */ ActorCsCamInfo* actorCsCamList;
    /* 0xC4E4 */ struct EntranceEntry* setupEntranceList;
    /* 0xC4E8 */ u16* setupExitList;         // the scene setup's exits, entrances indexed by an actor's exit number
    /* 0xC4EC */ struct Path* setupPathList; // the scene setup's paths (SubS_GetAdditionalPath)
    /* 0xC4F0 */ char unk_C4F0[0x4];
    /* 0xC4F4 */ s32 unk_C4F4; // FUN_0022fbbc sets 0x26B
    /* 0xC4F8 */ char unk_C4F8[0x4];
    /* 0xC4FC */ void* specialEffects;     // mm's play->specialEffects
    /* 0xC500 */ s32 cutsceneFlags[10];    // words in MM3D (CutsceneFlags_UnsetAll stores words); mm's are u16[20]
    /* 0xC528 */ u8 skyboxId;              // mm's skyboxId
    /* 0xC529 */ int8_t transitionTrigger; // TRANS_TRIGGER_START (20) requests a scene transition
    /* 0xC52A */ char unk_C52A[0x2];
    /* 0xC52C */ s16 bgCoverAlpha; // mm's bgCoverAlpha
    /* 0xC52E */ uint16_t nextEntrance;
    /* 0xC530 */ u8 unk_C530; // the region command's byte (FUN_00469248)
    /* 0xC531 */ s8 bButtonAmmoPlusOne;
    /* 0xC532 */ u8 unk_C532;       // mm's unk_1887D
    /* 0xC533 */ u8 unk_C533;       // mm's unk_1887E
    /* 0xC534 */ u8 transitionType; // TRANS_TYPE_*
    /* 0xC535 */ u8 unk_C535;       // MM3D's: cleared with each transitionType DmTag sets; not in mm
    /* 0xC536 */ char unk_C536[0x2];
    /* 0xC538 */ CollisionCheckContext colChkCtx;
    /* 0xC858 */ u8 curSpawn;
    /* 0xC859 */ char unk_C859[0x1];
    /* 0xC85A */ uint8_t transitionMode; // Play_Draw draws transitionCtx in 3 and 0xB
    /* 0xC85B */ u8 unk_C85B;            // MM3D's: set with the transition func_80969898 (En_Js) starts; not in mm
    /* 0xC85C */ char unk_C85C[0x4];
    /* 0xC860 */ TransitionContext transitionCtx;
    /* 0xCA98 */ char unk_CA98[0x14];
    /* 0xCAAC */ TransitionFade transitionFadeFlash; // drawn by TransitionFade_Draw after the transition
    /* 0xCAB8 */ char unk_CAB8[0x4];
    /* 0xCABC */ SceneTableEntry* loadedScene; // mm's loadedScene (0x14D5D4 reads its titleTextId)
    /* 0xCAC0 */ char unk_CAC0[0x5C];
    /* 0xCB1C */ Unk157D20 unk_CB1C; // the files the scene waits for
    /* 0xCCA4 */ s32 unk_CCA4;       // MM3D's: how many command lists are being run (FUN_0014d700)
    /* 0xCCA8 */ char unk_CCA8[0x2];
    /* 0xCCAA */ u16 unk_CCAA;     // MM3D's: Scene_SetExitFade leaves the transition type alone while it is set
    /* 0xCCAC */ uint8_t unk_CCAC; // the screen at 0x63A8AC clears it in its build
    /* 0xCCAD */ char unk_CCAD[0xB];
    /* 0xCCB8 */ u8 unk_CCB8;      // FUN_003be418 sets it to 211
    /* 0xCCB9 */ uint8_t unk_CCB9; // the screen at 0x63A8AC clears it in its slot 10
    /* 0xCCBA */ char unk_CCBA[0x6];
    /* 0xCCC0 */ uint8_t unk_CCC0; // the object at 0x63A90C sets it and clears unk_CCC1 in its slots 2 and 3
    /* 0xCCC1 */ uint8_t unk_CCC1;
    /* 0xCCC2 */ char unk_CCC2[0x2];
    /* 0xCCC4 */ struct PlayHud* unk_CCC4; // MM3D's (z3Dlayout.h): EnJso_FallDownAndTalk hands it to FUN_0020b9ec
    /* 0xCCC8 */ char unk_CCC8[0x80];
    /* 0xCD48 */ f32 kafeiControlStickMagnitude; // where MM3D keeps EnTest3's file-level sKafeiControlStickMagnitude
    /* 0xCD4C */ s16 kafeiControlStickAngle;     // where MM3D keeps EnTest3's file-level sKafeiControlStickAngle
    /* 0xCD4E */ u8 kafeiExists;                 // where MM3D keeps EnTest3's file-level sExists
    /* 0xCD4F */ char unk_CD4F[0x3];
    /* 0xCD52 */ s8 sakonHideoutPhase; // where MM3D keeps EnTest3's file-level sSakonHideoutPhase
    /* 0xCD53 */ char unk_CD53[0x3];
    /* 0xCD56 */ u8 D_8089F3E0; // where MM3D keeps EnViewer's file-level D_8089F3E0, how many viewers have spawned
    /* 0xCD57 */ u8 D_8089F3E4; // where MM3D keeps EnViewer's file-level D_8089F3E4, viewers updated this frame
    /* 0xCD58 */ s16 enTest4CsIdList[2]; // where MM3D keeps EnTest4's file-level sCsIdList
    /* 0xCD5C */ s16 sCurCsId;           // where MM3D keeps EnTest4's file-level sCurCsId
    /* 0xCD5E */ char unk_CD5E[0x1];
    /* 0xCD5F */ u8 grassUnitInitialized;           // where MM3D keeps ObjGrassUnit's file-level sInitialized
    /* 0xCD60 */ struct ObjGrass* grassManager;     // where MM3D keeps ObjGrassUnit's file-level sGrassManager
    /* 0xCD64 */ struct ObjGrassCarry* grassCarry0; // where MM3D keeps ObjGrassUnit's file-level sGrassCarry0
    /* 0xCD68 */ struct ObjGrassCarry* grassCarry1; // where MM3D keeps ObjGrassUnit's file-level sGrassCarry1
    /* 0xCD6C */ u32 grassFragmentsFrame; // MM3D's: the next gameplayFrames FUN_00406344 allows three fragments at
    /* 0xCD70 */ s32 unk_CD70; // where MM3D keeps BgSinkaiKabe's file-level sCurrentPythonIndex, the next Deep Python's
    /* 0xCD74 */ char unk_CD74[0x8];
    /* 0xCD7C */ s32 D_809C6100;               // where MM3D keeps EnBomBowlMan's file-level D_809C6100
    /* 0xCD80 */ s32 D_809C6104;               // where MM3D keeps EnBomBowlMan's file-level D_809C6104
    /* 0xCD84 */ u8 D_80ADD940;                // where MM3D keeps EnSellnuts's file-level D_80ADD940
    /* 0xCD85 */ u8 sIsAnyDogHeld;             // where MM3D keeps EnDg's file-level sIsAnyDogHeld
    /* 0xCD86 */ s16 sBremenMaskFollowerIndex; // mm's file-level variable of EnDg
    /* 0xCD88 */ char unk_CD88[0x4];
    /* 0xCD8C */ s16 rotSpeedXtarget; // where MM3D keeps EnKusa's file-level rotSpeedXtarget
    /* 0xCD8E */ s16 rotSpeedX;       // where MM3D keeps EnKusa's file-level rotSpeedX
    /* 0xCD90 */ s16 rotSpeedYtarget; // where MM3D keeps EnKusa's file-level rotSpeedYtarget
    /* 0xCD92 */ s16 rotSpeedY;       // where MM3D keeps EnKusa's file-level rotSpeedY
    /* 0xCD94 */ s16 D_809366B0;      // where MM3D keeps EnKusa's file-level D_809366B0, the bushes' count
    /* 0xCD96 */ u8 D_809366B4;       // where MM3D keeps EnKusa's file-level D_809366B4, sway not yet set
    /* 0xCD97 */ u8 unk_CD97;         // MM3D's: func_808B90CC (DoorWarp1) sets it as the warp opens
    /* 0xCD98 */ u8 D_80A5EAEC;       // where MM3D keeps EnKusa2's file-level D_80A5EAEC, the random state not yet set
    /* 0xCD99 */ char unk_CD99[0x1];
    /* 0xCD9A */ u16 D_80A5EAF0; // where MM3D keeps EnKusa2's file-level D_80A5EAF0
    /* 0xCD9C */ char unk_CD9C[0xC];
    /* 0xCDA8 */ s16 kibakoRotXTarget; // where MM3D keeps ObjKibako's file-level D_80927380, the thrown crate's spin
    /* 0xCDAA */ s16 kibakoRotX;       // where MM3D keeps ObjKibako's file-level D_80927384
    /* 0xCDAC */ s16 kibakoRotYTarget; // where MM3D keeps ObjKibako's file-level D_80927388
    /* 0xCDAE */ s16 kibakoRotY;       // where MM3D keeps ObjKibako's file-level D_8092738C
    /* 0xCDB0 */ char unk_CDB0[0x10];
    /* 0xCDC0 */ s32 unk_CDC0; // where MM3D keeps EnLookNuts's file-level D_80A6862C, a guard has caught the player
    /* 0xCDC4 */ u16 unk_CDC4; // FUN_0031e3c4 numbers its actors with it
    /* 0xCDC6 */ char unk_CDC6[0x6];
    /* 0xCDCC */ s32 unk_CDCC; // where MM3D keeps EnGuardNuts's file-level D_80ABBE20, the guards' shared state
    /* 0xCDD0 */ s16 ishiThrownXRotationVel; // where MM3D keeps EnIshi's file-level sIshiThrownXRotationVel
    /* 0xCDD2 */ s16 ishiThrownYRotationVel; // where MM3D keeps EnIshi's file-level sIshiThrownYRotationVel
    /* 0xCDD4 */ s16 D_80A1D3F8; // where MM3D keeps ObjFlowerpot's file-level D_80A1D3F8, the thrown pot's x spin
    /* 0xCDD6 */ s16 D_80A1D3FC; // where MM3D keeps ObjFlowerpot's file-level D_80A1D3FC, the thrown pot's y spin
    /* 0xCDD8 */ s16 D_80A1D400; // where MM3D keeps ObjFlowerpot's file-level D_80A1D400, the pots' count
    /* 0xCDDA */ s8 D_80A1D404;  // where MM3D keeps ObjFlowerpot's file-level D_80A1D404, sway not yet set
    /* 0xCDDB */ char unk_CDDB[0x3];
    /* 0xCDDE */ s16 unk_CDDE; // where MM3D keeps EffKamejimaWave's file-level sVtxAlpha, the wave's alpha
    /* 0xCDE0 */ char unk_CDE0[0xC];
    /* 0xCDEC */ s16 unk_CDEC; // where MM3D keeps EnDinofos's file-level count of Dinolfos breathing fire
    /* 0xCDEE */ char unk_CDEE[0xA];
    /* 0xCDF8 */ u16 unk_CDF8; // FUN_002cd774 sets it by the cue of its channel
    /* 0xCDFA */ u16 unk_CDFA; // where MM3D keeps DmChar01's file-level D_80AAAE26
    /* 0xCDFC */ u16 unk_CDFC; // and FUN_002cd774 sets this one for the cue 10
    /* 0xCDFE */ char unk_CDFE[0x6];
    /* 0xCE04 */ s32 unk_CE04; // where MM3D keeps EnEncount3's file-level D_809AD810, a Garo is out
    /* 0xCE08 */ u8 unk_CE08;
    /* 0xCE09 */ u8 unk_CE09;     // where MM3D keeps BgDblueMovebg's file-level D_80A2BBF4.unk_01
    /* 0xCE0A */ s16 unk_CE0A[2]; // where MM3D keeps BgDblueMovebg's file-level sCsIdList, its cutscene ids
    /* 0xCE0E */ char unk_CE0E[0x6];
    /* 0xCE14 */ s16 unk_CE14; // where MM3D keeps EnInsect's file-level sCaughtCount, the bugs caught this frame
    /* 0xCE16 */ ObjHansuiBssStruct D_80B9DED8; // where MM3D keeps ObjHunsui's file-level D_80B9DED8
    /* 0xCE19 */ char unk_CE19[0xB];
    /* 0xCE24 */ s32 unk_CE24; // where MM3D keeps ObjNozoki's file-level D_80BA36B0, the wall has closed once
    /* 0xCE28 */ s32 unk_CE28; // where MM3D keeps ObjNozoki's file-level D_80BA36B4, its cutscene has started
    /* 0xCE2C */ f32 unk_CE2C; // where MM3D keeps ObjNozoki's file-level D_80BA36B8, the distance its cart has gone
    /* 0xCE30 */ char unk_CE30[0x4];
    /* 0xCE34 */ s32 unk_CE34; // where MM3D keeps EnMinideath's file-level sNumSwarmHits
    /* 0xCE38 */ char unk_CE38[0xC];
    /* 0xCE44 */ s32 unk_CE44;           // where MM3D keeps EnFish2's file-level D_80B2B2E0
    /* 0xCE48 */ s32 unk_CE48;           // where MM3D keeps EnFish2's file-level D_80B2B2E4
    /* 0xCE4C */ s32 unk_CE4C;           // set once EnFish2 has found the other fish (FUN_003bd64c)
    /* 0xCE50 */ s32 unk_CE50;           // where MM3D keeps EnFish2's file-level D_80B2B2EC
    /* 0xCE54 */ s32 unk_CE54;           // where MM3D keeps EnFish2's file-level D_80B2B2F0
    /* 0xCE58 */ struct Actor* unk_CE58; // where MM3D keeps EnFish2's file-level D_80B2B2F4
    /* 0xCE5C */ char unk_CE5C[0x5C];
    /* 0xCEB8 */ u32 unk_CEB8; // the gameplayFrames when FUN_00473530 first set up its actor
    /* 0xCEBC */ s32 unk_CEBC; // and whether it has
    /* 0xCEC0 */ s32 unk_CEC0; // where MM3D keeps EnBat's file-level sNumberAttacking, the bats diving at the player
    /* 0xCEC4 */ char unk_CEC4[0x17C];
    /* 0xD040 */ struct Actor*
        sFirstHitBgIkanaDharma; // where MM3D keeps BgIkanaDharma's file-level static of that name
    /* 0xD044 */ char unk_D044[0x190];
    /* 0xD1D4 */ struct Boss03* sGyorg;           // where MM3D keeps En_Tanron3's file-level sGyorg
    /* 0xD1D8 */ f32 sTakarayaWallHeights[11][8]; // where MM3D keeps this one of Obj_Takaraya_Wall's file variables
    /* 0xD338 */ char unk_D338[0xBC];
    /* 0xD3F4 */ Vec3f unk_D3F4[11][8]; // sound positions, which FUN_004dd4bc stops
    /* 0xD814 */ char unk_D814[0x58];
    /* 0xD86C */ s32 unk_D86C;                         // a count FUN_00403c48 lowers when its actor goes
    /* 0xD870 */ struct EnKnight* sIgosInstance;       // where MM3D keeps Boss06's file-level sIgosInstance
    /* 0xD874 */ struct EnKnight* sThinKnightInstance; // where MM3D keeps Boss06's file-level sThinKnightInstance
    /* 0xD878 */ struct EnKnight* sWideKnightInstance; // where MM3D keeps Boss06's file-level sWideKnightInstance
    /* 0xD87C */ struct EnKnight* sIgosHeadInstance;   // where MM3D keeps Boss06's file-level sIgosHeadInstance
    /* 0xD880 */ Actor* unk_D880;                      // the actor FUN_0055d560 keeps here while it stops
    /* 0xD884 */ char unk_D884[0x1770];
    /* 0xEFF4 */ struct MirRay3* sMirRayInstance; // where MM3D keeps En_Knight's file-level sMirRayInstance
    /* 0xEFF8 */ char unk_EFF8[0x6];
    /* 0xEFFE */ s16 sOdolwaBugCount; // where MM3D keeps Boss01's file-level sOdolwaBugCount
    /* 0xF000 */ char unk_F000[0x16];
    /* 0xF016 */ u16 unk_F016; // whether the shared memory entry 0x163 has been freed (FUN_0045ab58)
    /* 0xF018 */ char unk_F018[0x8];
    /* 0xF020 */ s32 sEnLiftNutsMinigameState; // EnLiftNuts's file-level sMinigameState
    /* 0xF024 */ s32 D_80C009F0;    // where MM3D keeps EnBomjima's file-level D_80C009F0, the Bombers who have lined up
    /* 0xF028 */ s32 D_80C009F4;    // where MM3D keeps EnBomjima's file-level D_80C009F4, the dazed Bomber's stage
    /* 0xF02C */ Actor* D_80C03170; // where MM3D keeps EnBomjimb's file-level D_80C03170, the crate a Bomber took
    /* 0xF030 */ char unk_F030[0x28];
    /* 0xF058 */ s32 unk_F058; // where MM3D keeps ObjSkateblock's file-level D_80A22A10, the blocks the player is on
    /* 0xF05C */ s32 unk_F05C; // the next block's number in unk_F058, 0 to 31 (FUN_004aa088)
    /* 0xF060 */ char unk_F060[0x4];
    /* 0xF064 */ s32 unk_F064; // where MM3D keeps EnBal's file-level sGetItemPending, a map is being given
    /* 0xF068 */ char unk_F068[0xC];
    /* 0xF074 */ s32 sModFromLosingTime; // where MM3D keeps EnSyatekiMan_Town_RunGame's static
    /* 0xF078 */ char unk_F078[0x4];
    /* 0xF07C */ s32 sCurrentRing; // where MM3D keeps EnTwig's file-level sCurrentRing, the ring to fly through
    /* 0xF080 */ s16 sRingCount;   // and the race's ring count (EnTwig's sRingCount)
    /* 0xF082 */ s16 sRingNotCollected[25];                     // and EnTwig's sRingNotCollected
    /* 0xF0B4 */ struct BgIcefloe* sIcefloeSpawnedInstances[3]; // where MM3D keeps BgIcefloe's sSpawnedInstances
    /* 0xF0C0 */ s8 sIcefloeNumberSpawned;                      // and its numberSpawned
    /* 0xF0C1 */ char unk_F0C1[0x1];
    /* 0xF0C2 */ RacetrackDogInfo sSelectedRacetrackDogInfo; // where MM3D keeps EnDg's file-level one
    /* 0xF0C8 */ char unk_F0C8[0x4];
    /* 0xF0CC */ struct Actor* D_80B5E884; // where MM3D keeps EnOt's file-level D_80B5E884, the first seahorse
    /* 0xF0D0 */ struct EnOt* D_80B5E888;  // and EnOt's D_80B5E888, the seahorse waiting to be paired
    /* 0xF0D4 */ char unk_F0D4[0x2];
    /* 0xF0D6 */ u8 sIsInGiantMode; // where MM3D keeps Boss02's file-level sIsInGiantMode (FUN_00333c4c)
    /* 0xF0D7 */ char unk_F0D7[0x1];
    /* 0xF0D8 */ f32 sGiantModeScaleFactor;             // and its sGiantModeScaleFactor
    /* 0xF0DC */ struct Boss02* sRedTwinmold;           // its sRedTwinmold
    /* 0xF0E0 */ struct Boss02* sBlueTwinmold;          // its sBlueTwinmold
    /* 0xF0E4 */ struct Boss02* sTwinmoldBattleHandler; // and its sTwinmoldBattleHandler (0x34A8A0)
    /* 0xF0E8 */ char unk_F0E8[0x1E04];
    /* 0x10EEC */ s32 sPoolHitByIceArrow; // where MM3D keeps EnWizFire's file-level sPoolHitByIceArrow
    /* 0x10EF0 */ char unk_10EF0[0x4];
    /* 0x10EF4 */ u8 unk_10EF4; // where MM3D keeps EnInvadepoh's file-level sInvasionState
    /* 0x10EF5 */ char unk_10EF5[0x23];
    /* 0x10F18 */ u8 invadepohAlienStateFlags[8]; // and its sAlienStateFlags
    /* 0x10F20 */ char unk_10F20[0x4];
    /* 0x10F24 */ EnInvadepohEffect invadepohEffects[10]; // where MM3D keeps EnInvadepoh's file-level sEffects
    /* 0x10FC4 */ void* unk_10FC4;
    /* 0x10FC8 */ char unk_10FC8[0x4];
    /* 0x10FCC */ Actor* unk_10FCC; // the actor FUN_00334154 makes
    /* 0x10FD0 */ char unk_10FD0[0x2];
    /* 0x10FD2 */ u8 unk_10FD2; // set once no message is open (FUN_00384274)
    /* 0x10FD3 */ char unk_10FD3[0x1];
    /* 0x10FD4 */ s16 unk_10FD4; // a cutscene id (FUN_004ff9ac)
    /* 0x10FD6 */ s16 unk_10FD6; // a cutscene id (FUN_00503994)
    /* 0x10FD8 */ char unk_10FD8[0x4];
    /* 0x10FDC */ s32 sMa4FrameCounter; // where MM3D keeps EnMa4_HorsebackGameEnd's static sFrameCounter
    /* 0x10FE0 */ char unk_10FE0[0xA];
    /* 0x10FEA */ s16 sMa4PoppedBalloonCounter; // where MM3D keeps EnMa4's file-level D_80AC0258
    /* 0x10FEC */ u16 sMa4CueId;                // where MM3D keeps EnMa4's file-level sCueId
    /* 0x10FEE */ char unk_10FEE[0x1];
    /* 0x10FEF */ u8 unk_10FEF[4]; // 0xFF is a free entry (EnBombers_Init)
    /* 0x10FF3 */ char unk_10FF3[0x1];
    /* 0x10FF4 */ u8 unk_10FF4; // whether FUN_004a6c20 turns its actor's collision off
    /* 0x10FF5 */ char unk_10FF5[0x13];
    /* 0x11008 */ struct Unk60A214* unk_11008; // entries of 0x2594 bytes, FUN_0060a214 indexes it
    /* 0x1100C */ u8 unk_1100C;                // FUN_0060a234 clears it when it frees unk_11008
    /* 0x1100D */ char unk_1100D[0x3];
    /* 0x11010 */ char unk_11010[0x4]; // the screen at 0x63A924 passes it to FUN_00198708 when it closes
} PlayState;

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64play.h.
#define GET_PLAYER(play) ((Player*)(play)->actorCtx.actorLists[ACTORCAT_PLAYER].head)
#define GET_FIRST_ENEMY(play) ((Actor*)(play)->actorCtx.actorLists[ACTORCAT_ENEMY].head)
#define GET_ACTIVE_CAM(play) ((play)->cameraPtrs[(play)->activeCamId])

// MM3D's: a slot's loaded object, or NULL for a slot out of range or not loaded.
static inline ObjectEntry* Object_GetLoadedEntry(PlayState* play, u8 slot) {
    if (slot >= OBJECT_SLOT_MAX) {
        return NULL;
    }
    if (play->objectCtx.slots[slot].size == 0) {
        return NULL;
    }
    return &play->objectCtx.slots[slot];
}

// MM3D's: the archive of the actor's object, FUN_0048e800 out of line; most actors' Inits inline it before
// ZARInfo_GetCMBByIndex. A slot that is not loaded gives the archive of a NULL entry, as the game's code does.
static inline ZARInfo* Actor_GetObjectZARInfo(Actor* actor, PlayState* play) {
    return &Object_GetLoadedEntry(play, actor->objectSlot)->zarInfo;
}

// Play_Main's call of Play_Draw (docs/frame.md), from the function's start.
#define PLAY_MAIN_DRAW_CALL 0x160
// Graph_DrawFrame's call of the frame end (Graph_FrameEnd, docs/frame.md), from its start.
#define GRAPH_DRAW_FRAME_END_CALL 0xA04
// Target_Draw's turn of the arrow (docs/actors.md "The target arrow"), from its start: the angle
// moved to s0, then made a float.
#define TARGET_DRAW_ARROW_TURN_MOVE 0x814
#define TARGET_DRAW_ARROW_TURN_CONVERT 0x820
// The arrow's turn each tick, in binary angles.
#define TARGET_ARROW_TURN_STEP 3000

// Pictograph_IsOn's word: 1 while the pictograph box's view is up.
extern int16_t gPictographOn; // 0x0068D302

extern PlayState* gPlayState; // 0x00667890

#endif
