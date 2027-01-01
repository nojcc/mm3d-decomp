// The doors that open by a knob. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Door/z_en_door.h, as far as SubS_FindScheduleDoor (z_sub_s.cpp) and z_en_door.cpp read it.
// MM3D's door has an Actor where mm's KnobDoorActor has a DynaPolyActor: animIndex to dlIndex follow it, before
// doorType (0x1FC, mm's 0x1A4), and the skeleton is after actionFunc, at 0x210.
#ifndef MM3D_Z_EN_DOOR_H
#define MM3D_Z_EN_DOOR_H

#include "global.h"
#include "unk_59debc.h"

#ifdef __cplusplus
extern "C" {
#endif

// EnDoorType
#define ENDOOR_TYPE_LOCKED 1
#define ENDOOR_TYPE_AJAR 4
#define ENDOOR_TYPE_SCHEDULE 5 // a door that schedule actors open

#define DOOR_AJAR_SLAM_RANGE 120.0f

struct EnDoor;

typedef void (*EnDoorActionFunc)(struct EnDoor*, PlayState*);

typedef struct EnDoor {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 animIndex;
    /* 0x1F9 */ u8 requestOpen;
    /* 0x1FA */ s8 objectSlot;
    /* 0x1FB */ s8 dlIndex;
    /* 0x1FC */ u8 doorType; // EnDoorType enum
    /* 0x1FD */ union {
        u8 data;         // generic
        u8 halfDayCheck; // ENDOOR_TYPE_WHOLE_DAY, ENDOOR_TYPE_DAY and ENDOOR_TYPE_NIGHT
        u8 switchFlag;   // ENDOOR_TYPE_LOCKED
        u8 schType;      // ENDOOR_TYPE_SCHEDULE
        u8 frameType;    // ENDOOR_TYPE_FRAMED
    } typeVar;
    /* 0x1FE */ u8 lockTimer;
    /* 0x1FF */ s8 openTimer; // where EnPamera's func_80BD9338 sets it
    /* 0x200 */ char unk_200[0x4];
    /* 0x204 */ u32 unk_204; // a sound played 8 frames before the open frame, none if 0
    /* 0x208 */ u32 unk_208; // the sound played at the open frame
    /* 0x20C */ EnDoorActionFunc actionFunc;
    /* 0x210 */ SkelAnime skelAnime;
    /* 0x29C */ SkelJoint jointTable[4];
    /* 0x36C */ SkelJoint morphTable[4];
    /* 0x43C */ char unk_43C[0x4];
    /* 0x440 */ Unk59DEBC unk_440; // MM3D's: the models of a locked door
} EnDoor;

// 0x576C58, mm's EnDoor_Open.
void FUN_00576c58(EnDoor* self, PlayState* play);

s32 FUN_00228510(s8* pValue, s8 target, s8 step);             // 0x228510: mm's Math_StepToC
void FUN_00589d30(EnDoor* self, PlayState* play);             // 0x589D30, mm's EnDoor_Idle
void EnDoor_WaitForObject(EnDoor* self, PlayState* play);     // 0x2CDDEC
void EnDoor_OpenScheduleActor(EnDoor* self, PlayState* play); // 0x3EB3FC
void EnDoor_AjarWait(EnDoor* self, PlayState* play);          // 0x30F384
void EnDoor_AjarOpen(EnDoor* self, PlayState* play);          // 0x30F338
void EnDoor_AjarClose(EnDoor* self, PlayState* play);         // 0x341F54

#ifdef __cplusplus
}
#endif

#endif
