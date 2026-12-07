// Ikana Canyon's Sakon's hideout door, waterwheel and raised blocks. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Iknv_Obj/z_bg_iknv_obj.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_IKNV_OBJ_H
#define MM3D_Z_BG_IKNV_OBJ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIknvObj;

typedef void (*BgIknvObjActionFunc)(struct BgIknvObj*, PlayState*);

typedef struct BgIknvObj {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ void* dList;
    /* 0x268 */ BgIknvObjActionFunc actionFunc;
} BgIknvObj;

#define NA_SE_EV_STONEDOOR_OPEN_S 0x1000399 // SFX_FLAG folded in

void func_80BD7F4C(BgIknvObj* self, PlayState* play);             // 0x445864
void BgIknvObj_UpdateSakonDoor(BgIknvObj* self, PlayState* play); // 0x25AD90

#ifdef __cplusplus
}
#endif

#endif
