// A shutter door, raised when a room is cleared. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Door_Shutter/z_door_shutter.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DOOR_SHUTTER_H
#define MM3D_Z_DOOR_SHUTTER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SlidingDoorActor {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ s16 unk_15C; // mm's name, after its offset there
    /* 0x20E */ s16 unk_15E; // likewise
} SlidingDoorActor;

struct DoorShutter;

typedef void (*DoorShutterActionFunc)(struct DoorShutter*, PlayState*);

typedef struct DoorShutter {
    /* 0x000 */ SlidingDoorActor slidingDoor;
    /* 0x210 */ s16 csId;
    /* 0x212 */ u8 doorType;
    /* 0x213 */ u8 unk_163; // mm's name, after its offset there
    /* 0x214 */ u8 unk_164; // likewise
    /* 0x215 */ s8 objectSlot;
    /* 0x216 */ s8 unk_166;  // mm's name, after its offset there
    /* 0x217 */ s8 unk_167;  // likewise
    /* 0x218 */ f32 unk_168; // likewise
    /* 0x21C */ DoorShutterActionFunc actionFunc;
} DoorShutter;

typedef enum DoorShutterType {
    /* 0 */ DOORSHUTTER_TYPE_0,
    /* 1 */ DOORSHUTTER_TYPE_1,
    /* 2 */ DOORSHUTTER_TYPE_2,
    /* 3 */ DOORSHUTTER_TYPE_3,
    /* 4 */ DOORSHUTTER_TYPE_4,
    /* 5 */ DOORSHUTTER_TYPE_BOSS_DOOR,
    /* 6 */ DOORSHUTTER_TYPE_6,
    /* 7 */ DOORSHUTTER_TYPE_7
} DoorShutterType;

#define DOORSHUTTER_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

typedef struct ShutterObjectInfo {
    /* 0x0 */ s16 objectId;
    /* 0x2 */ u8 index1;
    /* 0x3 */ u8 index2;
} ShutterObjectInfo; // size = 0x4

extern ShutterObjectInfo D_808A2180[]; // 0x0066A8C4

s32 func_808A0E28(DoorShutter* self, PlayState* play);         // 0x4E050C
void func_808A1784(DoorShutter* self, PlayState* play);        // 0x3853A8
void func_808A0F88(DoorShutter* self, PlayState* play);        // 0x4464A8
void func_808A1080(DoorShutter* self, PlayState* play);        // 0x5417DC
void func_808A1090(DoorShutter* self, PlayState* play);        // 0x58CE20
void func_808A1548(DoorShutter* self, PlayState* play);        // 0x385530
void func_808A1618(DoorShutter* self, PlayState* play);        // 0x491E14
s32 DoorShutter_SetupDoor(DoorShutter* self, PlayState* play); // 0x318344
void func_808A1C50(DoorShutter* self, PlayState* play);        // 0x30E6F0
s32 func_800F22C4(s16 csId, struct Actor* actor);              // 0x43AE00

#define NA_SE_EV_METALDOOR_CLOSE 0x10002B0 // SFX_FLAG folded in
#define NA_SE_EV_METALDOOR_OPEN 0x10002AF  // SFX_FLAG folded in

static inline void DoorShutter_SetupAction(DoorShutter* self, DoorShutterActionFunc actionFunc) {
    self->actionFunc = actionFunc;
    self->unk_167 = 0;
}

static inline s32 func_808A1478(DoorShutter* self, PlayState* play, f32 arg2) {
    f32 temp = 1.0f - arg2;

    if (temp == self->unk_168) {
        if (arg2 == 1.0f) {
            Actor_PlaySfx(&self->slidingDoor.dyna.actor, NA_SE_EV_METALDOOR_CLOSE);
        } else {
            Actor_PlaySfx(&self->slidingDoor.dyna.actor, NA_SE_EV_METALDOOR_OPEN);
        }

        if ((self->csId != CS_ID_NONE) && (CutsceneManager_GetCurrentCsId() == self->csId)) {
            Player_SetCsAction(play, &self->slidingDoor.dyna.actor, PLAYER_CSACTION_1);
        }
    }

    if (Math_StepToF(&self->unk_168, arg2, 0.2f)) {
        return true;
    }
    return false;
}

#ifdef __cplusplus
}
#endif

#endif
