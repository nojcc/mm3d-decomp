// Ikana Canyon's waterwheel and the doors of Stone Tower and Sakon's Hideout. From zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, src/overlays/actors/ovl_Bg_Iknv_Obj/z_bg_iknv_obj.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_IKNV_OBJ_H
#define MM3D_Z_BG_IKNV_OBJ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIknvObj;

typedef void (*BgIknvObjActionFunc)(struct BgIknvObj*, PlayState*);

#define IKNV_OBJ_TYPE(x) (x->dyna.actor.params & 0xF)

typedef enum {
    /* 0 */ IKNV_OBJ_WATERWHEEL,
    /* 1 */ IKNV_OBJ_RAISED_DOOR, // defunct door covering entrance to Stone Tower
    /* 2 */ IKNV_OBJ_SAKON_DOOR   // door to Sakon's Hideout
} IknvObjType;

typedef struct BgIknvObj {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ char unk_264[0x4];
    /* 0x268 */ BgIknvObjActionFunc actionFunc;
    /* 0x26C */ void* model; // mm's dList: the model func_003B9C2C makes
} BgIknvObj;

extern ColliderCylinderInit sBgIknvObjCylinderInit; // 0x0065D9EC, mm's sCylinderInit

void BgIknvObj_Init(Actor* thisx, PlayState* play);    // 0x41B024
void BgIknvObj_Destroy(Actor* thisx, PlayState* play); // 0x41B1FC
void FUN_00473684(Actor* thisx, PlayState* play);      // 0x473684, mm's BgIknvObj_Update
// mm's BgIknvObj_DoNothing and BgIknvObj_UpdateRaisedDoor: each is a bare `bx lr` in MM3D, of which the game has many.
void FUN_0058c25c(struct BgIknvObj* self, PlayState* play);               // 0x58C25C
void FUN_00288524(struct BgIknvObj* self, PlayState* play);               // 0x288524
void BgIknvObj_UpdateWaterwheel(struct BgIknvObj* self, PlayState* play); // 0x287DBC
void BgIknvObj_UpdateSakonDoor(struct BgIknvObj* self, PlayState* play);  // 0x25AD90
void func_80BD8040(struct BgIknvObj* self, PlayState* play);
void func_80BD7F4C(struct BgIknvObj* self, PlayState* play); // 0x445864

#ifdef __cplusplus
}
#endif

#endif
