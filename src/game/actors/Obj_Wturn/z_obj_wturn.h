// The switch that turns Stone Tower upside down. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Wturn/z_obj_wturn.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_WTURN_H
#define MM3D_Z_OBJ_WTURN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJWTURN_GET_SWITCH_FLAG(thisx) ((thisx)->params)

#define SCENE_F40 0x58 // Stone Tower
#define SCENE_F41 0x59 // Stone Tower, inverted

struct ObjWturn;

typedef void (*ObjWturnActionFunc)(struct ObjWturn*, PlayState*);

typedef struct ObjWturn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjWturnActionFunc actionFunc;
    /* 0x1FC */ s16 subCamId;
    /* 0x1FE */ s16 fallingFrame;
} ObjWturn;

void ObjWturn_AwaitInversion(ObjWturn* self, PlayState* play); // 0x3E6B38
void ObjWturn_InversionCs(ObjWturn* self, PlayState* play);    // 0x27EF2C
void ObjWturn_FallingCs(ObjWturn* self, PlayState* play);      // 0x304ADC

#ifdef __cplusplus
}
#endif

#endif
