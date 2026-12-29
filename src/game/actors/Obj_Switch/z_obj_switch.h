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
typedef void (*ObjSwitchDrawFunc)(struct ObjSwitch*, PlayState*);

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
    /* 0x228 */ union { // the crystal switches' sphere, the eye and rusty floor switches' triangles
        ColliderJntSph colliderJntSph;
        ColliderTris colliderTris;
    };
    /* 0x248 */ union {
        ColliderJntSphElement colliderJntSphElements[1];
        ColliderTrisElement colliderTrisElements[2];
    };
    /* 0x300 */ f32 floorSwitchUpScale;
    /* 0x304 */ f32 floorSwitchDownScale;
    /* 0x308 */ char unk_308[0x10];
    /* 0x318 */ Model* unk_318; // MM3D's: the crystal switches' model
    /* 0x31C */ char unk_31C[0x6];
    /* 0x322 */ u8 unk_322; // MM3D's: while set, ObjSwitch_FloorSwitchDown disables the switch's collision each frame
} ObjSwitch;

typedef enum ObjSwitchType {
    /* 0 */ OBJSWITCH_TYPE_FLOOR,
    /* 1 */ OBJSWITCH_TYPE_FLOOR_RUSTY,
    /* 2 */ OBJSWITCH_TYPE_EYE,
    /* 3 */ OBJSWITCH_TYPE_CRYSTAL,
    /* 4 */ OBJSWITCH_TYPE_CRYSTAL_TARGETABLE,
    /* 5 */ OBJSWITCH_TYPE_FLOOR_LARGE
} ObjSwitchType;

typedef enum ObjSwitchSubType {
    /* 0 */ OBJSWITCH_SUBTYPE_ONCE,
    /* 1 */ OBJSWITCH_SUBTYPE_TOGGLE,
    /* 2 */ OBJSWITCH_SUBTYPE_RESET,
    /* 3 */ OBJSWITCH_SUBTYPE_RESET_INVERTED,
    /* 4 */ OBJSWITCH_SUBTYPE_SYNC
} ObjSwitchSubType;

#define OBJ_SWITCH_GET_TYPE(thisx) ((thisx)->params & 7)
#define OBJ_SWITCH_GET_SUBTYPE(thisx) ((thisx)->params >> 4 & 7)
#define OBJ_SWITCH_GET_SWITCH_FLAG(thisx) ((thisx)->params >> 8 & 0x7F)
#define OBJ_SWITCH_IS_FROZEN(thisx) ((thisx)->params >> 7 & 1)
#define OBJ_SWITCH_UNSET_FROZEN(thisx) ((thisx)->params &= ~(1 << 7))

void ObjSwitch_SetSwitchFlagState(ObjSwitch* self, PlayState* play, s32 setFlag); // 0x3477E4
s32 FUN_002f1afc(ObjSwitch* self);                                                // 0x2F1AFC: mm's IsEyeSwitchHit
void FUN_003ec8fc(ObjSwitch* self);                                               // 0x3EC8FC
void ObjSwitch_TryPlayCutscene(ObjSwitch* self, PlayState* play);                 // 0x2D22A4
void ObjSwitch_LargeFloorSwitchPushDown(ObjSwitch* self, PlayState* play);        // 0x345BC4
void ObjSwitch_FloorSwitchUp(ObjSwitch* self, PlayState* play);                   // 0x288C40
void ObjSwitch_FloorSwitchPushDownInit(ObjSwitch* self);                          // 0x3C1644
void ObjSwitch_FloorSwitchPushDown(ObjSwitch* self, PlayState* play);             // 0x2AE5C8
void ObjSwitch_FloorSwitchDown(ObjSwitch* self, PlayState* play);                 // 0x25FC74
void ObjSwitch_FloorSwitchRiseUpInit(ObjSwitch* self);                            // 0x386BE8
void ObjSwitch_FloorSwitchRiseUp(ObjSwitch* self, PlayState* play);               // 0x28900C
void ObjSwitch_FloorSwitchUpInit(ObjSwitch* self);                                // 0x386BB8
void ObjSwitch_EyeSwitchUnfrozen(ObjSwitch* self, PlayState* play);               // 0x34595C
void ObjSwitch_EyeSwitchOpenInit(ObjSwitch* self);                                // 0x386BD0
void ObjSwitch_EyeSwitchOpen(ObjSwitch* self, PlayState* play);                   // 0x288E50
void ObjSwitch_EyeSwitchClosing(ObjSwitch* self, PlayState* play);                // 0x2D2158
void ObjSwitch_EyeSwitchClosed(ObjSwitch* self, PlayState* play);                 // 0x25FDD0
void FUN_003c1634(ObjSwitch* self);                                               // 0x3C1634
void ObjSwitch_EyeSwitchOpening(ObjSwitch* self, PlayState* play);                // 0x2AE560
void ObjSwitch_CrystalSwitchOffInit(ObjSwitch* self);                             // 0x3C1624
void ObjSwitch_CrystalSwitchOff(ObjSwitch* self, PlayState* play);                // 0x2AE404
void ObjSwitch_CrystalSwitchTurnOn(ObjSwitch* self, PlayState* play);             // 0x3EC90C
void ObjSwitch_CrystalSwitchOn(ObjSwitch* self, PlayState* play);                 // 0x288F00
void ObjSwitch_CrystalSwitchTurnOff(ObjSwitch* self, PlayState* play);            // 0x3EC990
void FUN_004b00f0(ObjSwitch* self);                     // 0x4B00F0 (mm's ObjSwitch_CrystalSwitchTurnOnInit)
void FUN_004b0100(ObjSwitch* self);                     // 0x4B0100 (mm's ObjSwitch_CrystalSwitchTurnOffInit)
void ObjSwitch_LargeFloorSwitchUpInit(ObjSwitch* self); // 0x4185FC
void ObjSwitch_LargeFloorSwitchUp(ObjSwitch* self, PlayState* play);     // 0x314C24
void ObjSwitch_LargeFloorSwitchDown(ObjSwitch* self, PlayState* play);   // 0x2D24D0
void ObjSwitch_LargeFloorSwitchRiseUp(ObjSwitch* self, PlayState* play); // 0x314D10
void ObjSwitch_DrawCrystalSwitch(ObjSwitch* self, PlayState* play);      // 0x333130
void FUN_0046758c(Actor* thisx, PlayState* play);                        // 0x46758C, mm's ObjSwitch_Draw

extern ObjSwitchDrawFunc sObjSwitchDrawFuncs[]; // 0x0068C5C8, mm's drawFunc, by the switch's type

static inline void ObjSwitch_CrystalUpdateTimer(ObjSwitch* self) {
    self->crystalAnimTimer++;
}

static inline void ObjSwitch_StopCutscene(Actor* thisx) {
    ObjSwitch* self = (ObjSwitch*)thisx;

    if (self->isPlayingCutscene) {
        CutsceneManager_Stop(self->dyna.actor.csId);
        self->isPlayingCutscene = false;
    }
}

static inline void ObjSwitch_PlayFootSwitchSfx(ObjSwitch* self) {
    if (self->sfxTimer <= 0) {
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_FOOT_SWITCH);
    }
}

static inline void ObjSwitch_PlayDiamondSwitchSfx(ObjSwitch* self) {
    if (self->sfxTimer <= 0) {
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_DIAMOND_SWITCH);
    }
}

#ifdef __cplusplus
}
#endif

#endif
