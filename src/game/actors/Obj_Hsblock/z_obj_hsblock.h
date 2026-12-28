// A hookshot post or target block. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Hsblock/z_obj_hsblock.h, as far as the functions in this directory read it; its
// fields at MM3D's offsets.
#ifndef MM3D_Z_OBJ_HSBLOCK_H
#define MM3D_Z_OBJ_HSBLOCK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjHsblock;

typedef void (*ObjHsblockActionFunc)(struct ObjHsblock*, PlayState*);

#define OBJHSBLOCK_GET_3(thisx) ((thisx)->params & 3)
#define OBJHSBLOCK_GET_6(thisx) (((thisx)->params >> 6) & 3)
#define OBJHSBLOCK_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 8) & 0x7F)

typedef struct ObjHsblock {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjHsblockActionFunc actionFunc;
    /* 0x210 */ struct Model* model; // MM3D's
} ObjHsblock;

void FUN_005292a0(ObjHsblock* self, PlayState* play);  // 0x5292A0 mm's func_8093E0A0
void func_8093E10C(ObjHsblock* self, PlayState* play); // 0x590EDC
void ObjHsblock_Draw(Actor* thisx, PlayState* play);   // 0x487EAC

#ifdef __cplusplus
}
#endif

#endif
