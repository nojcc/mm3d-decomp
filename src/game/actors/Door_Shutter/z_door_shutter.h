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
    /* 7 */ DOORSHUTTER_TYPE_7 = 7
} DoorShutterType;

s32 func_808A0E28(DoorShutter* self, PlayState* play);  // 0x4E050C
void func_808A1784(DoorShutter* self, PlayState* play); // 0x3853A8
void func_80122F28(Player* player);                     // 0x4D333C

#ifdef __cplusplus
}
#endif

#endif
