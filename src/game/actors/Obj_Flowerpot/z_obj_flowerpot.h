// A breakable pot with grass. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Flowerpot/z_obj_flowerpot.h, with MM3D's offsets.
#ifndef MM3D_Z_OBJ_FLOWERPOT_H
#define MM3D_Z_OBJ_FLOWERPOT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjFlowerpot;

typedef void (*ObjFlowerpotActionFunc)(struct ObjFlowerpot*, PlayState*);

#define ENOBJFLOWERPOT_GET_3F(thisx) ((thisx)->params & 0x3F)
#define ENOBJFLOWERPOT_GET_7F00(thisx) (((thisx)->params >> 8) & 0x7F)

// MM3D's object id, from EffectSsKakera_Spawn's calls.
#define OBJECT_FLOWERPOT 0x165

typedef struct ObjFlowerpot {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderJntSph collider;
    /* 0x218 */ ColliderJntSphElement colliderElements[2];
    /* 0x2B8 */ ObjFlowerpotActionFunc actionFunc;
    /* 0x2BC */ s16 unk_1E8;
    /* 0x2BE */ u8 unk_1EA;
    /* 0x2BF */ s8 unk_1EB;
    /* 0x2C0 */ s8 unk_1EC;
    /* 0x2C4 */ void* model1;    // MM3D's: object_flowerpot's model 1 (ObjFlowerpot_Init)
    /* 0x2C8 */ void* model3;    // MM3D's: object_flowerpot's model 3 (ObjFlowerpot_Init)
    /* 0x2CC */ PlayState* play; // MM3D's: ObjFlowerpot_Init keeps play for func_80A1CD10, which has only `self`
} ObjFlowerpot;                  // size = 0x2D0

#ifdef __cplusplus
}
#endif

#endif
