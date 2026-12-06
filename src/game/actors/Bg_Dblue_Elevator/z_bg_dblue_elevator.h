// Great Bay Temple's elevator actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Dblue_Elevator/z_bg_dblue_elevator.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_DBLUE_ELEVATOR_H
#define MM3D_Z_BG_DBLUE_ELEVATOR_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BG_DBLUE_ELEVATOR_GET_SWITCH_FLAG(thisx, x) (((thisx)->params + (x)) & 0x7F)

typedef enum BgDblueElevatorWaterFlow {
    /* 0 */ BG_DBLUE_ELEVATOR_WATER_FLOW_STOPPED,
    /* 1 */ BG_DBLUE_ELEVATOR_WATER_FLOW_FORWARD,
    /* 2 */ BG_DBLUE_ELEVATOR_WATER_FLOW_REVERSED,
    /* 3 */ BG_DBLUE_ELEVATOR_WATER_FLOW_BOTH_DIRECTIONS
} BgDblueElevatorWaterFlow;

typedef struct BgDblueElevator {
    /* 0x000 */ DynaPolyActor dyna;
} BgDblueElevator; // size = 0x208 (at least)

#ifdef __cplusplus
}
#endif

#endif
