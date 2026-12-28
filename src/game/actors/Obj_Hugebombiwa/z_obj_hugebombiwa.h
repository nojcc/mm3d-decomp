// mm's ObjHugebombiwa: "Boulder Blocking Goron Racetrack/Milk Road". From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Hugebombiwa/z_obj_hugebombiwa.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_HUGEBOMBIWA_H
#define MM3D_Z_OBJ_HUGEBOMBIWA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjHugebombiwa;

typedef void (*ObjHugebombiwaActionFunc)(struct ObjHugebombiwa*, PlayState*);

typedef struct ObjHugebombiwa {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1E8];
    /* 0x3E0 */ ObjHugebombiwaActionFunc actionFunc;
    /* 0x3E4 */ char unk_3E4[0x64];
} ObjHugebombiwa; // size = 0x448

void FUN_004dc0b8(Actor* thisx, PlayState* play); // 0x4DC0B8

#ifdef __cplusplus
}
#endif

#endif
