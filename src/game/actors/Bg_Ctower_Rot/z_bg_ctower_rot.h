// The Clock Tower interior's rotating corridor and its stone doors. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ctower_Rot/z_bg_ctower_rot.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_CTOWER_ROT_H
#define MM3D_Z_BG_CTOWER_ROT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgCtowerRot;

typedef void (*BgCtowerRotActionFunc)(struct BgCtowerRot*, PlayState*);

typedef enum BgCtowerRotType {
    /* 0 */ BGCTOWERROT_CORRIDOR,
    /* 1 */ BGCTOWERROT_STONE_DOOR_MAIN,
    /* 2 */ BGCTOWERROT_STONE_DOOR
} BgCtowerRotType;

typedef struct BgCtowerRot {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgCtowerRotActionFunc actionFunc;
    /* 0x210 */ f32 unk160; // mm's name, after its offset there
    /* 0x214 */ f32 timer;
    /* 0x218 */ void* model; // MM3D's: the door's or corridor's model (FUN_001f4fec)
} BgCtowerRot;

#define NA_SE_EV_STONEDOOR_STOP 0x10002E9
#define NA_SE_EV_STONE_STATUE_OPEN 0x1000274 // without SFX_FLAG, as mm's call takes it out

void BgCtowerRot_DoorClose(BgCtowerRot* self, PlayState* play);      // 0x5612C4
void BgCtowerRot_DoorDoNothing(BgCtowerRot* self, PlayState* play);  // 0x570AC0
void BgCtowerRot_CorridorRotate(BgCtowerRot* self, PlayState* play); // 0x27F4A8
void BgCtowerRot_DoorIdle(BgCtowerRot* self, PlayState* play);       // 0x304A74
void BgCtowerRot_SetupDoorClose(BgCtowerRot* self, PlayState* play); // 0x3E7B78
void BgCtowerRot_Init(Actor* thisx, PlayState* play);                // 0x472F0C
void BgCtowerRot_Draw(Actor* thisx, PlayState* play);                // 0x4B1B1C
void FUN_004730a4(Actor* thisx, PlayState* play);                    // 0x4730A4, mm's BgCtowerRot_Destroy

#ifdef __cplusplus
}
#endif

#endif
