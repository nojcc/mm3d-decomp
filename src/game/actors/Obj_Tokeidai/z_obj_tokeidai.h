// The Clock Tower's components and the wall clocks. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_TOKEIDAI_H
#define MM3D_Z_OBJ_TOKEIDAI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJ_TOKEIDAI_TYPE(thisx) (((thisx)->params & 0xF000) >> 12)

typedef enum {
    /*  0 */ OBJ_TOKEIDAI_TYPE_EXTERIOR_GEAR_CLOCK_TOWN,
    /*  1 */ OBJ_TOKEIDAI_TYPE_UNUSED_WALL,
    /*  2 */ OBJ_TOKEIDAI_TYPE_TOWER_CLOCK_CLOCK_TOWN,
    /*  3 */ OBJ_TOKEIDAI_TYPE_COUNTERWEIGHT_CLOCK_TOWN,
    /*  4 */ OBJ_TOKEIDAI_TYPE_EXTERIOR_GEAR_TERMINA_FIELD,
    /*  5 */ OBJ_TOKEIDAI_TYPE_TOWER_CLOCK_TERMINA_FIELD,
    /*  6 */ OBJ_TOKEIDAI_TYPE_COUNTERWEIGHT_TERMINA_FIELD,
    /*  8 */ OBJ_TOKEIDAI_TYPE_TOWER_WALLS_TERMINA_FIELD = 8,
    /*  9 */ OBJ_TOKEIDAI_TYPE_WALL_CLOCK,
    /* 10 */ OBJ_TOKEIDAI_TYPE_SMALL_WALL_CLOCK,
    /* 11 */ OBJ_TOKEIDAI_TYPE_STAIRCASE_TO_ROOFTOP
} ObjTokeidaiType;

struct ObjTokeidai;

typedef void (*ObjTokeidaiActionFunc)(struct ObjTokeidai*, PlayState*);

typedef struct ObjTokeidai {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s32 modelIndices[4]; // MM3D's, -1 for none; mm's opaDList and xluDList are here
    /* 0x208 */ void* models[4];     // MM3D's: made from modelIndices by the Init
    /* 0x218 */ s16 minuteRingOrExteriorGearRotation;
    /* 0x21A */ s16 minuteRingOrExteriorGearAngularVelocity;
    /* 0x21C */ s16 minuteRingOrExteriorGearRotationTimer;
    /* 0x21E */ s16 clockFaceRotation;
    /* 0x220 */ union {
        s16 clockFaceAngularVelocity;
        s16 settleTimer;
        s16 counterweightAngularVelocity;
        s16 openingWaitTimer;
        s16 slidingClockFaceAngle;
    };
    /* 0x222 */ union {
        s16 clockFaceRotationTimer;
        s16 settleAmount;
        s16 counterweightRotationalAcceleration;
        s16 aerialClockFaceSpeed;
    };
    /* 0x224 */ s32 sunMoonPanelRotation;
    /* 0x228 */ union {
        s16 sunMoonPanelAngularVelocity;
        s16 fallingClockFaceAngularVelocity;
    };
    /* 0x22A */ s16 yTranslation;
    /* 0x22C */ s16 xRotation;
    /* 0x22E */ s16 clockFaceZTranslation; // amount the clock face recesses inwards once it transforms
    /* 0x230 */ s16 boundCount;
    /* 0x234 */ s32 clockMinute; // only 30 minutes in an hour
    /* 0x238 */ union {
        s32 clockHour;
        s32 spotlightIntensity;
    };
    /* 0x23C */ u16 clockTime; // can differ from the actual time, e.g., in cutscenes
    /* 0x240 */ ObjTokeidaiActionFunc actionFunc;
} ObjTokeidai; // size = 0x244

void ObjTokeidai_RotateOnMinuteChange(ObjTokeidai* self, s32 playSfx);               // 0x2AD130
void ObjTokeidai_WallClock_Idle(ObjTokeidai* self, PlayState* play);                 // 0x2D0E34
void ObjTokeidai_TowerOpening_DropCounterweight(ObjTokeidai* self, PlayState* play); // 0x283CF8
void ObjTokeidai_TowerOpening_FinishRaise(ObjTokeidai* self, PlayState* play);       // 0x283C48
void ObjTokeidai_TowerOpening_RaiseTower(ObjTokeidai* self, PlayState* play);        // 0x283BB4
void ObjTokeidai_TowerOpening_Start(ObjTokeidai* self, PlayState* play);             // 0x30E750
void ObjTokeidai_RotateOnHourChange(ObjTokeidai* self, PlayState* play);             // 0x34349C
void ObjTokeidai_DoNothing(ObjTokeidai* self, PlayState* play);                      // 0x58DA28
void ObjTokeidai_Counterweight_Collapse(ObjTokeidai* self, PlayState* play);         // 0x3EA538
void ObjTokeidai_TerminaFieldWalls_Collapse(ObjTokeidai* self, PlayState* play);     // 0x38164C
void ObjTokeidai_TerminaFieldWalls_Idle(ObjTokeidai* self, PlayState* play);         // 0x33EFFC
void ObjTokeidai_TowerClock_OpenedIdle(ObjTokeidai* self, PlayState* play);          // 0x3EA574
void ObjTokeidai_TowerClock_SlideOff(ObjTokeidai* self, PlayState* play);            // 0x4154FC

void ObjTokeidai_TowerClock_Init(ObjTokeidai* self, PlayState* play); // 0x347B54
void ObjTokeidai_ExteriorGear_Draw(Actor* thisx, PlayState* play);    // 0x4ECB84
void FUN_00318230(ObjTokeidai* self);                                 // 0x318230, mm's Clock_Init
void FUN_002865f0(ObjTokeidai* self, PlayState* play);                // 0x2865F0, mm's TowerClock_Idle
void FUN_004fe400(Actor* thisx, PlayState* play);                     // 0x4FE400, mm's Clock_Draw

#ifdef __cplusplus
}
#endif

#endif
