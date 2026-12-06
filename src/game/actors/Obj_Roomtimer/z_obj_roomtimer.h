// A room timer. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Roomtimer/z_obj_roomtimer.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_ROOMTIMER_H
#define MM3D_Z_OBJ_ROOMTIMER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjRoomtimer;

typedef void (*ObjRoomtimerActionFunc)(struct ObjRoomtimer*, PlayState*);

typedef struct ObjRoomtimer {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjRoomtimerActionFunc actionFunc;
} ObjRoomtimer;

void func_80973D3C(ObjRoomtimer* self, PlayState* play); // 0x24F49C

#ifdef __cplusplus
}
#endif

#endif
