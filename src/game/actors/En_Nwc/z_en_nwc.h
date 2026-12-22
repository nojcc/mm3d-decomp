// A Cucco chick. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Nwc/z_en_nwc.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_NWC_H
#define MM3D_Z_EN_NWC_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EnNwcState {
    /* -1 */ NWC_STATE_NIW_LOADED = -1, // set after loading object_niw
    /*  0 */ NWC_STATE_CHECK_BREMAN,    // checking for breman mask
    /*  1 */ NWC_STATE_TURNING,         // turning to face a new direction to explore
    /*  2 */ NWC_STATE_HOPPING_FORWARD, // hopping to go explore
    /*  3 */ NWC_STATE_FOLLOWING,       // following the player
    /*  4 */ NWC_STATE_RUNNING          // running from the player after failed breman march
} EnNwcState;

typedef struct EnNwc {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x51C];
    /* 0x714 */ s16 stateTimer;
    /* 0x716 */ s16 fallingRotY; // mm's union at its 0x256
    /* 0x718 */ s16 randomRot;
    /* 0x71A */ s16 state; // EnNwcState
} EnNwc;

void EnNwc_ChangeState(EnNwc* self, s16 newState); // 0x26BC1C
void EnNwc_Turn(EnNwc* self, PlayState* play);     // 0x286B44
void EnNwc_ToggleState(EnNwc* self);

#ifdef __cplusplus
}
#endif

#endif
