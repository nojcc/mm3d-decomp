// The magic bean plant and its soil. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Bean/z_obj_bean.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_BEAN_H
#define MM3D_Z_OBJ_BEAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjBean {
    /* 0x000 */ DynaPolyActor dyna;
} ObjBean; // size = 0x208 (at least)

void func_80936F24(ObjBean* self); // 0x4C2A80
void func_80938804(ObjBean* self); // 0x3C15FC

#ifdef __cplusplus
}
#endif

#endif
