// The bobblehead toy. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Hariko/z_obj_hariko.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_HARIKO_H
#define MM3D_Z_OBJ_HARIKO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjHariko;

typedef void (*ObjHarikoActionFunc)(struct ObjHariko*, PlayState*);

typedef struct ObjHariko {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjHarikoActionFunc actionFunc;
    /* 0x1FC */ f32 bobbleStep;
    /* 0x200 */ Vec3s headRot;
    /* 0x206 */ s16 headOffset;
    /* 0x208 */ s16 unk208; // mm's unk154, set but not used
} ObjHariko;

void ObjHariko_BobHead(ObjHariko* self, PlayState* play); // 0x465950
void ObjHariko_Wait(ObjHariko* self, PlayState* play);    // 0x32DC28

#ifdef __cplusplus
}
#endif

#endif
