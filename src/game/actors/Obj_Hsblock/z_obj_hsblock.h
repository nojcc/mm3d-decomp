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

typedef struct ObjHsblock {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x208 */ char unk_208[0x4];
    /* 0x20C */ ObjHsblockActionFunc actionFunc;
} ObjHsblock;

#ifdef __cplusplus
}
#endif

#endif
