// A barrel, or a breakable wooden barricade. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Taru/z_obj_taru.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_TARU_H
#define MM3D_Z_OBJ_TARU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjTaru;

typedef void (*ObjTaruActionFunc)(struct ObjTaru*, PlayState*);

#define OBJ_TARU_GET_100(thisx) ((thisx)->params & 0x100)
#define OBJ_TARU_GET_1F(thisx) ((thisx)->params & 0x1F)
#define OBJ_TARU_GET_3F(thisx) ((thisx)->params & 0x3F)
#define OBJ_TARU_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define OBJ_TARU_GET_7F00(thisx) (((thisx)->params >> 8) & 0x7F)
#define OBJ_TARU_GET_80(thisx) ((thisx)->params & 0x80)
#define OBJ_TARU_GET_8000(thisx) (((thisx)->params >> 0xF) & 1)

#define OBJ_TSUBO_P001F(thisx) ((thisx)->params & 0x1F)
#define ENSW_GETS_3(params) ((params & 3) & 0xFF)
#define ENSW_GETS_3FC(params) ((params & 0xFC) >> 2) // mm reads 8 bits, MM3D 6

typedef struct ObjTaru {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ ObjTaruActionFunc actionFunc;
    /* 0x268 */ s8 unk_1AC; // mm's names, after their offsets there
    /* 0x269 */ char unk_269[0x1];
    /* 0x26A */ s16 unk_1AD;
    /* 0x26C */ void* model;
} ObjTaru;

extern InitChainEntry sObjTaruInitChain[];        // 0x0068C890, mm's sInitChain
extern ColliderCylinderInit sObjTaruCylinderInit; // 0x0068C858, mm's sCylinderInit

void ObjTaru_Init(Actor* thisx, PlayState* play);   // 0x3B384C
void ObjTaru_Update(Actor* thisx, PlayState* play); // 0x40B1E0
void func_80B9C07C(ObjTaru* self, PlayState* play); // 0x528D50
void func_80B9C1A0(ObjTaru* self, PlayState* play); // 0x544DF8

#ifdef __cplusplus
}
#endif

#endif
