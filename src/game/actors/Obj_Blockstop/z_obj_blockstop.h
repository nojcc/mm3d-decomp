// The block stopper that sets a switch. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Blockstop/z_obj_blockstop.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_BLOCKSTOP_H
#define MM3D_Z_OBJ_BLOCKSTOP_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJBLOCKSTOP_GET_SWITCH_FLAG(thisx) ((thisx)->params)

struct ObjBlockstop;

typedef void (*ObjBlockstopActionFunc)(struct ObjBlockstop*, PlayState*);

typedef struct ObjBlockstop {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjBlockstopActionFunc actionFunc;
} ObjBlockstop;

void ObjBlockstop_CheckForBlock(ObjBlockstop* self, PlayState* play);   // 0x570E94
void ObjBlockstop_TryPlayCutscene(ObjBlockstop* self, PlayState* play); // 0x3E7CBC

#define OBJOSHIHIKI_GET_F(thisx) ((thisx)->params & 0xF)

#ifdef __cplusplus
}
#endif

#endif
