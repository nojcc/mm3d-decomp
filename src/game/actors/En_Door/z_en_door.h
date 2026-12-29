// The doors that open by a knob. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Door/z_en_door.h, as far as SubS_FindScheduleDoor (z_sub_s.cpp) reads it. MM3D's
// doorType is at 0x1FC (mm's 0x1A4), so the layout before it is not mm's KnobDoorActor.
#ifndef MM3D_Z_EN_DOOR_H
#define MM3D_Z_EN_DOOR_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENDOOR_TYPE_SCHEDULE 5 // EnDoorType: a door that schedule actors open

struct EnDoor;

typedef void (*EnDoorActionFunc)(struct EnDoor*, PlayState*);

typedef struct EnDoor {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ u8 doorType; // EnDoorType enum
    /* 0x1FD */ union {
        u8 data;         // generic
        u8 halfDayCheck; // ENDOOR_TYPE_WHOLE_DAY, ENDOOR_TYPE_DAY and ENDOOR_TYPE_NIGHT
        u8 switchFlag;   // ENDOOR_TYPE_LOCKED
        u8 schType;      // ENDOOR_TYPE_SCHEDULE
        u8 frameType;    // ENDOOR_TYPE_FRAMED
    } typeVar;
    /* 0x1FE */ char unk_1FE[0x1];
    /* 0x1FF */ s8 openTimer; // where EnPamera's func_80BD9338 sets it
    /* 0x200 */ char unk_200[0xC];
    /* 0x20C */ EnDoorActionFunc actionFunc;
} EnDoor;

s32 FUN_00228510(s8* pValue, s8 target, s8 step);             // 0x228510: mm's Math_StepToC
void FUN_00589d30(EnDoor* self, PlayState* play);             // 0x589D30, mm's EnDoor_Idle
void EnDoor_OpenScheduleActor(EnDoor* self, PlayState* play); // 0x3EB3FC

#ifdef __cplusplus
}
#endif

#endif
