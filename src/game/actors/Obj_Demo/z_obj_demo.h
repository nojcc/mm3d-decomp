// A demo object. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Demo/z_obj_demo.h, as far as ObjDemo_Update reads it.
#ifndef MM3D_Z_OBJ_DEMO_H
#define MM3D_Z_OBJ_DEMO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjDemo;

typedef void (*ObjDemoActionFunc)(struct ObjDemo*, PlayState*);

typedef struct ObjDemo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjDemoActionFunc actionFunc;
} ObjDemo;

void ObjDemo_Update(Actor* thisx, PlayState* play); // 0x408CD0

#ifdef __cplusplus
}
#endif

#endif
