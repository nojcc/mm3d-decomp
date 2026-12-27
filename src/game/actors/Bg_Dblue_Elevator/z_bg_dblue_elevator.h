// Great Bay Temple's elevator actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Dblue_Elevator/z_bg_dblue_elevator.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_DBLUE_ELEVATOR_H
#define MM3D_Z_BG_DBLUE_ELEVATOR_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BG_DBLUE_ELEVATOR_GET_INDEX(thisx) (((thisx)->params >> 8) & 3)
#define BG_DBLUE_ELEVATOR_GET_SWITCH_FLAG(thisx, x) (((thisx)->params + (x)) & 0x7F)

typedef enum BgDblueElevatorWaterFlow {
    /* 0 */ BG_DBLUE_ELEVATOR_WATER_FLOW_STOPPED,
    /* 1 */ BG_DBLUE_ELEVATOR_WATER_FLOW_FORWARD,
    /* 2 */ BG_DBLUE_ELEVATOR_WATER_FLOW_REVERSED,
    /* 3 */ BG_DBLUE_ELEVATOR_WATER_FLOW_BOTH_DIRECTIONS
} BgDblueElevatorWaterFlow;

struct BgDblueElevator;

typedef void (*BgDblueElevatorActionFunc)(struct BgDblueElevator*, PlayState*);
typedef s32 (*BgDblueElevatorWaterFlowFunc)(struct BgDblueElevator*, PlayState*);

typedef struct BgDblueElevatorStruct1 {
    /* 0x00 */ s32 isHorizontal;
    /* 0x04 */ BgDblueElevatorWaterFlowFunc getWaterFlow;
    /* 0x08 */ f32 targetPosOffset;
    /* 0x0C */ s8 pauseDuration;
    /* 0x0D */ s8 initialDirection;
    /* 0x0E */ char unk_0E[0x2];
    /* 0x10 */ f32 accelerationStep;
    /* 0x14 */ f32 decelerationStep;
    /* 0x18 */ f32 targetPosStep;
} BgDblueElevatorStruct1; // size = 0x1C

// The init chain sits 0x70 bytes after the four entries, so one symbol covers both.
typedef struct BgDblueElevatorData {
    /* 0x00 */ BgDblueElevatorStruct1 entries[4];
    /* 0x70 */ InitChainEntry chain;
} BgDblueElevatorData;

typedef struct BgDblueElevator {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgDblueElevatorActionFunc actionFunc;
    /* 0x210 */ f32 posStep;
    /* 0x214 */ char unk_214[0x4];
    /* 0x218 */ s8 direction;
    /* 0x219 */ s8 activationTimer;
    /* 0x21A */ s8 pauseTimer;
    /* 0x21B */ s8 isWithinWaterBoxXZ;
    /* 0x21C */ f32 waterSurfacePosY;
    /* 0x220 */ void* model;
} BgDblueElevator;

extern BgDblueElevatorData sBgDblueElevatorData; // 0x65C8AC

void BgDblueElevator_Init(Actor* thisx, PlayState* play);                    // 0x4D4424
void BgDblueElevator_WaitActivation(BgDblueElevator* self, PlayState* play); // 0x58DE90
void BgDblueElevator_Move(BgDblueElevator* self, PlayState* play);           // 0x590204
void BgDblueElevator_Pause(BgDblueElevator* self, PlayState* play);          // 0x583838
void BgDblueElevator_SetupMove(BgDblueElevator* self);                       // 0x313DA4

#ifdef __cplusplus
}
#endif

#endif
