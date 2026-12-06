// The magic bean plant and its soil. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Bean/z_obj_bean.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_BEAN_H
#define MM3D_Z_OBJ_BEAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjBean;

typedef void (*ObjBeanActionFunc)(struct ObjBean*, PlayState*);

typedef struct ObjBean {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjBeanActionFunc actionFunc;
    /* 0x210 */ char unk_210[0x5E];
    /* 0x26E */ s16 unk_1B2; // mm's unk_1B2
    /* 0x270 */ char unk_270[0x4E];
    /* 0x2BE */ u8 unk_1FE; // mm's unk_1FE
    /* 0x2BF */ char unk_2BF[0x1];
    /* 0x2C0 */ u8 unk_200; // mm's unk_200
} ObjBean;                  // size = 0x2C1 (at least)

void func_80936F24(ObjBean* self);                  // 0x4C2A80
void func_80938804(ObjBean* self);                  // 0x3C15FC
void func_80938780(ObjBean* self, PlayState* play); // 0x4C51A8
void func_80938444(ObjBean* self, PlayState* play); // 0x314DCC

#ifdef __cplusplus
}
#endif

#endif
