// The sun switch. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Lightswitch/z_obj_lightswitch.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_LIGHTSWITCH_H
#define MM3D_Z_OBJ_LIGHTSWITCH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjLightswitch;

typedef void (*ObjLightswitchActionFunc)(struct ObjLightswitch*, PlayState*);
typedef void (*ObjLightswitchSetupFunc)(struct ObjLightswitch*);

typedef struct ObjLightswitch {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x7C];
    /* 0x274 */ ObjLightswitchActionFunc actionFunc;
    /* 0x278 */ s16 colorR;
    /* 0x27A */ s16 colorG;
    /* 0x27C */ s16 colorB;
    /* 0x27E */ s16 colorAlpha;
    /* 0x280 */ s16 edgeRot;
    /* 0x282 */ s16 edgeRotSpeed;
    /* 0x284 */ s8 colorShiftTimer;
    /* 0x285 */ s8 hitState;
    /* 0x286 */ s8 faceState;
    /* 0x287 */ u8 previousACFlags;
    /* 0x288 */ ObjLightswitchSetupFunc setupFunc;
    /* 0x28C */ s8 switchFlagSetType; // 1 or 0, to set or unset the switch flag
    /* 0x28D */ s8 cutsceneTimer;
} ObjLightswitch;

// The switch's face; MM3D's waking face is 2 (mm's 1).
#define LIGHTSWITCH_FACE_ASLEEP 0
#define LIGHTSWITCH_FACE_WAKING 2

#define LIGHTSWITCH_TYPE_REGULAR 0
#define LIGHTSWITCH_TYPE_FLIP 1
#define LIGHTSWITCH_TYPE_FAKE 3

#define LIGHTSWITCH_GET_TYPE(thisx) (((thisx)->params >> 4) & 0x3)
#define LIGHTSWITCH_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 8) & 0x7F)

void ObjLightSwitch_Disabled(ObjLightswitch* self, PlayState* play);   // 0x2AA854
void ObjLightswitch_PlayCinema(ObjLightswitch* self, PlayState* play); // 0x341628
void ObjLightSwitch_SetupAsleep(ObjLightswitch* self);                 // 0x3BDD38
void ObjLightSwitch_SetupFade(ObjLightswitch* self);                   // 0x3EA5DC
void ObjLightSwitch_Asleep(ObjLightswitch* self, PlayState* play);     // 0x2AA6D8
void ObjLightSwitch_Fade(ObjLightswitch* self, PlayState* play);       // 0x2CC2B8
void ObjLightswitch_Idle(ObjLightswitch* self, PlayState* play);       // 0x2AB6F4

void FUN_003bed80(ObjLightswitch* self); // 0x3BED80, mm's ObjLightswitch_SetupIdle

#ifdef __cplusplus
}
#endif

#endif
