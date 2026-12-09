// Ikana Canyon's hookshotable tree. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_HsStump/z_obj_hsstump.h, at MM3D's offsets.
#ifndef MM3D_Z_OBJ_HSSTUMP_H
#define MM3D_Z_OBJ_HSSTUMP_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjHsStump;

typedef void (*ObjHsStumpActionFunc)(struct ObjHsStump*, PlayState*);

#define OBJHSSTUMP_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define OBJHSSTUMP_GET_ISHIDDEN(thisx) (((thisx)->params >> 12) & 0xF)

typedef struct ObjHsStump {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjHsStumpActionFunc actionFunc;
    /* 0x210 */ s16 switchFlag;
    /* 0x212 */ s8 isHidden; // u8 in mm; MM3D loads it signed
    /* 0x214 */ s16 framesAppeared;
    /* 0x216 */ s16 rotAngle;
    /* 0x218 */ f32 rotFactor;
    /* 0x21C */ void* model; // func_003B9C2C's
} ObjHsStump;                // size = 0x220

void ObjHsStump_Init(Actor* thisx, PlayState* play);       // 0x4384D8
void FUN_004385c4(Actor* thisx, PlayState* play);          // 0x4385C4
void FUN_00487ea4(Actor* thisx, PlayState* play);          // 0x487EA4
void ObjHsStump_Draw(Actor* thisx, PlayState* play);       // 0x487E64
void FUN_003098c8(ObjHsStump* self, PlayState* play);      // 0x3098C8
void ObjHsStump_Idle(ObjHsStump* self, PlayState* play);   // 0x56482C
void ObjHsStump_Appear(ObjHsStump* self, PlayState* play); // 0x553244

#ifdef __cplusplus
}
#endif

#endif
