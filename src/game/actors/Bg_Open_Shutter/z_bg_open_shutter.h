// A sliding door opened in a cutscene. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Open_Shutter/z_bg_open_shutter.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_OPEN_SHUTTER_H
#define MM3D_Z_BG_OPEN_SHUTTER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "game/actors/Door_Shutter/z_door_shutter.h"

struct BgOpenShutter;

typedef void (*BgOpenShutterActionFunc)(struct BgOpenShutter*, PlayState*);

typedef struct BgOpenShutter {
    /* 0x000 */ SlidingDoorActor slidingDoor;
    /* 0x210 */ BgOpenShutterActionFunc actionFunc;
    /* 0x214 */ s32 unk_164; // mm's name, after its offset there
    /* 0x218 */ void* model; // FUN_001f4fec's
} BgOpenShutter;

typedef enum BgOpenShutterDoorState {
    /* 1 */ BGOPENSHUTTER_DOOR_OPEN = 1,
    /* 2 */ BGOPENSHUTTER_DOOR_CLOSED
} BgOpenShutterDoorState;

#define NA_SE_EV_SLIDE_DOOR_OPEN 0x100026A
#define NA_SE_EV_SLIDE_DOOR_CLOSE 0x1000272

extern InitChainEntry sBgOpenShutterInitChain[]; // 0x0065E108, mm's sInitChain

void func_80ACAD88(BgOpenShutter* self, PlayState* play); // 0x58DB28
void func_80ACAE5C(BgOpenShutter* self, PlayState* play); // 0x57D490
void func_80ACAEF0(BgOpenShutter* self, PlayState* play); // 0x258D00

#ifdef __cplusplus
}
#endif

#endif
