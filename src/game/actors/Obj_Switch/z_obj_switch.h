// A floor, eye or crystal switch. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Switch/z_obj_switch.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_SWITCH_H
#define MM3D_Z_OBJ_SWITCH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjSwitch;

typedef void (*ObjSwitchActionFunc)(struct ObjSwitch*, PlayState*);
typedef void (*ObjSwitchSetupActionFunc)(struct ObjSwitch*);

typedef struct ObjSwitch {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjSwitchActionFunc actionFunc;
    /* 0x210 */ s16 floorSwitchReleaseTimer;
    /* 0x212 */ s16 disableCrystalSwitchTimer;
    /* 0x214 */ s8 eyeTexIndex;
    /* 0x215 */ s8 sfxTimer;
    /* 0x218 */ s32 crystalAnimTimer;
    /* 0x21C */ Color_RGB8 color;
    /* 0x21F */ u8 collisionFlags;
    /* 0x220 */ s8 floorSwitchPlayerSnapState;
    /* 0x221 */ s8 nextSwitchFlagState;
    /* 0x222 */ s8 isPlayingCutscene;
    /* 0x224 */ ObjSwitchSetupActionFunc setupFunc;
} ObjSwitch;

typedef enum ObjSwitchSubType {
    /* 0 */ OBJSWITCH_SUBTYPE_ONCE,
    /* 1 */ OBJSWITCH_SUBTYPE_TOGGLE,
    /* 2 */ OBJSWITCH_SUBTYPE_RESET,
    /* 3 */ OBJSWITCH_SUBTYPE_RESET_INVERTED
} ObjSwitchSubType;

#define OBJ_SWITCH_GET_SUBTYPE(thisx) ((thisx)->params >> 4 & 7)

void ObjSwitch_SetSwitchFlagState(ObjSwitch* self, PlayState* play, s32 setFlag); // 0x3477E4
void ObjSwitch_TryPlayCutscene(ObjSwitch* self, PlayState* play);                 // 0x2D22A4
void ObjSwitch_LargeFloorSwitchPushDown(ObjSwitch* self, PlayState* play);        // 0x345BC4

#ifdef __cplusplus
}
#endif

#endif
