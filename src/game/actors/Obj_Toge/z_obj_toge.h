// The spiked trap that slides between two points. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Toge/z_obj_toge.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_TOGE_H
#define MM3D_Z_OBJ_TOGE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjToge;

typedef void (*ObjTogeActionFunc)(struct ObjToge*, PlayState*);

#define OBJTOGE_GET_700(thisx) (((thisx)->params >> 8) & 7)
#define OBJTOGE_GET_4000(thisx) (((thisx)->params >> 0xE) & 1)

#define NA_SE_EV_SPINE_TRAP_MOVE 0x10002D3

// MM3D's offsets.
typedef struct ObjToge {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model; // MM3D's
    /* 0x1FC */ ColliderCylinder collider;
    /* 0x254 */ ObjTogeActionFunc actionFunc;
    /* 0x258 */ s32 unk_194;
    /* 0x25C */ Vec3f unk_198[2];
    /* 0x274 */ s16 unk_1B0;
    /* 0x276 */ s16 unk_1B2;
    /* 0x278 */ u8 unk_1B4;
} ObjToge;

extern f32 D_809A4CDC[]; // 0x0068C900
extern f32 D_809A4D0C[]; // 0x0068C8C0

void func_809A4744(ObjToge* self);                  // 0x446968
void func_809A481C(ObjToge* self, PlayState* play); // 0x491D60
void func_809A48AC(ObjToge* self, PlayState* play); // 0x58EAFC
void FUN_003b3cd8(Actor* thisx, PlayState* play);   // 0x3B3CD8, mm's ObjToge_Destroy

#ifdef __cplusplus
}
#endif

#endif
