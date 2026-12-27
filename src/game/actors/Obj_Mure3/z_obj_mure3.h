// The rupee ring actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Mure3/z_obj_mure3.h and .c, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_MURE3_H
#define MM3D_Z_OBJ_MURE3_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjMure3;

typedef void (*ObjMure3ActionFunc)(struct ObjMure3*, PlayState*);

#define OBJMURE3_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define OBJMURE3_PARAM_RUPEEINDEX(thisx) (((thisx)->params >> 13) & 7)

typedef struct ObjMure3 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjMure3ActionFunc actionFunc;
    /* 0x1FC */ EnItem00* unk148[6]; // the N64 game's names, after its offsets
    /* 0x214 */ Actor* unk160;
    /* 0x218 */ u16 unk164;
} ObjMure3; // size = 0x21C

void func_8098F598(ObjMure3* self);
void func_8098F5AC(ObjMure3* self, PlayState* play); // 0x2D2148
void func_8098F5D0(ObjMure3* self);                  // 0x288FFC
void func_8098F5E4(ObjMure3* self, PlayState* play); // 0x519C0C
void func_8098F040(ObjMure3* self, PlayState* play); // 0x413160
void func_8098F110(ObjMure3* self, PlayState* play); // 0x46C1F8
void func_8098F220(ObjMure3* self, PlayState* play); // 0x3BA50C
void func_8098F680(ObjMure3* self, PlayState* play); // 0x517FC8

#ifdef __cplusplus
}
#endif

#endif
