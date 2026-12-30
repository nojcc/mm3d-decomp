// A Cucco chick. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Nwc/z_en_nwc.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_NWC_H
#define MM3D_Z_EN_NWC_H

#include "global.h"
#include "grezzo/class_0063a3b8.h"
#include "game/actors/En_Niw/z_en_niw.h"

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

struct EnNwc;
typedef void (*EnNwcActionFunc)(struct EnNwc*, PlayState*);

typedef struct EnNwc {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime niwSkeleton; // mm's, for the chick once grown
    /* 0x288 */ SkelJoint jointTable[NIW_LIMB_MAX];
    /* 0x45C */ SkelJoint morphTable[NIW_LIMB_MAX];
    /* 0x630 */ Unk63A3B8 skelAnime; // the chick's own: FUN_0060a69c and FUN_005a9350 take it
    /* 0x690 */ char unk_690[0x78];
    /* 0x708 */ s8 niwObjectSlot;
    /* 0x709 */ s8 nwcObjectIndex;
    /* 0x70A */ char unk_70A[0xA];
    /* 0x714 */ s16 stateTimer;
    /* 0x716 */ union {     // mm's union at its 0x256
        s16 transformTimer; // cleared when the chick starts following
        s16 fallingRotY;    // the yaw EnNwc_Turn turns to
    };
    /* 0x718 */ s16 randomRot;
    /* 0x71A */ s16 state; // EnNwcState
    /* 0x71C */ char unk_71C[0x8];
    /* 0x724 */ u8 unk_724; // 0 from the init, 1 once niwSkeleton is made
    /* 0x725 */ char unk_725[0x3];
    /* 0x728 */ EnNwcActionFunc actionFunc;
} EnNwc;

void EnNwc_ChangeState(EnNwc* self, s16 newState); // 0x26BC1C
void EnNwc_Turn(EnNwc* self, PlayState* play);     // 0x286B44
void EnNwc_ToggleState(EnNwc* self);
void EnNwc_LoadNiwSkeleton(EnNwc* self, PlayState* play); // 0x25EA2C
void FUN_00588fc8(EnNwc* self, PlayState* play);          // mm's EnNwc_CheckForBreman by its place in the switch
void FUN_002583f0(EnNwc* self, PlayState* play);          // mm's EnNwc_Follow likewise
void FUN_0058ea60(EnNwc* self, PlayState* play);          // mm's EnNwc_HopForward likewise
void FUN_002ac9c0(EnNwc* self, PlayState* play);          // mm's EnNwc_RunAway likewise

#ifdef __cplusplus
}
#endif

#endif
