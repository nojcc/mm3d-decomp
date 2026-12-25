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
    /* 0x1FC */ s32 switchFlag;
} ObjRoomtimer;

#define ROOMTIMER_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 9) & 0x7F)

void func_80973CD8(ObjRoomtimer* self, PlayState* play); // 0x570F50
void func_80973D3C(ObjRoomtimer* self, PlayState* play); // 0x24F49C
void func_80973DE0(ObjRoomtimer* self, PlayState* play); // 0x3E7D20

#ifdef __cplusplus
}
#endif

#endif
